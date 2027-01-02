#include "engine/SpeechText.h"

#include <QHash>
#include <QRegularExpression>
#include <QSet>
#include <QStringList>

#include <algorithm>
#include <functional>
#include <vector>

namespace drift {
namespace {

using Match = QRegularExpressionMatch;

enum class Tongue { Other, Es, En, Pt };

Tongue tongueOf(const QString &lang)
{
    const QString code = lang.left(2).toLower();
    return code == QLatin1String("es") ? Tongue::Es
           : code == QLatin1String("en") ? Tongue::En
           : code == QLatin1String("pt") ? Tongue::Pt
                                         : Tongue::Other;
}

QString say(Tongue t, const char *es, const char *en, const char *pt)
{
    return QString::fromUtf8(t == Tongue::Es ? es : t == Tongue::En ? en : pt);
}

QRegularExpression rx(const QString &pattern, bool anyCase = false)
{
    auto options = QRegularExpression::UseUnicodePropertiesOption;
    return QRegularExpression(pattern, anyCase ? options | QRegularExpression::CaseInsensitiveOption
                                               : QRegularExpression::PatternOptions(options));
}

// Every match replaced by what `with` returns; a null string leaves that match as it was.
void replaceEach(QString &text, const QRegularExpression &re, const std::function<QString(const Match &)> &with)
{
    QString out;
    qsizetype at = 0;
    for (auto it = re.globalMatch(text); it.hasNext();) {
        const Match m = it.next();
        const QString said = with(m);
        if (said.isNull())
            continue;
        out += QStringView(text).mid(at, m.capturedStart() - at);
        out += said;
        at = m.capturedEnd();
    }
    if (at > 0)
        text = out + text.mid(at);
}

QStringList words(const char *list)
{
    return QString::fromUtf8(list).split(QLatin1Char(' '));
}

// ---- numbers -------------------------------------------------------------------------------------

QString esUnder1000(int n, NumberForm form)
{
    static const QStringList low = words("cero uno dos tres cuatro cinco seis siete ocho nueve diez once doce trece catorce "
                                         "quince dieciséis diecisiete dieciocho diecinueve veinte veintiuno veintidós "
                                         "veintitrés veinticuatro veinticinco veintiséis veintisiete veintiocho veintinueve");
    static const QStringList tens = words("treinta cuarenta cincuenta sesenta setenta ochenta noventa");
    static const QStringList hundreds = words("ciento doscientos trescientos cuatrocientos quinientos seiscientos "
                                              "setecientos ochocientos novecientos");
    QStringList out;
    if (n >= 100) {
        QString h = n == 100 ? QStringLiteral("cien") : hundreds.at(n / 100 - 1);
        if (n >= 200 && form == NumberForm::Feminine)
            h.replace(h.size() - 2, 2, QStringLiteral("as"));
        out << h;
        n %= 100;
        if (n == 0)
            return out.first();
    }
    const auto one = [form](const QString &plain, const char *masculine, const char *feminine) {
        return form == NumberForm::Plain ? plain : QString::fromUtf8(form == NumberForm::Masculine ? masculine : feminine);
    };
    if (n == 1)
        out << one(low.at(1), "un", "una");
    else if (n == 21)
        out << one(low.at(21), "veintiún", "veintiuna");
    else if (n < 30)
        out << low.at(n);
    else {
        out << tens.at(n / 10 - 3);
        if (n % 10)
            out << QStringLiteral("y") << (n % 10 == 1 ? one(low.at(1), "un", "una") : low.at(n % 10));
    }
    return out.join(QLatin1Char(' '));
}

QString ptUnder1000(int n, NumberForm form)
{
    static const QStringList low = words("zero um dois três quatro cinco seis sete oito nove dez onze doze treze quatorze "
                                         "quinze dezesseis dezessete dezoito dezenove");
    static const QStringList tens = words("vinte trinta quarenta cinquenta sessenta setenta oitenta noventa");
    static const QStringList hundreds = words("cento duzentos trezentos quatrocentos quinhentos seiscentos setecentos "
                                              "oitocentos novecentos");
    const bool fem = form == NumberForm::Feminine;
    if (n == 100)
        return QStringLiteral("cem");
    QStringList out;
    if (n >= 100) {
        QString h = hundreds.at(n / 100 - 1);
        if (n >= 200 && fem)
            h.replace(h.size() - 2, 2, QStringLiteral("as"));
        out << h;
        n %= 100;
        if (n == 0)
            return out.first();
    }
    const auto small = [&](int k) {
        return fem && k == 1 ? QStringLiteral("uma") : fem && k == 2 ? QStringLiteral("duas") : low.at(k);
    };
    if (n < 20) {
        out << small(n);
    } else {
        out << tens.at(n / 10 - 2);
        if (n % 10)
            out << small(n % 10);
    }
    return out.join(QStringLiteral(" e "));
}

QString enUnder1000(int n)
{
    static const QStringList low = words("zero one two three four five six seven eight nine ten eleven twelve thirteen "
                                         "fourteen fifteen sixteen seventeen eighteen nineteen");
    static const QStringList tens = words("twenty thirty forty fifty sixty seventy eighty ninety");
    QStringList out;
    if (n >= 100) {
        out << low.at(n / 100) + QStringLiteral(" hundred");
        n %= 100;
        if (n == 0)
            return out.first();
    }
    out << (n < 20 ? low.at(n) : tens.at(n / 10 - 2) + (n % 10 ? QLatin1Char('-') + low.at(n % 10) : QString()));
    return out.join(QLatin1Char(' '));
}

QString digitWords(const QString &digits, Tongue t)
{
    const QString lang = t == Tongue::Es ? QStringLiteral("es") : t == Tongue::En ? QStringLiteral("en") : QStringLiteral("pt");
    QStringList out;
    for (const QChar c : digits) {
        if (c.isDigit())
            out << numberWords(c.digitValue(), lang);
    }
    return out.join(QLatin1Char(' '));
}

QString langOf(Tongue t)
{
    return t == Tongue::Es ? QStringLiteral("es") : t == Tongue::En ? QStringLiteral("en") : QStringLiteral("pt");
}

QString inWords(qint64 n, Tongue t, NumberForm form = NumberForm::Plain)
{
    return numberWords(n, langOf(t), form);
}

// A number as people type it. «1.500» and «1,500» are both fifteen hundred in Spanish (Peru and Mexico
// write the comma, Spain and Argentina the dot); «0,500» and «3.14» are decimals.
struct Typed
{
    QString whole;    // digits
    QString decimals; // digits
    QChar mark;       // what separated the decimals
    bool ok = false;
    qint64 value() const { return whole.toLongLong(); }
    bool one() const { return decimals.isEmpty() && value() == 1; }
};

const char *const kNumber = "\\d{1,3}(?:[.,\\x{00A0}\\x{202F}]\\d{3})+(?:[.,]\\d+)?|\\d+(?:[.,]\\d+)?";

Typed parse(QString s, Tongue t)
{
    Typed n;
    s.remove(QChar(0x00A0)).remove(QChar(0x202F));
    const qsizetype last = std::max(s.lastIndexOf(QLatin1Char('.')), s.lastIndexOf(QLatin1Char(',')));
    if (last < 0) {
        n.whole = s;
    } else {
        const QChar mark = s.at(last);
        const QChar other = mark == QLatin1Char('.') ? QLatin1Char(',') : QLatin1Char('.');
        const bool three = s.size() - last - 1 == 3;
        const bool grouped = !s.contains(other) && three && !s.startsWith(QLatin1Char('0'))
                             && (s.count(mark) > 1 || t != Tongue::En || mark == QLatin1Char(','));
        n.whole = grouped ? s : s.left(last);
        n.decimals = grouped ? QString() : s.mid(last + 1);
        n.mark = mark;
        n.whole.remove(QLatin1Char('.')).remove(QLatin1Char(','));
    }
    n.ok = !n.whole.isEmpty() && n.whole.size() <= 15;
    return n;
}

QString decimalPart(const Typed &n, Tongue t)
{
    if (n.decimals.isEmpty())
        return {};
    const QString mark = n.mark == QLatin1Char(',') ? say(t, " coma ", " point ", " vírgula ")
                                                    : say(t, " punto ", " point ", " ponto ");
    // «14.42» is «catorce punto cuarenta y dos» in Spanish and Portuguese, digit by digit in English.
    const bool together = t != Tongue::En && n.decimals.size() <= 2 && !n.decimals.startsWith(QLatin1Char('0'));
    return mark + (together ? inWords(n.decimals.toLongLong(), t) : digitWords(n.decimals, t));
}

QString spoken(const Typed &n, Tongue t, NumberForm form = NumberForm::Plain)
{
    if (!n.ok)
        return digitWords(n.whole, t);
    return inWords(n.value(), t, n.decimals.isEmpty() ? form : NumberForm::Plain) + decimalPart(n, t);
}

QString englishYear(int y)
{
    const int high = y / 100;
    const int low = y % 100;
    if (y < 1100 || y > 2099 || (y >= 2000 && y < 2010))
        return inWords(y, Tongue::En);
    if (low == 0)
        return high % 10 == 0 ? inWords(y, Tongue::En) : inWords(high, Tongue::En) + QStringLiteral(" hundred");
    return inWords(high, Tongue::En) + (low < 10 ? QStringLiteral(" oh ") : QStringLiteral(" ")) + inWords(low, Tongue::En);
}

QString ordinal(int n, Tongue t, bool fem, bool apocope = false)
{
    if (n < 1)
        return {};
    if (t == Tongue::En) {
        static const QHash<QString, QString> odd{{QStringLiteral("one"), QStringLiteral("first")},
                                                 {QStringLiteral("two"), QStringLiteral("second")},
                                                 {QStringLiteral("three"), QStringLiteral("third")},
                                                 {QStringLiteral("five"), QStringLiteral("fifth")},
                                                 {QStringLiteral("eight"), QStringLiteral("eighth")},
                                                 {QStringLiteral("nine"), QStringLiteral("ninth")},
                                                 {QStringLiteral("twelve"), QStringLiteral("twelfth")}};
        QString w = inWords(n, t);
        const qsizetype cut = std::max(w.lastIndexOf(QLatin1Char(' ')), w.lastIndexOf(QLatin1Char('-'))) + 1;
        const QString lastWord = w.mid(cut);
        w.truncate(cut);
        if (odd.contains(lastWord))
            return w + odd.value(lastWord);
        if (lastWord.endsWith(QLatin1Char('y')))
            return w + lastWord.chopped(1) + QStringLiteral("ieth");
        return w + lastWord + QStringLiteral("th");
    }
    QString out;
    if (t == Tongue::Es) {
        static const QStringList list = words("primero segundo tercero cuarto quinto sexto séptimo octavo noveno décimo undécimo "
                                              "duodécimo decimotercero decimocuarto decimoquinto decimosexto decimoséptimo "
                                              "decimoctavo decimonoveno vigésimo");
        if (n > list.size())
            return inWords(n, t);
        out = list.at(n - 1);
        if (apocope && (n == 1 || n == 3 || n == 13))
            return out.chopped(1);
    } else {
        static const QStringList low = words("primeiro segundo terceiro quarto quinto sexto sétimo oitavo nono");
        static const QStringList tens = words("décimo vigésimo trigésimo quadragésimo quinquagésimo sexagésimo septuagésimo "
                                              "octogésimo nonagésimo");
        if (n > 99)
            return inWords(n, t);
        QStringList parts;
        if (n >= 10)
            parts << tens.at(n / 10 - 1);
        if (n % 10)
            parts << low.at(n % 10 - 1);
        if (fem) {
            for (QString &p : parts)
                p.replace(p.size() - 1, 1, QStringLiteral("a"));
        }
        return parts.join(QLatin1Char(' '));
    }
    if (fem)
        out.replace(out.size() - 1, 1, QStringLiteral("a"));
    return out;
}

// The number before a noun: «1 ficha» una, «21 videos» veintiún, «200 personas» doscientas.
NumberForm formFor(qint64 value, const QString &before, const QString &next, Tongue t)
{
    if (t == Tongue::En || next.isEmpty())
        return NumberForm::Plain;
    const QString word = next.toLower();
    static const QSet<QString> small = [] {
        const QStringList l = words("de del y o u e a al en que se es son por para con sin como pero si no ya la el los las lo un una "
                                    "do da em ou para com sem mas é são os as um uma no na más mais menos millones milhões mil");
        return QSet<QString>(l.cbegin(), l.cend());
    }();
    if (small.contains(word))
        return NumberForm::Plain;
    static const QRegularExpression counted = rx(
        QStringLiteral("(?:^|\\s)(?:el|al|del|número|numero|paso|capítulo|capitulo|versión|version|parte|día|dia|página|pagina|nivel|"
                       "episodio|salmo|versículo|canal|opción|o|ao|do|passo|versão|página|nível|episódio|opção)$"), true);
    if (value % 10 == 1 && value % 100 != 11 && counted.match(before).hasMatch())
        return NumberForm::Plain;
    static const QRegularExpression masculineA =
        rx(QStringLiteral("^(?:días?|dias?|programas?|problemas?|temas?|sistemas?|idiomas?|mapas?|planetas?|poemas?|esquemas?|"
                          "dramas?|diagramas?|fantasmas?|cometas|guardias|artistas)$"));
    static const QRegularExpression feminine =
        rx(QStringLiteral("(?:as?|ciones|ción|siones|sión|dades|dad|tudes|tud|ções|ção|ões|gens|gem)$|^(?:veces|vez|voces|voz|luces|luz|"
                          "imágenes|imagen|noches?|tardes?|partes?|clases?|fuentes?|frases?|llaves?|calles?|naves?|redes|red|"
                          "manos?|fotos?|motos?|leyes|ley|mujeres|mujer|flores|flor|mulheres|mulher|vezes|vozes|cores|cor)$"));
    if (!masculineA.match(word).hasMatch() && feminine.match(word).hasMatch())
        return NumberForm::Feminine;
    // «21 cae» is no noun: more than one of something ends in s.
    return value == 1 || word.endsWith(QLatin1Char('s')) ? NumberForm::Masculine : NumberForm::Plain;
}

QString wordAfter(const QString &text, qsizetype at)
{
    static const QRegularExpression re = rx(QStringLiteral("\\G\\s+(\\p{L}+)"));
    return re.match(text, at).captured(1);
}

// ---- letters -------------------------------------------------------------------------------------

QString letterNames(const QString &letters, Tongue t)
{
    static const QStringList es = words("a be ce de e efe ge hache i jota ka ele eme ene o pe cu erre ese te u ve doble_ve equis "
                                        "i_griega zeta");
    static const QStringList pt = words("a bê cê dê é efe gê agá i jota cá ele eme ene ó pê quê erre esse tê u vê dáblio xis "
                                        "ípsilon zê");
    QStringList out;
    for (const QChar c : letters) {
        const int i = c.toUpper().unicode() - 'A';
        if (i < 0 || i > 25)
            continue;
        out << (t == Tongue::En ? QString(c.toUpper()) : (t == Tongue::Es ? es : pt).at(i));
    }
    return out.join(QLatin1Char(' ')).replace(QLatin1Char('_'), QLatin1Char(' '));
}

bool spelledOut(const QString &letters, Tongue t)
{
    static const QRegularExpression vowel = rx(QStringLiteral("[AEIOUY]"));
    if (!letters.contains(vowel))
        return true;
    static const QSet<QString> all{QStringLiteral("URL"), QStringLiteral("USB"), QStringLiteral("GPU"), QStringLiteral("CPU"),
                                   QStringLiteral("UI"),  QStringLiteral("UX"),  QStringLiteral("IP"),  QStringLiteral("FAQ"),
                                   QStringLiteral("AE"),  QStringLiteral("IA"),  QStringLiteral("AI"),  QStringLiteral("DNI"),
                                   QStringLiteral("RUC"), QStringLiteral("FBI"), QStringLiteral("CIA"), QStringLiteral("SMS")};
    static const QSet<QString> english{QStringLiteral("CEO"), QStringLiteral("SEO"), QStringLiteral("USA"), QStringLiteral("API"),
                                       QStringLiteral("EU"),  QStringLiteral("UN"),  QStringLiteral("UK"),  QStringLiteral("ID"),
                                       QStringLiteral("DIY"), QStringLiteral("SUV"), QStringLiteral("AM"),  QStringLiteral("NY"),
                                       QStringLiteral("LA"),  QStringLiteral("DIY")};
    if (t != Tongue::En && (letters == QLatin1String("RUC") || letters == QLatin1String("CIA")))
        return false;
    return all.contains(letters) || (t == Tongue::En && english.contains(letters));
}

// ---- the rules, in the order they run ------------------------------------------------------------

void cleanMarks(QString &text)
{
    text.replace(QChar(0x00A0), QLatin1Char(' ')).replace(QChar(0x202F), QLatin1Char(' '));
    static const QRegularExpression invisible = rx(QStringLiteral("[\\x{200B}-\\x{200F}\\x{2060}\\x{FE00}-\\x{FE0F}\\x{FEFF}\\x{00AD}\\x{20E3}]"));
    text.remove(invisible);
    // Emoji and pictures; °, ©, ™ and the like stay. An arrow is a breath.
    static const QRegularExpression pictures =
        rx(QStringLiteral("[\\x{1F000}-\\x{1FAFF}\\x{2600}-\\x{27BF}\\x{2B00}-\\x{2BFF}\\x{2300}-\\x{23FF}\\x{25A0}-\\x{25FF}\\x{E0000}-\\x{E007F}]+"));
    text.replace(pictures, QStringLiteral(" "));
    static const QRegularExpression arrows = rx(QStringLiteral("\\s*(?:[\\x{2190}-\\x{21FF}]|=>|->)\\s*"));
    text.replace(arrows, QStringLiteral(", "));
    static const QRegularExpression markdown = rx(QStringLiteral("[*`~]+|(?<![\\p{L}\\p{N}])_+|_+(?![\\p{L}\\p{N}])|^\\s*(?:#{1,6}|[-•·])\\s+"));
    text.replace(markdown, QString());
}

void addresses(QString &text, Tongue t)
{
    const QString dot = say(t, " punto ", " dot ", " ponto ");
    const auto parts = [&](QString s) {
        s.replace(QLatin1Char('.'), dot);
        s.replace(QLatin1Char('/'), say(t, " barra ", " slash ", " barra "));
        s.replace(QLatin1Char('-'), say(t, " guion ", " dash ", " hífen "));
        s.replace(QLatin1Char('_'), say(t, " guion bajo ", " underscore ", " sublinhado "));
        s.replace(QLatin1Char('@'), say(t, " arroba ", " at ", " arroba "));
        return s.simplified();
    };
    static const QRegularExpression mail = rx(QStringLiteral("[\\w.+-]+@[\\w-]+(?:\\.[\\w-]+)+"));
    replaceEach(text, mail, [&](const Match &m) { return parts(m.captured()); });
    static const QRegularExpression web =
        rx(QStringLiteral("(?:https?://)?(?:www\\.)?((?:[\\p{L}\\p{N}-]+\\.)+(?:com|org|net|io|app|ai|dev|tv|me|info|edu|gov|gob|pe|es|mx|"
                          "co|ar|cl|br|pt|uk|us|eu)(?![\\p{L}\\p{N}])(?:/[\\p{L}\\p{N}_./-]*[\\p{L}\\p{N}])?)/?"), true);
    replaceEach(text, web, [&](const Match &m) { return parts(m.captured(1)); });
    static const QRegularExpression file =
        rx(QStringLiteral("(?<=[\\p{L}\\p{N}])\\.(mp4|mp3|wav|png|jpg|jpeg|gif|pdf|exe|flip|zip|txt|srt|mov|webm|svg|json|docx)\\b"), true);
    replaceEach(text, file, [&](const Match &m) { return dot + (m.captured(1).toLower() == QLatin1String("flip")
                                                                    ? QStringLiteral("flip") : m.captured(1).toUpper()); });
    static const QRegularExpression handle = rx(QStringLiteral("(?<![\\p{L}\\p{N}])@(?=[\\p{L}\\p{N}_])"));
    text.replace(handle, say(t, "arroba ", "at ", "arroba "));
}

void scripture(QString &text, Tongue t)
{
    static const QString books = QStringLiteral(
        "Génesis|Genesis|Gênesis|Éxodo|Exodo|Êxodo|Exodus|Levítico|Leviticus|Números|Numbers|Deuteronomio|Deuteronômio|Deuteronomy|Josué|"
        "Joshua|Jueces|Juízes|Judges|Rut|Rute|Ruth|Samuel|Reyes|Reis|Kings|Crónicas|Crônicas|Chronicles|Esdras|Ezra|Nehemías|Neemias|"
        "Nehemiah|Ester|Esther|Job|Jó|Salmos?|Psalms?|Proverbios|Provérbios|Proverbs|Eclesiastés|Eclesiastes|Ecclesiastes|Cantares|"
        "Isaías|Isaiah|Jeremías|Jeremias|Jeremiah|Lamentaciones|Lamentações|Lamentations|Ezequiel|Ezekiel|Daniel|Oseas|Oséias|Hosea|"
        "Joel|Amós|Amos|Abdías|Obadiah|Jonás|Jonas|Jonah|Miqueas|Miquéias|Micah|Nahúm|Nahum|Habacuc|Habacuque|Habakkuk|Sofonías|"
        "Zephaniah|Hageo|Haggai|Zacarías|Zacarias|Zechariah|Malaquías|Malaquias|Malachi|Mateo|Mateus|Matthew|Marcos|Mark|Lucas|Luke|"
        "Juan|João|John|Hechos|Atos|Acts|Romanos|Romans|Corintios|Coríntios|Corinthians|Gálatas|Galatians|Efesios|Efésios|Ephesians|"
        "Filipenses|Philippians|Colosenses|Colossenses|Colossians|Tesalonicenses|Tessalonicenses|Thessalonians|Timoteo|Timóteo|Timothy|"
        "Tito|Titus|Filemón|Filemom|Philemon|Hebreos|Hebreus|Hebrews|Santiago|Tiago|James|Pedro|Peter|Judas|Jude|Apocalipsis|Apocalipse|"
        "Revelation");
    static const QRegularExpression verse =
        rx(QStringLiteral("(?<![\\p{L}\\p{N}])(?:([1-3]|I{1,3})\\s*[ªa.]?\\s*(?:de\\s+)?)?(%1)\\s+(\\d{1,3}):(\\d{1,3})(?:\\s?[-–—]\\s?(\\d{1,3})(?!:))?").arg(books));
    static const QRegularExpression book =
        rx(QStringLiteral("(?<![\\p{L}\\p{N}.,])([1-3])\\s+(?=(?:Samuel|Reyes|Reis|Kings|Crónicas|Crônicas|Chronicles|Corintios|Coríntios|"
                          "Corinthians|Tesalonicenses|Tessalonicenses|Thessalonians|Timoteo|Timóteo|Timothy|Pedro|Peter|Juan|João|John)(?![\\p{L}]))"));
    const auto which = [t](const QString &n) {
        const int k = n.at(0).isDigit() ? n.toInt() : int(n.size());
        return t == Tongue::En ? ordinal(k, t, false).replace(0, 1, ordinal(k, t, false).at(0).toUpper()) + QLatin1Char(' ')
                               : ordinal(k, t, true) + QStringLiteral(" de ");
    };
    replaceEach(text, verse, [&](const Match &m) {
        QString out = m.captured(1).isEmpty() ? QString() : which(m.captured(1));
        out += m.captured(2) + QLatin1Char(' ') + inWords(m.captured(3).toInt(), t);
        const QString from = inWords(m.captured(4).toInt(), t);
        if (m.captured(5).isEmpty())
            return out + QLatin1Char(' ') + from;
        return out + say(t, ", del ", ", ", ", do ") + from + say(t, " al ", " to ", " ao ") + inWords(m.captured(5).toInt(), t);
    });
    replaceEach(text, book, [&](const Match &m) { return which(m.captured(1)); });
}

const QStringList &months(Tongue t)
{
    static const QStringList es = words("enero febrero marzo abril mayo junio julio agosto septiembre octubre noviembre diciembre");
    static const QStringList en = words("January February March April May June July August September October November December");
    static const QStringList pt = words("janeiro fevereiro março abril maio junho julho agosto setembro outubro novembro dezembro");
    return t == Tongue::Es ? es : t == Tongue::En ? en : pt;
}

QString dateWords(int day, int month, int year, Tongue t)
{
    if (day < 1 || day > 31 || month < 1 || month > 12)
        return {};
    if (t == Tongue::En)
        return months(t).at(month - 1) + QLatin1Char(' ') + ordinal(day, t, false) + QStringLiteral(", ") + englishYear(year);
    return (day == 1 ? ordinal(1, t, false) : inWords(day, t)) + QStringLiteral(" de ") + months(t).at(month - 1) + QStringLiteral(" de ")
           + inWords(year, t);
}

void dates(QString &text, Tongue t)
{
    static const QRegularExpression iso = rx(QStringLiteral("(?<![\\d-])(\\d{4})-(\\d{2})-(\\d{2})(?![\\d-])"));
    replaceEach(text, iso, [&](const Match &m) { return dateWords(m.captured(3).toInt(), m.captured(2).toInt(), m.captured(1).toInt(), t); });
    static const QRegularExpression slashed = rx(QStringLiteral("(?<![\\d/])(\\d{1,2})/(\\d{1,2})/(\\d{4})(?![\\d/])"));
    replaceEach(text, slashed, [&](const Match &m) {
        const int a = m.captured(1).toInt();
        const int b = m.captured(2).toInt();
        // The United States write the month first; a day over twelve settles it.
        const bool monthFirst = t == Tongue::En ? a <= 12 : b > 12;
        return dateWords(monthFirst ? b : a, monthFirst ? a : b, m.captured(3).toInt(), t);
    });
    if (t == Tongue::En) {
        static const QRegularExpression monthDay = rx(QStringLiteral("\\b(%1)\\s+(\\d{1,2})(?:st|nd|rd|th)?(?![\\d:.,]*\\d)")
                                                          .arg(months(Tongue::En).join(QLatin1Char('|'))));
        replaceEach(text, monthDay, [&](const Match &m) {
            const int d = m.captured(2).toInt();
            return d < 1 || d > 31 ? QString() : m.captured(1) + QLatin1Char(' ') + ordinal(d, t, false);
        });
    } else {
        const QRegularExpression first = rx(QStringLiteral("(?<![\\d.,:])1(?=\\s+de\\s+(?:%1)\\b)").arg(months(t).join(QLatin1Char('|'))), true);
        text.replace(first, ordinal(1, t, false));
    }
}

void times(QString &text, Tongue t)
{
    static const QRegularExpression ratio = rx(QStringLiteral("(?<![\\d:])(16:9|9:16|4:5|5:4|4:3|3:4|1:1|21:9|3:2|2:3)(?![\\d:])"));
    replaceEach(text, ratio, [&](const Match &m) {
        const QStringList p = m.captured().split(QLatin1Char(':'));
        return inWords(p.at(0).toInt(), t) + say(t, " ", " by ", " por ") + inWords(p.at(1).toInt(), t);
    });
    static const QRegularExpression clock =
        rx(QStringLiteral("(?<![\\d:.,])(?:([01]?\\d|2[0-3]):([0-5]\\d)(?::([0-5]\\d))?(?:\\s*(?:hrs?\\.?|hs|h))?(?:\\s*([ap])\\.?\\s?m\\b\\.?)?|"
                          "(1[0-2]|[1-9])\\s*([ap])\\.?\\s?m\\b\\.?)(?![\\d:])"), true);
    replaceEach(text, clock, [&](const Match &m) {
        const bool bare = m.captured(1).isEmpty();
        const int h = m.captured(bare ? 5 : 1).toInt();
        const int min = bare ? 0 : m.captured(2).toInt();
        const QString half = m.captured(bare ? 6 : 4).toLower();
        QString out = inWords(h, t, NumberForm::Feminine);
        if (t == Tongue::En) {
            if (min > 0)
                out += (min < 10 ? QStringLiteral(" oh ") : QStringLiteral(" ")) + inWords(min, t);
            else if (half.isEmpty())
                out += h == 0 || h > 12 ? QStringLiteral(" hundred hours") : QStringLiteral(" o'clock");
            if (!half.isEmpty())
                out += half == QLatin1String("a") ? QStringLiteral(" A M") : QStringLiteral(" P M");
        } else {
            if (min > 0)
                out += say(t, " y ", "", " e ") + inWords(min, t);
            else if (t == Tongue::Pt && half.isEmpty())
                out += h == 1 ? QStringLiteral(" hora") : QStringLiteral(" horas");
            if (half == QLatin1String("a"))
                out += h == 12 ? say(t, " de la noche", "", " da noite") : say(t, " de la mañana", "", " da manhã");
            else if (half == QLatin1String("p"))
                out += h == 12  ? say(t, " del mediodía", "", " do meio-dia")
                       : h >= 8 ? say(t, " de la noche", "", " da noite")
                                : say(t, " de la tarde", "", " da tarde");
        }
        if (!m.captured(3).isEmpty() && m.captured(3).toInt() > 0)
            out += say(t, " con ", " and ", " e ") + inWords(m.captured(3).toInt(), t) + say(t, " segundos", " seconds", " segundos");
        // «a las 5 p. m.» at the end of the script keeps its full stop.
        if (m.captured().endsWith(QLatin1Char('.')) && text.mid(m.capturedEnd()).trimmed().isEmpty())
            out += QLatin1Char('.');
        return out;
    });
}

struct Coin
{
    const char *es[2];
    const char *en[2];
    const char *pt[2];
    const char *cents[3]; // es, en, pt
    bool feminine;
};

const Coin *coinFor(const QString &sign)
{
    static const Coin dollar{{"dólar", "dólares"}, {"dollar", "dollars"}, {"dólar", "dólares"}, {"centavos", "cents", "centavos"}, false};
    static const Coin euro{{"euro", "euros"}, {"euro", "euros"}, {"euro", "euros"}, {"céntimos", "cents", "centavos"}, false};
    static const Coin sol{{"sol", "soles"}, {"sol", "soles"}, {"sol", "sóis"}, {"céntimos", "cents", "centavos"}, false};
    static const Coin real{{"real", "reales"}, {"real", "reais"}, {"real", "reais"}, {"centavos", "cents", "centavos"}, false};
    static const Coin pound{{"libra", "libras"}, {"pound", "pounds"}, {"libra", "libras"}, {"peniques", "pence", "pence"}, true};
    if (sign.startsWith(QLatin1Char('R')))
        return &real;
    if (sign.startsWith(QLatin1String("S/")))
        return &sol;
    if (sign.contains(QChar(0x20AC)))
        return &euro;
    if (sign.contains(QChar(0x00A3)))
        return &pound;
    return &dollar;
}

void money(QString &text, Tongue t)
{
    static const QString sign = QStringLiteral("US\\$|U\\$S|USD\\s|R\\$|S/\\.?|\\$|\\x{20AC}|\\x{00A3}");
    static const QRegularExpression re =
        rx(QStringLiteral("(?:(?<![\\p{L}\\p{N}])(%1)\\s?(%2)|(?<![\\d.,])(%2)\\s?(\\x{20AC}|\\x{00A3}|US\\$|\\$|USD\\b))"
                          "(?:\\s?(millones|millón|mil|million|billion|thousand|milhões|milhão|K|M)(?![\\p{L}\\p{N}]))?")
               .arg(sign, QString::fromLatin1(kNumber)));
    replaceEach(text, re, [&](const Match &m) {
        const bool before = !m.captured(1).isEmpty();
        const Coin *coin = coinFor(before ? m.captured(1) : m.captured(4));
        const Typed n = parse(m.captured(before ? 2 : 3), t);
        const NumberForm form = coin->feminine ? NumberForm::Feminine : NumberForm::Masculine;
        const char *const *names = t == Tongue::Es ? coin->es : t == Tongue::En ? coin->en : coin->pt;
        QString scale = m.captured(5);
        if (!scale.isEmpty()) {
            if (scale == QLatin1String("K"))
                scale = say(t, "mil", "thousand", "mil");
            else if (scale == QLatin1String("M"))
                scale = n.one() ? say(t, "millón", "million", "milhão") : say(t, "millones", "million", "milhões");
            const bool of = t != Tongue::En && scale != QLatin1String("mil");
            const QString amount = scale == QLatin1String("mil") && n.one() ? QString() : spoken(n, t, NumberForm::Masculine) + QLatin1Char(' ');
            return amount + scale + (of ? QStringLiteral(" de ") : QStringLiteral(" ")) + QString::fromUtf8(names[1]);
        }
        const bool cents = n.decimals.size() == 2;
        if (!cents && !n.decimals.isEmpty())
            return spoken(n, t) + QLatin1Char(' ') + QString::fromUtf8(names[1]);
        QString out = inWords(n.value(), t, form) + QLatin1Char(' ');
        // «un millón de dólares», but «un millón doscientos mil dólares».
        if (t != Tongue::En && n.value() >= 1000000 && n.value() % 1000000 == 0)
            out += QStringLiteral("de ");
        out += QString::fromUtf8(names[n.value() == 1 ? 0 : 1]);
        if (cents && n.decimals.toInt() > 0) {
            const QString few = inWords(n.decimals.toInt(), t, NumberForm::Masculine) + QLatin1Char(' ')
                                + QString::fromUtf8(coin->cents[t == Tongue::Es ? 0 : t == Tongue::En ? 1 : 2]);
            out = n.value() == 0 ? few : out + say(t, " con ", " and ", " e ") + few;
        }
        return out;
    });
}

struct Unit
{
    const char *sign;
    const char *es[2];
    const char *en[2];
    const char *pt[2];
    bool feminine;
};

const Unit kUnits[] = {
    {"km/h", {"kilómetro por hora", "kilómetros por hora"}, {"kilometer per hour", "kilometers per hour"}, {"quilômetro por hora", "quilômetros por hora"}, false},
    {"m/s", {"metro por segundo", "metros por segundo"}, {"meter per second", "meters per second"}, {"metro por segundo", "metros por segundo"}, false},
    {"mph", {"milla por hora", "millas por hora"}, {"mile per hour", "miles per hour"}, {"milha por hora", "milhas por hora"}, true},
    {"Mbps", {"megabit por segundo", "megabits por segundo"}, {"megabit per second", "megabits per second"}, {"megabit por segundo", "megabits por segundo"}, false},
    {"km²", {"kilómetro cuadrado", "kilómetros cuadrados"}, {"square kilometer", "square kilometers"}, {"quilômetro quadrado", "quilômetros quadrados"}, false},
    {"m²", {"metro cuadrado", "metros cuadrados"}, {"square meter", "square meters"}, {"metro quadrado", "metros quadrados"}, false},
    {"m³", {"metro cúbico", "metros cúbicos"}, {"cubic meter", "cubic meters"}, {"metro cúbico", "metros cúbicos"}, false},
    {"cm²", {"centímetro cuadrado", "centímetros cuadrados"}, {"square centimeter", "square centimeters"}, {"centímetro quadrado", "centímetros quadrados"}, false},
    {"km", {"kilómetro", "kilómetros"}, {"kilometer", "kilometers"}, {"quilômetro", "quilômetros"}, false},
    {"cm", {"centímetro", "centímetros"}, {"centimeter", "centimeters"}, {"centímetro", "centímetros"}, false},
    {"mm", {"milímetro", "milímetros"}, {"millimeter", "millimeters"}, {"milímetro", "milímetros"}, false},
    {"ms", {"milisegundo", "milisegundos"}, {"millisecond", "milliseconds"}, {"milissegundo", "milissegundos"}, false},
    {"min", {"minuto", "minutos"}, {"minute", "minutes"}, {"minuto", "minutos"}, false},
    {"seg", {"segundo", "segundos"}, {"second", "seconds"}, {"segundo", "segundos"}, false},
    {"sec", {"segundo", "segundos"}, {"second", "seconds"}, {"segundo", "segundos"}, false},
    {"hrs", {"hora", "horas"}, {"hour", "hours"}, {"hora", "horas"}, true},
    {"kg", {"kilo", "kilos"}, {"kilogram", "kilograms"}, {"quilo", "quilos"}, false},
    {"mg", {"miligramo", "miligramos"}, {"milligram", "milligrams"}, {"miligrama", "miligramas"}, false},
    {"ml", {"mililitro", "mililitros"}, {"milliliter", "milliliters"}, {"mililitro", "mililitros"}, false},
    {"lbs", {"libra", "libras"}, {"pound", "pounds"}, {"libra", "libras"}, true},
    {"lb", {"libra", "libras"}, {"pound", "pounds"}, {"libra", "libras"}, true},
    {"oz", {"onza", "onzas"}, {"ounce", "ounces"}, {"onça", "onças"}, true},
    {"ft", {"pie", "pies"}, {"foot", "feet"}, {"pé", "pés"}, false},
    {"°C", {"grado", "grados"}, {"degree Celsius", "degrees Celsius"}, {"grau", "graus"}, false},
    {"°F", {"grado Fahrenheit", "grados Fahrenheit"}, {"degree Fahrenheit", "degrees Fahrenheit"}, {"grau Fahrenheit", "graus Fahrenheit"}, false},
    {"°", {"grado", "grados"}, {"degree", "degrees"}, {"grau", "graus"}, false},
    {"TB", {"tera", "teras"}, {"terabyte", "terabytes"}, {"tera", "teras"}, false},
    {"GB", {"giga", "gigas"}, {"gigabyte", "gigabytes"}, {"giga", "gigas"}, false},
    {"MB", {"mega", "megas"}, {"megabyte", "megabytes"}, {"mega", "megas"}, false},
    {"KB", {"kilobyte", "kilobytes"}, {"kilobyte", "kilobytes"}, {"quilobyte", "quilobytes"}, false},
    {"GHz", {"gigahercio", "gigahercios"}, {"gigahertz", "gigahertz"}, {"gigahertz", "gigahertz"}, false},
    {"MHz", {"megahercio", "megahercios"}, {"megahertz", "megahertz"}, {"megahertz", "megahertz"}, false},
    {"kHz", {"kilohercio", "kilohercios"}, {"kilohertz", "kilohertz"}, {"quilohertz", "quilohertz"}, false},
    {"Hz", {"hercio", "hercios"}, {"hertz", "hertz"}, {"hertz", "hertz"}, false},
    {"fps", {"cuadro por segundo", "cuadros por segundo"}, {"frame per second", "frames per second"}, {"quadro por segundo", "quadros por segundo"}, false},
    {"FPS", {"cuadro por segundo", "cuadros por segundo"}, {"frame per second", "frames per second"}, {"quadro por segundo", "quadros por segundo"}, false},
    {"px", {"píxel", "píxeles"}, {"pixel", "pixels"}, {"pixel", "pixels"}, false},
    {"dB", {"decibel", "decibeles"}, {"decibel", "decibels"}, {"decibel", "decibéis"}, false},
    {"kWh", {"kilovatio hora", "kilovatios hora"}, {"kilowatt hour", "kilowatt hours"}, {"quilowatt-hora", "quilowatts-hora"}, false},
    {"kW", {"kilovatio", "kilovatios"}, {"kilowatt", "kilowatts"}, {"quilowatt", "quilowatts"}, false},
    {"W", {"vatio", "vatios"}, {"watt", "watts"}, {"watt", "watts"}, false},
    {"V", {"voltio", "voltios"}, {"volt", "volts"}, {"volt", "volts"}, false},
    {"m", {"metro", "metros"}, {"meter", "meters"}, {"metro", "metros"}, false},
    {"g", {"gramo", "gramos"}, {"gram", "grams"}, {"grama", "gramas"}, false},
    {"l", {"litro", "litros"}, {"liter", "liters"}, {"litro", "litros"}, false},
    {"L", {"litro", "litros"}, {"liter", "liters"}, {"litro", "litros"}, false},
    {"h", {"hora", "horas"}, {"hour", "hours"}, {"hora", "horas"}, true},
    {"s", {"segundo", "segundos"}, {"second", "seconds"}, {"segundo", "segundos"}, false},
};

void measures(QString &text, Tongue t)
{
    const QString number = QString::fromLatin1(kNumber);
    const QString by = say(t, " por ", " by ", " por ");
    static const QRegularExpression size =
        rx(QStringLiteral("(?<![\\p{L}\\p{N}.,])(%1)\\s?[x×]\\s?(%1)(?:\\s?[x×]\\s?(%1))?(?![\\p{L}]*\\p{L}{3})").arg(number));
    replaceEach(text, size, [&](const Match &m) {
        QString out = spoken(parse(m.captured(1), t), t) + by + m.captured(2);
        return m.captured(3).isEmpty() ? out : out + by + m.captured(3);
    });
    static const QRegularExpression picture = rx(QStringLiteral("(?<![\\p{L}\\p{N}.,])(\\d{1,4})\\s?(p|K|k|D)(?![\\p{L}\\p{N}])"));
    replaceEach(text, picture, [&](const Match &m) {
        const int n = m.captured(1).toInt();
        const QString mark = m.captured(2);
        if (mark == QLatin1String("p"))
            return n < 144 ? QString()
                           : (t == Tongue::En && n % 100 ? inWords(n / 100, t) + QLatin1Char(' ') + inWords(n % 100, t) : inWords(n, t))
                                 + QLatin1Char(' ') + letterNames(mark, t);
        if (mark == QLatin1String("D"))
            return n > 4 ? QString() : inWords(n, t) + QLatin1Char(' ') + letterNames(mark, t);
        if (mark == QLatin1String("K") && (n == 2 || n == 4 || n == 5 || n == 8))
            return inWords(n, t) + QLatin1Char(' ') + letterNames(mark, t);
        return n == 1 && t != Tongue::En ? QStringLiteral("mil") : inWords(n, t, NumberForm::Masculine) + say(t, " mil", " thousand", " mil");
    });
    static const QRegularExpression millions = rx(QStringLiteral("(?<![\\p{L}\\p{N}.,])(%1)\\s?M(?![\\p{L}\\p{N}])").arg(number));
    replaceEach(text, millions, [&](const Match &m) {
        const Typed n = parse(m.captured(1), t);
        return spoken(n, t, NumberForm::Masculine) + (n.one() ? say(t, " millón", " million", " milhão") : say(t, " millones", " million", " milhões"));
    });
    static const QRegularExpression percent = rx(QStringLiteral("(?<![\\p{L}\\p{N}.,])(%1)\\s?%").arg(number));
    replaceEach(text, percent, [&](const Match &m) {
        return spoken(parse(m.captured(1), t), t) + say(t, " por ciento", " percent", " por cento");
    });
    static const QHash<QString, const Unit *> table = [] {
        QHash<QString, const Unit *> h;
        for (const Unit &u : kUnits)
            h.insert(QString::fromUtf8(u.sign), &u);
        return h;
    }();
    static const QRegularExpression unit = [&] {
        QStringList signs;
        for (const Unit &u : kUnits)
            signs << QRegularExpression::escape(QString::fromUtf8(u.sign));
        std::stable_sort(signs.begin(), signs.end(), [](const QString &a, const QString &b) { return a.size() > b.size(); });
        return rx(QStringLiteral("(?<![\\p{L}\\p{N}.,])(%1)(?:\\s?[-–]\\s?(%1))?\\s?(%2)(?![\\p{L}\\p{N}²³/°])").arg(number, signs.join(QLatin1Char('|'))));
    }();
    replaceEach(text, unit, [&](const Match &m) {
        const Unit *u = table.value(m.captured(3));
        const Typed n = parse(m.captured(1), t);
        const char *const *names = t == Tongue::Es ? u->es : t == Tongue::En ? u->en : u->pt;
        const NumberForm form = u->feminine ? NumberForm::Feminine : NumberForm::Masculine;
        QString out = spoken(n, t, form);
        const bool range = !m.captured(2).isEmpty();
        if (range)
            out += say(t, " a ", " to ", " a ") + spoken(parse(m.captured(2), t), t, form);
        return out + QLatin1Char(' ') + QString::fromUtf8(names[n.one() && !range ? 0 : 1]);
    });
    static const QRegularExpression each = rx(QStringLiteral("\\s?/\\s?(mes|año|día|semana|hora|month|year|day|week|hour|mês|ano|dia)\\b"));
    replaceEach(text, each, [&](const Match &m) {
        const bool fem = m.captured(1) == QLatin1String("semana") || m.captured(1) == QLatin1String("hora");
        return (t == Tongue::Es ? QString::fromUtf8(fem ? " a la " : " al ") : t == Tongue::En ? QStringLiteral(" a ") : QStringLiteral(" por ")) + m.captured(1);
    });
}

void romans(QString &text, Tongue t)
{
    const auto value = [](const QString &s) {
        const auto one = [](QChar c) {
            switch (c.unicode()) {
            case 'I': return 1;
            case 'V': return 5;
            case 'X': return 10;
            case 'L': return 50;
            case 'C': return 100;
            default: return 0;
            }
        };
        int n = 0;
        for (int i = 0; i < s.size(); ++i)
            n += i + 1 < s.size() && one(s.at(i)) < one(s.at(i + 1)) ? -one(s.at(i)) : one(s.at(i));
        return n;
    };
    static const QString roman = QStringLiteral("(?=[IVXLC])(?:XC|XL|L?X{0,3})(?:IX|IV|V?I{0,3})");
    static const QRegularExpression numbered =
        rx(QStringLiteral("(?i:\\b(siglos?|capítulos?|tomo|acto|volumen|parte|fase|título|libro|século|volume|livro|ato|century|chapter|part|act|"
                          "phase|book|war|super bowl|mundial))\\s+(%1)(?![\\p{L}\\p{N}])").arg(roman));
    replaceEach(text, numbered, [&](const Match &m) { return m.captured(1) + QLatin1Char(' ') + inWords(value(m.captured(2)), t); });
    static const QRegularExpression ruler =
        rx(QStringLiteral("\\b(Juan Pablo|John Paul|João Paulo|Pablo|Paul|Paulo|Pío|Pius|Pio|León|Leo|Leão|Benedicto|Benedict|Bento|Carlos|Charles|"
                          "Felipe|Philip|Filipe|Fernando|Enrique|Henry|Henrique|Luis|Louis|Luís|Isabel|Elizabeth|Jorge|George|Alfonso|Napoleón|"
                          "Napoleon|Ramsés|Ramses|Herodes|Herod|Darío|Darius|Artajerjes|Ciro|Cyrus|Nicolás|Nicholas|Pedro|Guillermo|William|Antíoco|"
                          "Antiochus|Ptolomeo|Ptolemy|Gregorio|Gregory|Inocencio|Clemente|Juan|John|João)\\s+(%1)(?![\\p{L}\\p{N}])").arg(roman));
    replaceEach(text, ruler, [&](const Match &m) {
        const int n = value(m.captured(2));
        const bool queen = m.captured(1) == QLatin1String("Isabel");
        return m.captured(1) + (t == Tongue::En ? QStringLiteral(" the ") : QStringLiteral(" "))
               + (n > 10 && t != Tongue::En ? inWords(n, t) : ordinal(n, t, queen));
    });
    static const QRegularExpression war = rx(QStringLiteral("(?<![\\p{L}\\p{N}])(I|II|III)\\s+(?=(?:Guerra|Edición|Edição)\\b)"));
    replaceEach(text, war, [&](const Match &m) { return t == Tongue::En ? QString() : ordinal(value(m.captured(1)), t, true) + QLatin1Char(' '); });
    static const QRegularExpression lone = rx(QStringLiteral("(?<=\\p{L})\\s+(II|III|IV|VI{1,3}|IX|XI{1,3}|XIV|XVI{0,3}|XIX|XXI{0,3})(?![\\p{L}\\p{N}])"));
    replaceEach(text, lone, [&](const Match &m) { return QLatin1Char(' ') + inWords(value(m.captured(1)), t); });
}

void abbreviations(QString &text, Tongue t)
{
    struct Short { const char *re; const char *said; };
    static const Short es[] = {
        {"EE\\.\\s?UU\\.?|EE\\s?UU|EEUU", "Estados Unidos"}, {"a\\.\\s?C\\.", "antes de Cristo"}, {"d\\.\\s?C\\.", "después de Cristo"},
        {"[Pp]\\.\\s?ej\\.", "por ejemplo"}, {"Sres\\.", "señores"}, {"[Ss]r\\.", "señor"}, {"[Ss]ra\\.", "señora"}, {"[Ss]rta\\.", "señorita"},
        {"[Dd]r\\.", "doctor"}, {"[Dd]ra\\.", "doctora"}, {"[Uu]d\\.|Vd\\.", "usted"}, {"[Uu]ds\\.|Vds\\.", "ustedes"}, {"[Pp]rof\\.", "profesor"},
        {"[Ii]ng\\.", "ingeniero"}, {"[Ll]ic\\.", "licenciado"}, {"[Aa]rq\\.", "arquitecto"}, {"[Aa]vd?a?\\.", "avenida"}, {"[Ee]tc\\.", "etcétera"},
        {"[Aa]prox\\.", "aproximadamente"}, {"[Pp]ágs\\.", "páginas"}, {"[Pp]ág\\.", "página"}, {"[Cc]ap\\.(?=\\s*\\d)", "capítulo"},
        {"[Vv]ol\\.(?=\\s*\\d)", "volumen"}, {"[Nn]úm\\.|N\\.?[º°]|No\\.(?=\\s*\\d)|n\\.?[º°](?=\\s*\\d)", "número"}, {"[Tt]el\\.", "teléfono"}, {"[Mm]áx\\.", "máximo"},
        {"[Mm]ín\\.", "mínimo"}, {"vs\\.?", "versus"}, {"[Aa]rt\\.(?=\\s*\\d)", "artículo"}, {"[Ff]ig\\.(?=\\s*\\d)", "figura"}, {"OK", "okey"}};
    static const Short en[] = {
        {"[Ee]\\.g\\.", "for example"}, {"[Ii]\\.e\\.", "that is"}, {"Mr\\.", "Mister"}, {"Mrs\\.", "Missus"}, {"Ms\\.", "Miz"}, {"Dr\\.", "Doctor"},
        {"Prof\\.", "Professor"}, {"St\\.(?=\\s+\\p{Lu})", "Saint"}, {"[Ee]tc\\.", "et cetera"}, {"vs\\.?", "versus"}, {"[Aa]pprox\\.", "approximately"},
        {"No\\.(?=\\s*\\d)", "number"}, {"Jr\\.", "Junior"}, {"Sr\\.", "Senior"}, {"Inc\\.", "Incorporated"}, {"Ltd\\.", "Limited"},
        {"[Vv]ol\\.(?=\\s*\\d)", "volume"}, {"[Ff]ig\\.(?=\\s*\\d)", "figure"}, {"U\\.\\s?S\\.\\s?A\\.", "U S A"}, {"U\\.\\s?S\\.", "U S"},
        {"B\\.\\s?C\\.", "B C"}, {"A\\.\\s?D\\.", "A D"}, {"OK", "okay"}};
    static const Short pt[] = {
        {"a\\.\\s?C\\.", "antes de Cristo"}, {"d\\.\\s?C\\.", "depois de Cristo"}, {"[Pp]\\.\\s?ex\\.", "por exemplo"}, {"EUA", "Estados Unidos"},
        {"[Ss]r\\.", "senhor"}, {"[Ss]ra\\.", "senhora"}, {"[Dd]r\\.", "doutor"}, {"[Dd]ra\\.", "doutora"}, {"[Pp]rofa\\.", "professora"},
        {"[Pp]rof\\.", "professor"}, {"[Aa]v\\.", "avenida"}, {"[Ee]tc\\.", "etcétera"}, {"[Aa]prox\\.", "aproximadamente"}, {"[Pp]ágs\\.", "páginas"},
        {"[Pp]ág\\.", "página"}, {"[Cc]ap\\.(?=\\s*\\d)", "capítulo"}, {"N\\.?[º°]|n\\.?[º°](?=\\s*\\d)", "número"}, {"[Tt]el\\.", "telefone"}, {"vs\\.?", "versus"},
        {"OK", "ok"}};
    const auto run = [&](const Short *list, size_t count) {
        for (size_t i = 0; i < count; ++i) {
            const QRegularExpression re = rx(QStringLiteral("(?<![\\p{L}\\p{N}])(?:%1)(?![\\p{L}\\p{N}])").arg(QString::fromUtf8(list[i].re)));
            replaceEach(text, re, [&](const Match &m) {
                const bool ends = m.captured().endsWith(QLatin1Char('.')) && text.mid(m.capturedEnd()).trimmed().isEmpty();
                return QString::fromUtf8(list[i].said) + (ends ? QStringLiteral(".") : QString());
            });
        }
    };
    if (t == Tongue::Es)
        run(es, std::size(es));
    else if (t == Tongue::En)
        run(en, std::size(en));
    else
        run(pt, std::size(pt));
}

void acronyms(QString &text, Tongue t)
{
    // A script typed in capitals is not a row of initials.
    int upper = 0;
    int lower = 0;
    for (const QChar c : std::as_const(text)) {
        upper += c.isUpper();
        lower += c.isLower();
    }
    const bool shouting = upper > lower;
    static const QRegularExpression mixed = rx(QStringLiteral("(?<![\\p{L}\\p{N}])([A-Z]{1,4})[-.]?(\\d{1,4})(?![\\p{L}\\p{N}]|[.,:]\\d)"));
    replaceEach(text, mixed, [&](const Match &m) {
        const QString letters = m.captured(1);
        if (letters.size() > 1 && !spelledOut(letters, t))
            return QString();
        return letterNames(letters, t) + QLatin1Char(' ') + m.captured(2);
    });
    if (shouting)
        return;
    static const QRegularExpression plain = rx(QStringLiteral("(?<![\\p{L}\\p{N}])([A-Z]{2,6})(s?)(?![\\p{L}\\p{N}])"));
    replaceEach(text, plain, [&](const Match &m) {
        if (!spelledOut(m.captured(1), t))
            return QString();
        return letterNames(m.captured(1), t) + (t == Tongue::En ? m.captured(2) : QString());
    });
}

void numbers(QString &text, Tongue t)
{
    static const QRegularExpression version = rx(QStringLiteral("(?<![\\p{L}\\p{N}.,])\\d+(?:\\.\\d+){2,}(?![\\p{L}\\p{N}])"));
    static const QRegularExpression thousands = rx(QStringLiteral("^\\d{1,3}(?:\\.\\d{3})+$"));
    replaceEach(text, version, [&](const Match &m) {
        if (thousands.match(m.captured()).hasMatch())
            return QString();
        QStringList out;
        for (const QString &p : m.captured().split(QLatin1Char('.')))
            out << inWords(p.toLongLong(), t);
        return out.join(say(t, " punto ", " point ", " ponto "));
    });
    static const QRegularExpression phone = rx(QStringLiteral("(?<![\\p{L}\\p{N}.,])(?:\\+\\d{1,3}[ -]?(?:\\d[ -]?){6,12}\\d|\\d{3}[ -]\\d{3}[ -]\\d{3,4})(?![\\p{L}\\p{N}])"));
    replaceEach(text, phone, [&](const Match &m) {
        static const QRegularExpression gap(QStringLiteral("[ -]+"));
        QStringList out;
        for (QString group : m.captured().split(gap, Qt::SkipEmptyParts))
            out << (group.startsWith(QLatin1Char('+')) ? say(t, "más ", "plus ", "mais ") : QString()) + digitWords(group, t);
        return out.join(QStringLiteral(", "));
    });
    static const QRegularExpression fraction = rx(QStringLiteral("(?<![\\p{N}/.,])(\\d{1,2})/(\\d{1,2})(?![\\p{N}/])"));
    replaceEach(text, fraction, [&](const Match &m) {
        const int a = m.captured(1).toInt();
        const int b = m.captured(2).toInt();
        static const QRegularExpression counted = rx(QStringLiteral("(?:parte|paso|part|step|passo|episodio|episode)\\s+$"), true);
        if (!counted.match(text.left(m.capturedStart())).hasMatch() && a < b && b <= 4) {
            const QString top = inWords(a, t, NumberForm::Masculine) + QLatin1Char(' ');
            if (b == 2)
                return say(t, "un medio", "one half", "um meio");
            if (b == 3)
                return top + (a == 1 ? say(t, "tercio", "third", "terço") : say(t, "tercios", "thirds", "terços"));
            return top + (a == 1 ? say(t, "cuarto", "quarter", "quarto") : say(t, "cuartos", "quarters", "quartos"));
        }
        if (a == 24 && b == 7)
            return inWords(a, t) + QLatin1Char(' ') + inWords(b, t);
        return inWords(a, t) + say(t, " de ", " of ", " de ") + inWords(b, t);
    });
    static const QRegularExpression ordinalRe =
        rx(QStringLiteral("(?<![\\p{L}\\p{N}.,])(\\d{1,3})\\.?(?:([ºª°])|(ero|era|ro|er|ra|do|da|to|ta|mo|ma|vo|va|st|nd|rd|th))(?![\\p{L}\\p{N}])"));
    replaceEach(text, ordinalRe, [&](const Match &m) {
        const QString tail = m.captured(2) + m.captured(3);
        const bool english = tail == QLatin1String("st") || tail == QLatin1String("nd") || tail == QLatin1String("rd") || tail == QLatin1String("th");
        if (english != (t == Tongue::En))
            return QString();
        return ordinal(m.captured(1).toInt(), t, tail == QStringLiteral("ª") || tail.endsWith(QLatin1Char('a')), tail == QLatin1String("er"));
    });
    static const QRegularExpression range = rx(QStringLiteral("(?<![\\p{L}\\p{N}.,/-])(\\d+(?:[.,]\\d+)*)\\s?[-–]\\s?(?=\\d+(?:[.,]\\d+)*(?![\\p{N}/-]))"));
    replaceEach(text, range, [&](const Match &m) { return m.captured(1) + say(t, " a ", " to ", " a "); });
    static const QRegularExpression minus = rx(QStringLiteral("(?<![\\p{L}\\p{N})])[-−](?=\\d)"));
    text.replace(minus, say(t, "menos ", "minus ", "menos "));
    static const QRegularExpression hash = rx(QStringLiteral("#\\s?(?=\\d)"));
    text.replace(hash, say(t, "número ", "number ", "número "));
    static const QRegularExpression timesMark = rx(QStringLiteral("(?<![\\p{L}\\p{N}])x(?=\\d)"));
    text.replace(timesMark, say(t, "por ", "times ", "por "));

    static const QRegularExpression any = rx(QStringLiteral("(?<![\\p{N}])(?:%1)").arg(QString::fromLatin1(kNumber)));
    replaceEach(text, any, [&](const Match &m) {
        const QString typed = m.captured();
        const QString before = text.left(m.capturedStart());
        const QString next = wordAfter(text, m.capturedEnd());
        // Glued to letters («mp3», «covid19»): the number apart from them.
        const QString pre = !before.isEmpty() && before.back().isLetter() ? QStringLiteral(" ") : QString();
        const QString post = m.capturedEnd() < text.size() && text.at(m.capturedEnd()).isLetter() ? QStringLiteral(" ") : QString();
        const bool digitsOnly = std::all_of(typed.cbegin(), typed.cend(), [](QChar c) { return c.isDigit(); });
        if (digitsOnly && ((typed.size() > 1 && typed.startsWith(QLatin1Char('0'))) || typed.size() > 15))
            return pre + digitWords(typed, t) + post;
        const Typed n = parse(typed, t);
        if (t == Tongue::En && digitsOnly && typed.size() == 4 && n.value() >= 1900 && n.value() < 2100
            && !next.endsWith(QLatin1Char('s')) && next != QLatin1String("people"))
            return pre + englishYear(int(n.value())) + post;
        return pre + spoken(n, t, formFor(n.value(), before.trimmed(), next, t)) + post;
    });
}

void symbols(QString &text, Tongue t)
{
    text.replace(rx(QStringLiteral("\\s*&\\s*")), say(t, " y ", " and ", " e "));
    text.replace(rx(QStringLiteral("(?<=[\\p{L}\\p{N}])\\s*\\+(?=\\s|$)|(?<=\\s)\\+\\s*(?=[\\p{L}\\p{N}])|^\\+\\s*(?=[\\p{L}\\p{N}])")), say(t, " más ", " plus ", " mais "));
    text.replace(rx(QStringLiteral("\\s*=\\s*")), say(t, " igual a ", " equals ", " igual a "));
    text.replace(rx(QStringLiteral("\\s*≈\\s*")), say(t, " más o menos ", " about ", " mais ou menos "));
    text.replace(rx(QStringLiteral("\\s×\\s")), say(t, " por ", " times ", " por "));
    text.replace(rx(QStringLiteral("\\s?°C?")), say(t, " grados", " degrees", " graus"));
    text.replace(rx(QStringLiteral("%")), say(t, " por ciento", " percent", " por cento"));
    text.replace(rx(QStringLiteral("(?<=\\p{L})/(?=\\p{L})")), QStringLiteral(" "));
    text.remove(rx(QStringLiteral("[#™®©]")));
    // Dashes between words are a breath; the hyphen inside a word stays.
    text.replace(rx(QStringLiteral("\\s+[–—-]+\\s+")), QStringLiteral(", "));
}

} // namespace

QString numberWords(qint64 n, const QString &lang, NumberForm form)
{
    const Tongue t = tongueOf(lang);
    if (t == Tongue::Other || n < 0 || n >= 1000000000000000LL)
        return {};
    if (t == Tongue::En) {
        static const QStringList scales = words("_ _thousand _million _billion _trillion");
        QStringList out;
        for (int i = 4; i >= 0; --i) {
            qint64 unit = 1;
            for (int k = 0; k < i; ++k)
                unit *= 1000;
            const int part = int(n / unit % 1000);
            if (part > 0 || (n == 0 && i == 0))
                out << enUnder1000(part) + (i ? QLatin1Char(' ') + scales.at(i).mid(1) : QString());
        }
        return out.join(QLatin1Char(' '));
    }
    const auto under1000 = t == Tongue::Es ? esUnder1000 : ptUnder1000;
    const auto underMillion = [&](int k, NumberForm f) {
        const int thousands = k / 1000;
        const int rest = k % 1000;
        QStringList out;
        if (thousands == 1)
            out << QStringLiteral("mil");
        else if (thousands > 1)
            out << under1000(thousands, f == NumberForm::Feminine ? f : NumberForm::Masculine) + QStringLiteral(" mil");
        if (rest > 0 || k == 0)
            out << (t == Tongue::Pt && thousands > 0 && (rest < 100 || rest % 100 == 0) ? QStringLiteral("e ") : QString()) + under1000(rest, f);
        return out.join(QLatin1Char(' '));
    };
    QStringList out;
    const auto group = [&](int k, const char *one, const char *many) {
        if (k > 0)
            out << underMillion(k, NumberForm::Masculine) + QLatin1Char(' ') + QString::fromUtf8(k == 1 ? one : many);
    };
    if (t == Tongue::Es) {
        group(int(n / 1000000000000LL), "billón", "billones");
        group(int(n / 1000000 % 1000000), "millón", "millones");
    } else {
        group(int(n / 1000000000000LL), "trilhão", "trilhões");
        group(int(n / 1000000000 % 1000), "bilhão", "bilhões");
        group(int(n / 1000000 % 1000), "milhão", "milhões");
    }
    if (n % 1000000 > 0 || n == 0)
        out << underMillion(int(n % 1000000), form);
    return out.join(QLatin1Char(' '));
}

QString spokenText(const QString &original, const QString &lang, const QList<Pronunciation> &pronunciations)
{
    const Tongue t = tongueOf(lang);
    QString text = original;
    cleanMarks(text);

    // The person's words first, longest first, kept out of reach of every other rule.
    QList<Pronunciation> own;
    for (const Pronunciation &p : pronunciations) {
        if (!p.write.trimmed().isEmpty() && !p.say.trimmed().isEmpty())
            own.append({p.write.simplified(), p.say.simplified()});
    }
    std::stable_sort(own.begin(), own.end(), [](const Pronunciation &a, const Pronunciation &b) { return a.write.size() > b.write.size(); });
    constexpr ushort kFirst = 0xE000;
    if (own.size() > 0x1800)
        own.resize(0x1800);
    for (int i = 0; i < own.size(); ++i) {
        QString pattern = QRegularExpression::escape(own.at(i).write);
        pattern.replace(QStringLiteral("\\ "), QStringLiteral("\\s+"));
        text.replace(rx(QStringLiteral("(?<![\\p{L}\\p{N}])%1(?![\\p{L}\\p{N}])").arg(pattern), true), QString(QChar(ushort(kFirst + i))));
    }
    if (t != Tongue::Other) {
        addresses(text, t);
        scripture(text, t);
        dates(text, t);
        times(text, t);
        money(text, t);
        abbreviations(text, t);
        measures(text, t);
        romans(text, t);
        acronyms(text, t);
        numbers(text, t);
        symbols(text, t);
    }
    for (int i = 0; i < own.size(); ++i)
        text.replace(QChar(ushort(kFirst + i)), own.at(i).say);
    static const QRegularExpression spaceBefore = rx(QStringLiteral("\\s+([,.;:!?…])"));
    text.replace(spaceBefore, QStringLiteral("\\1"));
    static const QRegularExpression doubled = rx(QStringLiteral(",(?:\\s*,)+"));
    text.replace(doubled, QStringLiteral(","));
    return text.simplified();
}

bool sentenceGoesOn(const QString &piece, const QString &next)
{
    static const QRegularExpression lastWord = rx(QStringLiteral("(?:^|[\\s(¿¡«\"])([\\p{L}\\p{N}.]+)\\.$"));
    const Match m = lastWord.match(piece);
    if (!m.hasMatch())
        return false;
    const QString word = m.captured(1).toLower();
    // «1. Abre el programa»: the number belongs to what follows.
    static const QRegularExpression counter = rx(QStringLiteral("^\\(?\\d{1,2}\\.$"));
    if (counter.match(piece.trimmed()).hasMatch())
        return true;
    static const QSet<QString> always = [] {
        const QStringList l = words("sr sra srta sres dr dra prof profa ing lic arq av avda ee mr mrs ms st pág págs núm no fig cap vol art gral "
                                    "p e.g i.e a d");
        return QSet<QString>(l.cbegin(), l.cend());
    }();
    // «no.» is a sentence and «No. 5» a number.
    if (word == QLatin1String("no") || word == QLatin1String("a") || word == QLatin1String("p") || word == QLatin1String("d"))
        return word == QLatin1String("no") ? !next.isEmpty() && next.at(0).isDigit()
                                           : next.startsWith(QLatin1String("C.")) || next.startsWith(QLatin1String("m."))
                                                 || next.startsWith(QLatin1String("ej.")) || next.startsWith(QLatin1String("ex."));
    if (always.contains(word))
        return true;
    // An initial: «J. R. R. Tolkien».
    if (word.size() == 1 && word.at(0).isLetter() && m.captured(1).at(0).isUpper())
        return true;
    static const QSet<QString> middle = [] {
        const QStringList l = words("etc uu ud uds vs aprox approx jr inc ltd c m ej ex tel máx mín a.m p.m a.c d.c p.ej p.ex u.s u.s.a");
        return QSet<QString>(l.cbegin(), l.cend());
    }();
    return middle.contains(word) && !next.isEmpty() && (next.at(0).isLower() || next.at(0).isDigit());
}

QString soundKey(const QString &text, const QString &lang)
{
    QString s = text.toLower();
    s.replace(QChar(0x00F1), QStringLiteral("ny"));
    s = s.normalized(QString::NormalizationForm_D);
    const Tongue t = tongueOf(lang);
    QString out;
    out.reserve(s.size());
    for (const QChar c : std::as_const(s)) {
        if (c.isLetterOrNumber())
            out += c;
    }
    if (t == Tongue::Es) {
        static const QRegularExpression soft(QStringLiteral("c(?=[ei])"));
        out.replace(QStringLiteral("ch"), QStringLiteral("1"));
        out.replace(QLatin1Char('v'), QLatin1Char('b'));
        out.remove(QLatin1Char('h'));
        out.replace(QStringLiteral("ll"), QStringLiteral("y"));
        out.replace(QStringLiteral("qu"), QStringLiteral("k"));
        out.replace(soft, QStringLiteral("s"));
        out.replace(QLatin1Char('c'), QLatin1Char('k'));
        out.replace(QLatin1Char('z'), QLatin1Char('s'));
        out.replace(QLatin1Char('w'), QLatin1Char('u'));
    }
    // A doubled letter sounds once.
    for (qsizetype i = out.size() - 1; i > 0; --i) {
        if (out.at(i) == out.at(i - 1))
            out.remove(i, 1);
    }
    return out;
}

int writtenHisses(const QString &spoken, const QString &lang)
{
    if (lang != QLatin1String("es"))
        return -1;
    static const QRegularExpression hiss(QStringLiteral("ch|c(?=[ei\u00e9\u00ed])|[szx]"), QRegularExpression::CaseInsensitiveOption);
    int count = 0;
    for (auto it = hiss.globalMatch(spoken); it.hasNext(); it.next())
        ++count;
    return count;
}

namespace {

// Stands for a number that one side has in figures and the other in words.
constexpr QChar kAnyNumber(0xE000);

// «27 heures» is «vingt-sept heures», in a language whose numbers are not known here: the figures the
// other side does not have match whatever is said in their place. Returns the most letters each may
// take, in order: twice what it has in English, as no other language is much longer.
QList<int> looseFigures(QString &key, const QString &other)
{
    QList<int> most;
    static const QRegularExpression figures(QStringLiteral("\\d+"));
    replaceEach(key, figures, [&](const Match &m) {
        if (other.contains(m.captured()))
            return m.captured();
        most << 2 * int(soundKey(numberWords(m.captured().left(15).toLongLong(), QStringLiteral("en")), QStringLiteral("en")).size());
        return QString(kAnyNumber);
    });
    return most;
}

} // namespace

bool SpeechMatch::good() const
{
    return ratio >= 0.88 && edgeGap < 3 && innerGap < 5;
}

SpeechMatch compareSpeech(const QString &expected, const QString &heard, const QString &lang, const QList<Pronunciation> &pronunciations)
{
    QString want = soundKey(spokenText(expected, lang, pronunciations), lang);
    // Whisper closes a silent tail with a phrase of its own («you», «Gracias por ver el video»).
    static const QRegularExpression tail =
        rx(QStringLiteral("[\\s.,!¡?¿]*(?:you|thank you(?: for watching)?|thanks for watching|gracias(?: por ver(?: el v[ií]deo)?)?|obrigado|"
                          "subt[ií]tulos.{0,60})[\\s.!]*$"), true);
    QString said = heard;
    const Match extra = tail.match(said);
    if (extra.hasMatch() && extra.capturedStart() > 0 && !tail.match(expected).hasMatch())
        said.truncate(extra.capturedStart());
    QString got = soundKey(spokenText(said, lang, pronunciations), lang);
    QList<int> mostWant;
    QList<int> mostGot;
    if (tongueOf(lang) == Tongue::Other) {
        const QString written = want;
        mostWant = looseFigures(want, got);
        mostGot = looseFigures(got, written);
    }

    SpeechMatch out;
    const int n = int(want.size());
    const int m = int(got.size());
    if (n == 0 || m == 0) {
        out.ratio = n == m ? 1.0 : 0.0;
        out.edgeGap = std::max(n, m);
        return out;
    }
    std::vector<int> cost(size_t(n + 1) * size_t(m + 1));
    const auto at = [&](int i, int j) -> int & { return cost[size_t(i) * size_t(m + 1) + size_t(j)]; };
    for (int i = 0; i <= n; ++i)
        at(i, 0) = i;
    for (int j = 0; j <= m; ++j)
        at(0, j) = j;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            const bool any = want.at(i - 1) == kAnyNumber || got.at(j - 1) == kAnyNumber;
            at(i, j) = std::min({at(i - 1, j) + (got.at(j - 1) != kAnyNumber), at(i, j - 1) + (want.at(i - 1) != kAnyNumber),
                                 at(i - 1, j - 1) + (!any && want.at(i - 1) != got.at(j - 1))});
        }
    }
    out.ratio = 1.0 - double(at(n, m)) / std::max(n, m);
    // Back along the best path: how many letters in a row are wrong, and where. One right letter in
    // the middle of a lost word does not break the run.
    int i = n;
    int j = m;
    int run = 0;
    int right = 0;
    bool edge = true; // from the end of the sentence
    int taken = 1; // letters of the number at hand
    const auto close = [&](bool atEdge) {
        (atEdge ? out.edgeGap : out.innerGap) = std::max(atEdge ? out.edgeGap : out.innerGap, run);
        run = 0;
    };
    while (i > 0 || j > 0) {
        // A number in figures takes the letters of the other side one by one, and then itself.
        if (i > 0 && j > 0 && (want.at(i - 1) == kAnyNumber || got.at(j - 1) == kAnyNumber)) {
            if (at(i, j) == at(i - 1, j - 1)) {
                int most = taken;
                if (got.at(j - 1) == kAnyNumber)
                    most = mostGot.takeLast();
                if (want.at(i - 1) == kAnyNumber)
                    most = mostWant.takeLast();
                out.innerGap = std::max(out.innerGap, taken - most); // words went with the number
                taken = 1;
                --i;
                --j;
                right = 2;
                if (run > 0)
                    close(edge);
                edge = false;
                continue;
            }
            if (got.at(j - 1) == kAnyNumber && at(i, j) == at(i - 1, j)) {
                ++taken;
                --i;
                continue;
            }
            if (want.at(i - 1) == kAnyNumber && at(i, j) == at(i, j - 1)) {
                ++taken;
                --j;
                continue;
            }
        }
        if (i > 0 && j > 0 && want.at(i - 1) == got.at(j - 1) && at(i, j) == at(i - 1, j - 1)) {
            if (++right >= 2 && run > 0) {
                close(edge);
                edge = false;
            } else if (right >= 2) {
                edge = false;
            }
            --i;
            --j;
            continue;
        }
        right = 0;
        ++run;
        if (i > 0 && j > 0 && at(i, j) == at(i - 1, j - 1) + 1) {
            --i;
            --j;
        } else if (i > 0 && at(i, j) == at(i - 1, j) + 1) {
            --i;
        } else {
            --j;
        }
    }
    if (run > 0)
        close(true);
    return out;
}

} // namespace drift

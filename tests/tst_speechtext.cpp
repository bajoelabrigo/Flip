#include <QtTest/QtTest>

#include "engine/SpeechText.h"

using namespace drift;

// What the voice is given to say: numbers, measures and names in words (0.42).
class TestSpeechText : public QObject
{
    Q_OBJECT

private slots:
    void numbers_data();
    void numbers();
    void spoken_data();
    void spoken();
    void pronunciations();
    void sentenceEnds();
    void heardAgainstWritten_data();
    void heardAgainstWritten();
};

void TestSpeechText::numbers_data()
{
    QTest::addColumn<qint64>("n");
    QTest::addColumn<QString>("lang");
    QTest::addColumn<int>("form");
    QTest::addColumn<QString>("words");
    const auto row = [](qint64 n, const char *lang, NumberForm form, const char *words) {
        QTest::newRow(qPrintable(QStringLiteral("%1 %2 %3").arg(QLatin1String(lang)).arg(n).arg(int(form)))) << n << QString::fromLatin1(lang) << int(form) << QString::fromUtf8(words);
    };
    const auto P = NumberForm::Plain;
    const auto M = NumberForm::Masculine;
    const auto F = NumberForm::Feminine;
    row(0, "es", P, "cero");
    row(1, "es", P, "uno");
    row(21, "es", M, "veintiún");
    row(31, "es", F, "treinta y una");
    row(100, "es", P, "cien");
    row(101, "es", P, "ciento uno");
    row(500, "es", F, "quinientas");
    row(438, "es", P, "cuatrocientos treinta y ocho");
    row(1000, "es", P, "mil");
    row(1986, "es", P, "mil novecientos ochenta y seis");
    row(21000, "es", P, "veintiún mil");
    row(200000, "es", F, "doscientas mil");
    row(1000000, "es", P, "un millón");
    row(2350001, "es", P, "dos millones trescientos cincuenta mil uno");
    row(3000000000LL, "es", P, "tres mil millones");
    row(0, "en", P, "zero");
    row(14, "en", P, "fourteen");
    row(438, "en", P, "four hundred thirty-eight");
    row(1200000, "en", P, "one million two hundred thousand");
    row(2, "pt", F, "duas");
    row(123, "pt", P, "cento e vinte e três");
    row(1100, "pt", P, "mil e cem");
    row(1234, "pt", P, "mil duzentos e trinta e quatro");
    row(2000000, "pt", P, "dois milhões");
}

void TestSpeechText::numbers()
{
    QFETCH(qint64, n);
    QFETCH(QString, lang);
    QFETCH(int, form);
    QFETCH(QString, words);
    QCOMPARE(numberWords(n, lang, NumberForm(form)), words);
}

void TestSpeechText::spoken_data()
{
    QTest::addColumn<QString>("lang");
    QTest::addColumn<QString>("written");
    QTest::addColumn<QString>("said");
    int i = 0;
    const auto row = [&i](const char *lang, const char *written, const char *said) {
        QTest::newRow(qPrintable(QStringLiteral("%1-%2").arg(QLatin1String(lang)).arg(++i))) << QString::fromLatin1(lang) << QString::fromUtf8(written) << QString::fromUtf8(said);
    };
    // Plain writing stays as it is.
    row("es", "Hola, ¿cómo estás? ¡Muy bien!", "Hola, ¿cómo estás? ¡Muy bien!");
    row("en", "It's a well-known story… isn't it?", "It's a well-known story… isn't it?");
    // Measures
    row("es", "Mide 5 cm y la última más de 14 m.", "Mide cinco centímetros y la última más de catorce metros.");
    row("es", "Pesa 1 kg, va a 120 km/h y hace 21 °C.", "Pesa un kilo, va a ciento veinte kilómetros por hora y hace veintiún grados.");
    row("es", "Dura 1 h, 21 min y 2.5 s", "Dura una hora, veintiún minutos y dos punto cinco segundos");
    row("es", "Entre 10-20 kg", "Entre diez a veinte kilos");
    row("es", "El video va a 60 fps en 1080p o 4K, de 1920x1080", "El video va a sesenta cuadros por segundo en mil ochenta pe o cuatro ka, de mil novecientos veinte por mil ochenta");
    row("es", "Animación 3D de 200 MB", "Animación tres de de doscientos megas");
    row("en", "The domino is 5 cm wide and 14 m tall, at 60 fps", "The domino is five centimeters wide and fourteen meters tall, at sixty frames per second");
    row("en", "In 1080p, 720p and 4K", "In ten eighty P, seven twenty P and four K");
    row("pt", "Mede 1 m e pesa 2,5 kg", "Mede um metro e pesa dois vírgula cinco quilos");
    // Numbers with their noun
    row("es", "Hay 1 ficha, 21 videos y 200 personas", "Hay una ficha, veintiún videos y doscientas personas");
    row("es", "El paso 1 y el capítulo 21", "El paso uno y el capítulo veintiuno");
    row("es", "Tiene 31 días y 1 problema", "Tiene treinta y un días y un problema");
    row("es", "Más de 1,500 fichas, 1.500 videos y 1.234.567,89", "Más de mil quinientas fichas, mil quinientos videos y un millón doscientos treinta y cuatro mil quinientos sesenta y siete coma ochenta y nueve");
    row("es", "El 0.5 y el 3,14", "El cero punto cinco y el tres coma catorce");
    row("es", "Hace -5 grados", "Hace menos cinco grados");
    row("es", "Agente 007", "Agente cero cero siete");
    row("es", "La versión 0.42.0 ya salió", "La versión cero punto cuarenta y dos punto cero ya salió");
    row("es", "Es el 100 % gratis, 1% de error", "Es el cien por ciento gratis, uno por ciento de error");
    row("en", "3.141 and 1,500 dominoes, 25% off", "three point one four one and one thousand five hundred dominoes, twenty-five percent off");
    row("pt", "2 pessoas e 1.500 fichas", "duas pessoas e mil e quinhentas fichas");
    // Money
    row("es", "Cuesta $10.50 o US$ 1", "Cuesta diez dólares con cincuenta centavos o un dólar");
    row("es", "Son S/ 25 y 3 €", "Son veinticinco soles y tres euros");
    row("es", "Vale $5 millones y $20/mes", "Vale cinco millones de dólares y veinte dólares al mes");
    row("en", "It costs $20/month or $1.5 million", "It costs twenty dollars a month or one point five million dollars");
    row("pt", "Custa R$ 2,50", "Custa dois reais e cinquenta centavos");
    // Dates and times
    row("es", "El 31/12/2026 a las 10:30 p. m. del 1 de enero", "El treinta y uno de diciembre de dos mil veintiséis a las diez y treinta de la noche del primero de enero");
    row("es", "A la 1:05 y a las 3 pm", "A la una y cinco y a las tres de la tarde");
    row("en", "On December 31, 2026 at 10:05 am", "On December thirty-first, twenty twenty-six at ten oh five A M");
    row("en", "In 1999 and 2007", "In nineteen ninety-nine and two thousand seven");
    row("pt", "Às 14:30", "Às quatorze e trinta");
    // Scripture
    row("es", "Lee Juan 3:16 y 1 Corintios 13:4-7.", "Lee Juan tres dieciséis y primera de Corintios trece, del cuatro al siete.");
    row("es", "Salmo 23:1", "Salmo veintitrés uno");
    row("en", "Read John 3:16 and 1 Corinthians 13:4-7", "Read John three sixteen and First Corinthians thirteen, four to seven");
    // Ordinals, Roman numerals, fractions
    row("es", "El 1.er video, la 3ª parte y el 2º", "El primer video, la tercera parte y el segundo");
    row("es", "Siglo XXI, Juan Pablo II y la II Guerra Mundial", "Siglo veintiuno, Juan Pablo segundo y la segunda Guerra Mundial");
    row("es", "Parte 1/3, 3/4 de hora", "Parte uno de tres, tres cuartos de hora");
    row("en", "The 1st and 23rd, World War II", "The first and twenty-third, World War two");
    // Initials, addresses, abbreviations
    row("es", "El MCP de tu PC guarda un MP4 y un PDF", "El eme ce pe de tu pe ce guarda un eme pe cuatro y un pe de efe");
    row("es", "¡NO lo hagas GRATIS en la NASA!", "¡NO lo hagas GRATIS en la NASA!");
    row("es", "Entra en getflipstudio.com/claude.", "Entra en getflipstudio punto com barra claude.");
    row("en", "Go to https://getflipstudio.com/", "Go to getflipstudio dot com");
    row("es", "El Sr. Pérez vive en EE. UU., etc.", "El señor Pérez vive en Estados Unidos, etcétera.");
    row("en", "Mr. Smith, e.g. the U.S. team", "Mister Smith, for example the U S team");
    row("es", "Hola 😀 **amigo** & familia", "Hola amigo y familia");
    row("es", "Texto → imagen", "Texto, imagen");
    row("es", "Formato 9:16 y RTX 5060", "Formato nueve dieciséis y erre te equis cinco mil sesenta");
    // The domino script, whole.
    row("es", "Cuesta 0 dólares: hay 438 fichas, 24 s de video y ningún motor de $1,000.",
        "Cuesta cero dólares: hay cuatrocientas treinta y ocho fichas, veinticuatro segundos de video y ningún motor de mil dólares.");
    row("es", "Usa Flip Studio 0.42 con Qwen3-TTS (1.7B).", "Usa Flip Studio cero punto cuarenta y dos con Qwen tres-te te ese (uno punto siete B).");
    // A language it does not know is left alone but for the marks.
    row("fr", "Il y a 5 chats 😀", "Il y a 5 chats");
}

void TestSpeechText::spoken()
{
    QFETCH(QString, lang);
    QFETCH(QString, written);
    QFETCH(QString, said);
    QCOMPARE(spokenText(written, lang), said);
}

void TestSpeechText::pronunciations()
{
    const QList<Pronunciation> own{{QStringLiteral("Claude"), QStringLiteral("Clod")},
                                   {QStringLiteral("Claude Code"), QStringLiteral("Clod Coud")},
                                   {QStringLiteral("MCP"), QStringLiteral("eme ce pe 2")}};
    QCOMPARE(spokenText(QStringLiteral("Abre claude, Claude  Code y el MCP. Claudette no."), QStringLiteral("es"), own),
             QStringLiteral("Abre Clod, Clod Coud y el eme ce pe 2. Claudette no."));
    QCOMPARE(spokenText(QStringLiteral("Bonjour Claude"), QStringLiteral("fr"), own), QStringLiteral("Bonjour Clod"));
    QCOMPARE(spokenText(QStringLiteral("a"), QStringLiteral("es"), {{QString(), QStringLiteral("x")}}), QStringLiteral("a"));
}

void TestSpeechText::sentenceEnds()
{
    QVERIFY(sentenceGoesOn(QStringLiteral("Llegó el Sr."), QStringLiteral("Pérez")));
    QVERIFY(sentenceGoesOn(QStringLiteral("Vive en EE."), QStringLiteral("UU.")));
    QVERIFY(sentenceGoesOn(QStringLiteral("1."), QStringLiteral("Abre Flip")));
    QVERIFY(sentenceGoesOn(QStringLiteral("Fichas, colores, etc."), QStringLiteral("y más")));
    QVERIFY(!sentenceGoesOn(QStringLiteral("Fichas, colores, etc."), QStringLiteral("Luego sigue")));
    QVERIFY(!sentenceGoesOn(QStringLiteral("Llegó en 2026."), QStringLiteral("Luego")));
    QVERIFY(!sentenceGoesOn(QStringLiteral("Dijo que no."), QStringLiteral("Y se fue")));
    QVERIFY(!sentenceGoesOn(QStringLiteral("Hola."), QStringLiteral("adiós")));
}

void TestSpeechText::heardAgainstWritten_data()
{
    QTest::addColumn<QString>("lang");
    QTest::addColumn<QString>("written");
    QTest::addColumn<QString>("heard");
    QTest::addColumn<bool>("good");
    const auto row = [](const char *name, const char *lang, const char *written, const char *heard, bool good) {
        QTest::newRow(name) << QString::fromLatin1(lang) << QString::fromUtf8(written) << QString::fromUtf8(heard) << good;
    };
    row("same", "es", "Hoy vamos a hacer un video.", "Hoy vamos a hacer un video.", true);
    row("spelling", "es", "Hoy vamos a hacer un vídeo.", "oi bamos aser un video", true);
    row("figures", "es", "La última mide más de catorce metros.", "La última mide más de 14 m.", true);
    row("closing phrase", "en", "One domino alone is not impressive.", "One domino alone is not impressive. you", true);
    row("split name", "es", "Entra en getflipstudio.com y descárgalo.", "Entra en Get Flip Studio punto com y descárgalo.", true);
    row("first word lost", "es", "Las fichas caen una tras otra sin parar.", "fichas caen una tras otra sin parar.", false);
    row("last word lost", "es", "Las fichas caen una tras otra sin parar.", "Las fichas caen una tras otra sin", false);
    row("word added", "es", "Esta ficha mide cinco centímetros.", "A la esta ficha mide cinco centímetros.", false);
    row("word swapped", "es", "Pide menos distancia entre las piezas del final.", "Pide menos cansancio entre las piezas del final.", false);
    row("cut in half", "en", "Blender is free too, but you have to learn it.", "Blender is free too.", false);
    // A language whose numbers are not known: figures are as good as the words.
    row("figures in French", "fr", "La caisse est arrivée après vingt-sept heures.", "La caisse est arrivée après 27 heures. ...", true);
    row("figures in German", "de", "Die Kiste kam nach siebenundzwanzig Stunden an.", "Die Kiste kam nach 27 Stunden an.", true);
    row("written in figures", "it", "La cassa arrivò dopo 27 ore.", "La cassa arrivò dopo ventisette ore.", true);
    row("number first", "fr", "Vingt-sept heures plus tard, il est sorti.", "27 heures plus tard, il est sorti.", true);
    row("number last", "de", "Sie war sechsundzwanzig.", "Sie war 26.", true);
    row("same figures", "fr", "En 1849, il est parti.", "En 1849, il est parti.", true);
    row("figures, words lost", "fr", "La caisse est arrivée après vingt-sept heures de voyage.", "La caisse 27.", false);
    row("figures, word swapped", "fr", "La caisse est arrivée après vingt-sept heures.", "La voiture est arrivée après 27 heures.", false);
    row("nothing", "es", "Hola a todos.", "", false);
}

void TestSpeechText::heardAgainstWritten()
{
    QFETCH(QString, lang);
    QFETCH(QString, written);
    QFETCH(QString, heard);
    QFETCH(bool, good);
    const SpeechMatch m = compareSpeech(written, heard, lang);
    QVERIFY2(m.good() == good, qPrintable(QStringLiteral("ratio %1, edge %2, inner %3").arg(m.ratio).arg(m.edgeGap).arg(m.innerGap)));
}

QTEST_APPLESS_MAIN(TestSpeechText)
#include "tst_speechtext.moc"

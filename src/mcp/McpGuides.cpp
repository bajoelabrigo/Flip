#include "mcp/McpGuides.h"

#include "mcp/McpJson.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>

namespace drift::mcp {
namespace {

struct Guide
{
    QString name;
    QString about;
    QString hint; // what to write after the command; empty for a guide that takes nothing
    QString text;
};

Guide readGuide(const QString &path, const QString &name)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return {};
    QString text = QString::fromUtf8(file.readAll());
    text.remove(QLatin1Char('\r'));
    Guide guide{name, {}, {}, text};
    static const QRegularExpression head(QStringLiteral("\\A---\\n(.*?)\\n---\\n"), QRegularExpression::DotMatchesEverythingOption);
    const QRegularExpressionMatch match = head.match(text);
    if (!match.hasMatch())
        return guide;
    guide.text = text.mid(match.capturedEnd()).trimmed();
    for (const QString &line : match.captured(1).split(QLatin1Char('\n'))) {
        const int colon = line.indexOf(QLatin1Char(':'));
        QString value = line.mid(colon + 1).trimmed();
        if (value.size() > 1 && value.startsWith(QLatin1Char('"')) && value.endsWith(QLatin1Char('"')))
            value = value.mid(1, value.size() - 2);
        if (line.startsWith(QLatin1String("description:")))
            guide.about = value;
        else if (line.startsWith(QLatin1String("argument-hint:")))
            guide.hint = value;
    }
    return guide;
}

QList<Guide> guides()
{
    QList<Guide> out;
    const QString dir = pluginDir();
    if (dir.isEmpty())
        return out;
    for (const QFileInfo &file : QDir(dir + QStringLiteral("/commands")).entryInfoList({QStringLiteral("*.md")}, QDir::Files, QDir::Name))
        out.append(readGuide(file.filePath(), file.completeBaseName()));
    for (const QFileInfo &skill : QDir(dir + QStringLiteral("/skills")).entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name)) {
        const QString path = skill.filePath() + QStringLiteral("/SKILL.md");
        if (!QFileInfo(path).isFile())
            continue;
        const Guide whole = readGuide(path, skill.fileName());
        out.append(whole);
        // The styles of a skill are topics too, each with the steps they share: «What do you want to make?» asks for one.
        for (const QFileInfo &file : QDir(skill.filePath() + QStringLiteral("/references")).entryInfoList({QStringLiteral("escena-*.md")}, QDir::Files, QDir::Name)) {
            Guide style = readGuide(file.filePath(), file.completeBaseName());
            style.text += QStringLiteral("\n\n---\n\n") + whole.text;
            out.append(style);
        }
    }
    return out;
}

const QString kSkillNote = QStringLiteral("\n\n(Where this names a skill, read it with how_to({topic}).)");

} // namespace

QString pluginDir()
{
    const QString forced = qEnvironmentVariable("DRIFT_PLUGIN_DIR");
    if (!forced.isEmpty())
        return forced;
    const QDir app(QCoreApplication::applicationDirPath());
    for (const char *place : {"plugin/flip-studio", "../Resources/plugin/flip-studio"}) {
        const QString dir = QDir::cleanPath(app.filePath(QLatin1String(place)));
        if (QFileInfo::exists(dir + QStringLiteral("/.claude-plugin/plugin.json")))
            return dir;
    }
    return {};
}

QJsonArray guidePrompts()
{
    QJsonArray out;
    for (const Guide &guide : guides()) {
        out.append(QJsonObject{{QStringLiteral("name"), guide.name},
                               {QStringLiteral("description"), guide.about},
                               {QStringLiteral("arguments"),
                                QJsonArray{QJsonObject{{QStringLiteral("name"), QStringLiteral("idea")},
                                                       {QStringLiteral("description"), guide.hint.isEmpty() ? guide.about.left(80) : guide.hint},
                                                       {QStringLiteral("required"), false}}}}});
    }
    return out;
}

QJsonObject guidePrompt(const QString &name, const QJsonObject &arguments)
{
    for (const Guide &guide : guides()) {
        if (guide.name != name)
            continue;
        const QString idea = arguments.value(QStringLiteral("idea")).toString().trimmed();
        QString text = guide.text;
        const bool takes = text.contains(QLatin1String("$ARGUMENTS")) || text.contains(QLatin1String("$0"));
        const QStringList words = idea.split(QLatin1Char(' '), Qt::SkipEmptyParts);
        text.replace(QLatin1String("$0"), words.value(0));
        text.replace(QLatin1String("$1"), words.value(1));
        text.replace(QLatin1String("$ARGUMENTS"), idea);
        if (!takes && !idea.isEmpty())
            text += QStringLiteral("\n\n") + idea;
        return {{QStringLiteral("description"), guide.about},
                {QStringLiteral("messages"),
                 QJsonArray{QJsonObject{{QStringLiteral("role"), QStringLiteral("user")},
                                        {QStringLiteral("content"), QJsonObject{{QStringLiteral("type"), QStringLiteral("text")},
                                                                                {QStringLiteral("text"), text + kSkillNote}}}}}}};
    }
    return {};
}

QJsonObject howTo(const QString &topic)
{
    const QList<Guide> all = guides();
    if (all.isEmpty())
        return err("not_installed", QStringLiteral("The plugin folder is missing from this installation"));
    QStringList names;
    QJsonObject topics;
    for (const Guide &guide : all) {
        if (guide.name == topic)
            return ok({{QStringLiteral("topic"), topic}, {QStringLiteral("guide"), guide.text + kSkillNote}});
        names.append(guide.name);
        topics.insert(guide.name, guide.about);
    }
    if (!topic.isEmpty())
        return err("not_found", QStringLiteral("topic must be one of %1").arg(names.join(QStringLiteral(", "))));
    return ok({{QStringLiteral("topics"), topics}});
}

} // namespace drift::mcp

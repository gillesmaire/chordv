#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QDebug>
#include <QFile>
#include <QFileInfo>
#include <QMap>
#include <QRegularExpression>
#include <QSet>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QTextStream>
#include <QVector>

struct GrooveInfo
{
    QString name;
    QString library;
    QString groove;
    QString family;
    int variant = 0;
    QString ending;
};

struct LibraryStats
{
    int files = 0;
    int definitions = 0;
    int grooves = 0;
};

static bool isEndingGroove(const QString &name)
{
    static const QRegularExpression endingRx(
        R"((?:END(?:ING)?[A-Z0-9]*|FILL[A-Z0-9]*)$)",
        QRegularExpression::CaseInsensitiveOption);

    return endingRx.match(name).hasMatch();
}

static QString findEnding(const QString &grooveName,
                          const QString &family,
                          const QStringList &endingNames)
{
    const QStringList bases = (grooveName.compare(family,
                                                   Qt::CaseInsensitive) == 0)
        ? QStringList{grooveName}
        : QStringList{grooveName, family};

    // Priorité aux fins explicitement associées au groove ou à sa famille.
    for (const QString &base : bases)
    {
        const QStringList suffixes{"End", "Ending", "Fill"};

        for (const QString &suffix : suffixes)
        {
            const QString candidate = base + suffix;

            for (const QString &ending : endingNames)
            {
                if (ending.compare(candidate, Qt::CaseInsensitive) == 0)
                    return ending;
            }
        }

        // Accepte aussi End1, EndingA, FillA, etc.
        for (const QString &ending : endingNames)
        {
            if (!ending.startsWith(base, Qt::CaseInsensitive))
                continue;

            const QString tail = ending.mid(base.size());
            if (tail.startsWith("End", Qt::CaseInsensitive)
                || tail.startsWith("Ending", Qt::CaseInsensitive)
                || tail.startsWith("Fill", Qt::CaseInsensitive))
            {
                return ending;
            }
        }
    }

    return {};
}

static bool readLibrary(const QString &libPath,
                        QMap<QString, GrooveInfo> &grooves,
                        QMap<QString, LibraryStats> &stats,
                        QSet<QString> &libraries)
{
    static const QRegularExpression defGrooveRx(
        R"(^\s*DefGroove\s+([^\s/]+))",
        QRegularExpression::CaseInsensitiveOption);

    static const QRegularExpression variantRx(R"(^(.+?)([1-4])$)");

    QDirIterator it(libPath,
                    QStringList{"*.mma"},
                    QDir::Files | QDir::Readable,
                    QDirIterator::Subdirectories);

    int filesFound = 0;
    int filesOpened = 0;

    while (it.hasNext())
    {
        const QString fileName = it.next();
        ++filesFound;

        QString relativePath = QDir(libPath).relativeFilePath(fileName);
        relativePath.replace('\\', '/');

        const QStringList pathParts = relativePath.split('/', Qt::SkipEmptyParts);
        if (pathParts.size() < 2)
        {
            qWarning().noquote()
                << "Ignoring MMA file directly under lib/:" << fileName;
            continue;
        }

        const QString library = pathParts.first();
        const QString libraryKey = library.toCaseFolded();
        libraries.insert(libraryKey);

        LibraryStats &libraryStats = stats[library];
        ++libraryStats.files;

        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            qWarning().noquote()
                << "Cannot open:" << fileName << file.errorString();
            continue;
        }
        ++filesOpened;

        QStringList definitions;
        QTextStream in(&file);

        while (!in.atEnd())
        {
            QString line = in.readLine();
            if (!line.isEmpty() && line.at(0) == QChar::ByteOrderMark)
                line.remove(0, 1);

            const auto match = defGrooveRx.match(line.trimmed());
            if (!match.hasMatch())
                continue;

            const QString grooveName = match.captured(1).trimmed();
            if (grooveName.isEmpty())
                continue;

            bool alreadyPresent = false;
            for (const QString &existing : definitions)
            {
                if (existing.compare(grooveName, Qt::CaseInsensitive) == 0)
                {
                    alreadyPresent = true;
                    break;
                }
            }

            if (!alreadyPresent)
            {
                definitions << grooveName;
                ++libraryStats.definitions;
            }
        }

        QStringList endingNames;
        for (const QString &grooveName : definitions)
        {
            if (isEndingGroove(grooveName))
                endingNames << grooveName;
        }

        for (const QString &grooveName : definitions)
        {
            if (isEndingGroove(grooveName))
                continue;

            GrooveInfo info;
            info.name = library + ":" + grooveName;
            info.library = library;
            info.groove = grooveName;

            const auto variantMatch = variantRx.match(grooveName);
            if (variantMatch.hasMatch())
            {
                info.family = variantMatch.captured(1);
                info.variant = variantMatch.captured(2).toInt();
            }
            else
            {
                info.family = grooveName;
                info.variant = 0;
            }

            info.ending = findEnding(grooveName, info.family, endingNames);

            const QString key = info.name.toCaseFolded();
            if (!grooves.contains(key))
            {
                grooves.insert(key, info);
                ++libraryStats.grooves;
            }
        }
    }

    qInfo() << "MMA files found:" << filesFound
            << "- opened:" << filesOpened;

    return filesOpened > 0;
}

static bool tableHasRequiredColumns(QSqlDatabase &db)
{
    QSet<QString> columns;
    QSqlQuery query(db);

    if (!query.exec("PRAGMA table_info(MMAGrooves)"))
    {
        qCritical().noquote()
            << "Cannot inspect MMAGrooves:" << query.lastError().text();
        return false;
    }

    while (query.next())
        columns.insert(query.value(1).toString().toLower());

    const QStringList required{
        "id", "name", "library", "groove", "family", "variant", "ending"
    };

    for (const QString &column : required)
    {
        if (!columns.contains(column))
        {
            qCritical().noquote()
                << "Missing column in MMAGrooves:" << column;
            return false;
        }
    }

    return true;
}

static bool rebuildDatabase(QSqlDatabase &db,
                            const QMap<QString, GrooveInfo> &grooves,
                            const QSet<QString> &systemLibraries)
{
    QVector<GrooveInfo> preserved;

    QSqlQuery oldRows(db);

    if (!oldRows.exec(
            "SELECT Name, Library, Groove, Family, Variant, Ending "
            "FROM MMAGrooves"))
    {
        qCritical() << oldRows.lastError().text();
        return false;
    }

    while (oldRows.next())
    {
        const QString library = oldRows.value(1).toString();

        if (systemLibraries.contains(library.toCaseFolded()))
            continue;

        GrooveInfo info;
        info.name = oldRows.value(0).toString();
        info.library = library;
        info.groove = oldRows.value(2).toString();
        info.family = oldRows.value(3).toString();
        info.variant = oldRows.value(4).toInt();
        info.ending = oldRows.value(5).toString();

        preserved << info;
    }

    oldRows.finish();

    QSet<QString> mapColumns;
    QSqlQuery mapInfo(db);

    if (!mapInfo.exec("PRAGMA table_info(GrooveCategoryMap)"))
    {
        qCritical() << mapInfo.lastError().text();
        return false;
    }

    while (mapInfo.next())
        mapColumns.insert(mapInfo.value(1).toString().toLower());

    if (!mapColumns.contains("categoryid")
        || !mapColumns.contains("groovename"))
    {
        qCritical() << "Invalid GrooveCategoryMap table.";
        return false;
    }

    QMap<QString, int> categoryIds;
    QSqlQuery categoryQuery(db);

    if (!categoryQuery.exec(
            "SELECT ID, Name FROM GrooveCategories"))
    {
        qCritical() << categoryQuery.lastError().text();
        return false;
    }

    while (categoryQuery.next())
    {
        categoryIds[categoryQuery.value(1).toString()] =
            categoryQuery.value(0).toInt();
    }

    if (categoryIds.isEmpty())
    {
        qCritical() << "No groove categories found.";
        return false;
    }

    categoryQuery.finish();

    static const QRegularExpression subGrooveRx(
        R"((?:END(?:ING)?[A-Z0-9]*|INTRO[A-Z0-9]*|FILL[A-Z0-9]*|PLUS[A-Z0-9]*|SUS[A-Z0-9]*)$)",
        QRegularExpression::CaseInsensitiveOption
    );

    QMap<QString, QString> genericGrooves;

    auto addGenericGroove = [&](const GrooveInfo &info)
    {
        if (subGrooveRx.match(info.groove).hasMatch())
            return;

        QString family = info.family.trimmed();

        if (family.isEmpty())
            family = info.groove;

        const QString name = info.library + ":" + family;

        genericGrooves.insert(name.toCaseFolded(), name);
    };

    for (const GrooveInfo &info : preserved)
        addGenericGroove(info);

    for (auto it = grooves.cbegin(); it != grooves.cend(); ++it)
        addGenericGroove(it.value());

    if (genericGrooves.isEmpty())
    {
        qCritical() << "No generic grooves found.";
        return false;
    }

    QMap<QString, QStringList> rules;

    rules.insert("French Chanson", QStringList()
        << "chanson" << "musette" << "guinguette" << "java"
        << "frenchwaltz" << "balmusette");

    rules.insert("Jazz", QStringList()
        << "jazz" << "swing" << "bebop" << "bigband"
        << "dixie" << "ragtime" << "foxtrot" << "charleston");

    rules.insert("Blues", QStringList()
        << "blues" << "boogie" << "hillcountry");

    rules.insert("Rock", QStringList()
        << "rock" << "metal" << "punk" << "hardrock" << "grunge");

    rules.insert("Pop", QStringList()
        << "pop" << "ballad" << "rb" << "r&b"
        << "soul" << "motown" << "bubble");

    rules.insert("Folk / Country", QStringList()
        << "folk" << "country" << "bluegrass"
        << "western" << "americana" << "celtic");

    rules.insert("Latin", QStringList()
        << "latin" << "bossa" << "samba" << "salsa"
        << "mambo" << "rumba" << "rhumba" << "cha"
        << "bolero" << "merengue" << "calypso"
        << "coladeira" << "morna" << "cuban" << "son");

    rules.insert("World Music", QStringList()
        << "afro" << "reggae" << "ska" << "zydeco"
        << "desert" << "world" << "oriental" << "middleeast");

    rules.insert("Dance", QStringList()
        << "dance" << "disco" << "techno" << "trance"
        << "house" << "rave" << "twist" << "jive" << "quickstep");

    rules.insert("Classical", QStringList()
        << "classical" << "serenade" << "hymn" << "waltz" << "march");

    rules.insert("Ambient", QStringList()
        << "ambient" << "atmosphere" << "soundscape");

    if (!db.transaction())
    {
        qCritical() << db.lastError().text();
        return false;
    }

    QSqlQuery remove(db);

    if (!remove.exec("DELETE FROM MMAGrooves"))
    {
        qCritical() << remove.lastError().text();
        db.rollback();
        return false;
    }

    QSqlQuery insert(db);

    if (!insert.prepare(
            "INSERT INTO MMAGrooves "
            "(Id, Name, Library, Groove, Family, Variant, Ending) "
            "VALUES (:id, :name, :library, :groove, :family, :variant, :ending)"))
    {
        qCritical() << insert.lastError().text();
        db.rollback();
        return false;
    }

    int id = 1;

    auto insertGroove = [&](const GrooveInfo &info) -> bool
    {
        insert.bindValue(":id", id++);
        insert.bindValue(":name", info.name);
        insert.bindValue(":library", info.library);
        insert.bindValue(":groove", info.groove);
        insert.bindValue(":family", info.family);
        insert.bindValue(":variant", info.variant);
        insert.bindValue(":ending", info.ending);

        return insert.exec();
    };

    for (const GrooveInfo &info : preserved)
    {
        if (!insertGroove(info))
        {
            qCritical() << insert.lastError().text();
            db.rollback();
            return false;
        }
    }

    for (auto it = grooves.cbegin(); it != grooves.cend(); ++it)
    {
        if (!insertGroove(it.value()))
        {
            qCritical() << insert.lastError().text();
            db.rollback();
            return false;
        }
    }

    QSqlQuery removeMap(db);

    if (!removeMap.prepare(
            "DELETE FROM GrooveCategoryMap "
            "WHERE lower(substr(GrooveName, 1, "
            "instr(GrooveName, ':') - 1)) = :library"))
    {
        qCritical() << removeMap.lastError().text();
        db.rollback();
        return false;
    }

    for (const QString &library : systemLibraries)
    {
        removeMap.bindValue(":library", library.toLower());

        if (!removeMap.exec())
        {
            qCritical() << removeMap.lastError().text();
            db.rollback();
            return false;
        }
    }

    QSqlQuery insertMap(db);

    if (!insertMap.prepare(
            "INSERT OR IGNORE INTO GrooveCategoryMap "
            "(CategoryID, GrooveName) "
            "VALUES (:categoryId, :grooveName)"))
    {
        qCritical() << insertMap.lastError().text();
        db.rollback();
        return false;
    }

    int categoryLinks = 0;

    for (auto it = genericGrooves.cbegin();
         it != genericGrooves.cend(); ++it)
    {
        const QString style = it.value();
        const QString library = style.section(':', 0, 0).toLower();
        const QString grooveName = style.section(':', 1);
        const QString searchText = grooveName.toLower();

        QStringList categories;

        if (library == "perso" || library == "personal")
            categories << "Personal";

        for (auto rule = rules.cbegin(); rule != rules.cend(); ++rule)
        {
            for (const QString &keyword : rule.value())
            {
                if (searchText.contains(keyword))
                {
                    categories << rule.key();
                    break;
                }
            }
        }

        for (const QString &category : categories)
        {
            if (!categoryIds.contains(category))
                continue;

            insertMap.bindValue(":categoryId", categoryIds[category]);
            insertMap.bindValue(":grooveName", style);

            if (!insertMap.exec())
            {
                qCritical() << insertMap.lastError().text();
                db.rollback();
                return false;
            }

            ++categoryLinks;
        }
    }

    if (!db.commit())
    {
        qCritical() << db.lastError().text();
        db.rollback();
        return false;
    }

    qInfo() << "Preserved personal/other entries:" << preserved.size();
    qInfo() << "Actual MMA definitions:" << grooves.size();
    qInfo() << "Generic selectable grooves:" << genericGrooves.size();
    qInfo() << "Category associations:" << categoryLinks;

    return true;
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const QStringList args = app.arguments();
    if (args.size() < 2 || args.size() > 3)
    {
        qCritical().noquote()
            << "Usage: BuildMMAGrooves <Chord.db> [MMA-lib-directory]";
        qCritical().noquote()
            << "Example: BuildMMAGrooves /home/user/.config/ChordV/Chord-test.db";
        return 1;
    }

    const QString databasePath = QFileInfo(args.at(1)).absoluteFilePath();
    const QString libPath = args.size() == 3
        ? QFileInfo(args.at(2)).absoluteFilePath()
        : QStringLiteral("/usr/share/mma/lib");

    if (!QFileInfo::exists(databasePath) || !QFileInfo(databasePath).isFile())
    {
        qCritical().noquote() << "Database file not found:" << databasePath;
        return 1;
    }

    if (!QFileInfo(databasePath).isWritable())
    {
        qCritical().noquote() << "Database is not writable:" << databasePath;
        return 1;
    }

    if (!QDir(libPath).exists())
    {
        qCritical().noquote() << "MMA library directory not found:" << libPath;
        return 1;
    }

    QMap<QString, GrooveInfo> grooves;
    QMap<QString, LibraryStats> stats;
    QSet<QString> libraries;

    if (!readLibrary(libPath, grooves, stats, libraries))
    {
        qCritical() << "No readable MMA files found.";
        return 1;
    }

    const LibraryStats stdlibStats = stats.value("stdlib");
    if (!libraries.contains("stdlib") || stdlibStats.files == 0
        || stdlibStats.definitions == 0 || stdlibStats.grooves == 0)
    {
        qCritical() << "stdlib was not extracted correctly. Database was not modified.";
        qCritical() << "stdlib files:" << stdlibStats.files
                    << "definitions:" << stdlibStats.definitions
                    << "grooves:" << stdlibStats.grooves;
        return 1;
    }

    if (!grooves.contains(QStringLiteral("stdlib:ballad")))
    {
        qCritical() << "stdlib:Ballad was not found. Database was not modified.";
        return 1;
    }

    qInfo() << "\nGroove extraction by library:";
    for (auto it = stats.cbegin(); it != stats.cend(); ++it)
    {
        qInfo().noquote()
            << QString("%1 files=%2 definitions=%3 grooves=%4")
                   .arg(it.key(), -12)
                   .arg(it.value().files)
                   .arg(it.value().definitions)
                   .arg(it.value().grooves);
    }

    qInfo() << "\nVerified: stdlib contains" << stdlibStats.grooves
            << "grooves; stdlib:Ballad is present.";
    qInfo().noquote() << "Database to update:" << databasePath;
    qInfo().noquote() << "MMA library:" << libPath;

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(databasePath);

    if (!db.open())
    {
        qCritical().noquote()
            << "Cannot open database:" << db.lastError().text();
        return 1;
    }

    if (!tableHasRequiredColumns(db))
        return 1;

    if (!rebuildDatabase(db, grooves, libraries))
        return 1;

    QSqlQuery verify(db);
    if (verify.exec(
            "SELECT Library, COUNT(*) FROM MMAGrooves "
            "GROUP BY Library ORDER BY Library"))
    {
        qInfo() << "\nFinal database contents:";
        while (verify.next())
            qInfo().noquote() << verify.value(0).toString()
                              << ":" << verify.value(1).toInt();
    }

    QSqlQuery ballad(db);
    ballad.prepare(
        "SELECT Name, Family, Variant, Ending FROM MMAGrooves "
        "WHERE Name = :name COLLATE NOCASE");
    ballad.bindValue(":name", "stdlib:Ballad");
    if (ballad.exec() && ballad.next())
    {
        qInfo() << "\nBallad check:";
        qInfo().noquote()
            << ballad.value(0).toString()
            << "Family=" << ballad.value(1).toString()
            << "Variant=" << ballad.value(2).toInt()
            << "Ending=" << ballad.value(3).toString();
    }

    db.close();
    qInfo() << "\nMMAGrooves rebuilt successfully.";
    return 0;
}

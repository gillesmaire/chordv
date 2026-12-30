// GPL 3.0 License
// Copyright (c)2026 Gilles Maire <gilles@gillesmaire.com>
// Project : %PROJECTNAME%
// Filename : MMAConvertion.cpp
// Creation date : 21/11/2026
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
// THIS FILE IS AUTO GENERATED DO NOT CHANGE MANUALLY.
//
// Source: %GITLOCATION%
//

#include <QString>
#include <QTimer>
#include <mainwindow.h>
#include "miditowav.h"
#include <QTemporaryFile>
#include <QSettings>
#include <QRegularExpression>
#include <QRandomGenerator>
#include <algorithm>
#include "ui_mainwindow.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTextStream>
#include <QDebug>
#include <QDirIterator>
#include <QMessageBox>
#include "dialogconfiguration.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

struct MMAConversionContext
{
    QFile file;
    QTextStream out;
    QSettings *settings = nullptr;

    QString directoryName;
    QString title;
    QString songname;
    QString time = "4/4";
    QString tempo = "120";
    QString Defaultgroove;
    QString groove;
    QString activeGroove;
    QStringList grooveVariants;

    bool clickbegin = false;
    bool GrooveMade = false;
    bool TempoMade = false;
    bool TimeMade = false;
    bool inSolo = false;
    bool inChorus = false;

    QStringList currentVerse;
    QStringList firstVersePattern;
    QStringList chorusPattern;
    QString fullSong;
    QMap<QString, int> grooveBaseVolumes;
    QMap<QString, QMap<QString, int>> grooveVolumeCache;

    int measureCounter = 1;
    int verseNumber = 0;
    bool firstSequence = true;
    QString lastChordOfSong;
};

namespace
{
struct GrooveFileLess
{
    QString libPath;

    bool operator()(const QString &a, const QString &b) const
    {
        const QString ra = QDir(libPath).relativeFilePath(a);
        const QString rb = QDir(libPath).relativeFilePath(b);
        const bool aStdlib = ra.startsWith("stdlib/");
        const bool bStdlib = rb.startsWith("stdlib/");

        if (aStdlib != bStdlib)
            return aStdlib;

        return ra < rb;
    }
};

QStringList findGrooveVariants(const QString &grooveName)
{
    QString name = grooveName.trimmed();

    if (name.endsWith(".mma", Qt::CaseInsensitive))
        name.chop(4);

    if (!name.contains(':'))
        return {};

    const QString library = name.section(':', 0, 0);

    QSqlDatabase database = QSqlDatabase::database();

    if (!database.isValid() || !database.isOpen())
    {
        qWarning() << "Database not available";
        return {};
    }

    QSqlQuery query(database);

    if (!query.prepare(
        "SELECT Name "
        "FROM MMAGrooves "
        "WHERE Library = :library COLLATE NOCASE "
        "AND Family = ("
        "    SELECT Family "
        "    FROM MMAGrooves "
        "    WHERE Name = :name COLLATE NOCASE "
        "    AND Library = :library COLLATE NOCASE "
        "    LIMIT 1"
        ") "
        "ORDER BY Variant, Name"
    ))
    {
        qWarning() << "Cannot prepare groove variants query:"
                   << query.lastError().text();
        return {};
    }

    query.bindValue(":name", name);
    query.bindValue(":library", library);

    if (!query.exec())
    {
        qWarning() << "Cannot retrieve groove variants:"
                   << query.lastError().text();
        return {};
    }

    QStringList variants;

    while (query.next())
        variants << query.value(0).toString();

    return variants;
}


QString chooseNextGroove(MMAConversionContext &ctx)
{
    if (ctx.grooveVariants.size() <= 1)
        return ctx.activeGroove;

    QStringList choices;

    for (const QString &groove : ctx.grooveVariants)
    {
        if (groove.compare(ctx.activeGroove,
                           Qt::CaseInsensitive) != 0)
        {
            choices << groove;
        }
    }

    if (choices.isEmpty())
        return ctx.activeGroove;

    const int index =
        QRandomGenerator::global()->bounded(
            static_cast<int>(choices.size()));

    ctx.activeGroove = choices.at(index);

    return ctx.activeGroove;
}
// QString chooseNextGroove(MMAConversionContext &ctx)
// {
//     if (ctx.grooveVariants.size() <= 1)
//         return ctx.activeGroove;

//     QStringList choices = ctx.grooveVariants;
//     choices.removeAll(ctx.activeGroove);

//     if (choices.isEmpty())
//         return ctx.activeGroove;

//     const int index =
//         QRandomGenerator::global()->bounded(static_cast<int>(choices.size()));

//     ctx.activeGroove = choices.at(index);
//     return ctx.activeGroove;
// }
}

QString MainWindow::makeSongFileName(const QString &title)
{
    QString name = title;
    name.remove(' ');
    name.remove('\'');
    return name;
}


QMap<QString, QStringList> MainWindow::getMmaMixLevels(const QString &groove)
{
    QMap<QString, QStringList> result;

    const QString libPath = "/usr/share/mma/lib";

    QString name = groove.trimmed();

    if (name.endsWith(".mma", Qt::CaseInsensitive))
        name.chop(4);

    QString groovePath;

    const int colon = name.indexOf(':');

    if (colon >= 0)
    {
        const QString library = name.left(colon);
        const QString grooveFile = name.mid(colon + 1);

        QDir dir(QDir(libPath).filePath(library));

        const QStringList files =
            dir.entryList(QStringList() << "*.mma", QDir::Files);

        for (const QString &file : files)
        {
            if (QFileInfo(file).completeBaseName().compare(
                    grooveFile, Qt::CaseInsensitive) == 0)
            {
                groovePath = dir.filePath(file);
                break;
            }
        }
    }
    else
    {
        QDirIterator it(libPath,
                        QStringList() << "*.mma",
                        QDir::Files,
                        QDirIterator::Subdirectories);

        while (it.hasNext())
        {
            const QString path = it.next();

            if (QFileInfo(path).completeBaseName().compare(
                    name, Qt::CaseInsensitive) == 0)
            {
                groovePath = path;
                break;
            }
        }
    }

    if (groovePath.isEmpty())
    {
        qWarning() << "Groove file not found:" << groove;
        return result;
    }

    QFile grooveFile(groovePath);

    if (!grooveFile.open(QIODevice::ReadOnly | QIODevice::Text))
        return result;

    QTextStream in(&grooveFile);

    QString currentTrack;
    QStringList tracks;

    static const QRegularExpression beginRx(
        R"(^\s*Begin\s+(\S+))",
        QRegularExpression::CaseInsensitiveOption);

    static const QRegularExpression voiceRx(
        R"(^\s*Voice\s+)",
        QRegularExpression::CaseInsensitiveOption);

    static const QRegularExpression toneRx(
        R"(^\s*Tone\s+)",
        QRegularExpression::CaseInsensitiveOption);

    static const QRegularExpression endRx(
        R"(^\s*End\s*$)",
        QRegularExpression::CaseInsensitiveOption);

    while (!in.atEnd())
    {
        const QString line = in.readLine().trimmed();

        const auto beginMatch = beginRx.match(line);

        if (beginMatch.hasMatch())
        {
            currentTrack = beginMatch.captured(1);
            continue;
        }

        if (endRx.match(line).hasMatch())
        {
            currentTrack.clear();
            continue;
        }

        if (currentTrack.isEmpty())
            continue;

        if (voiceRx.match(line).hasMatch()
            || toneRx.match(line).hasMatch())
        {
            const QString track = currentTrack.toUpper();

            if (!tracks.contains(track))
                tracks << track;
        }
    }

    if (tracks.isEmpty())
        return result;

    QTemporaryFile volumeFile;

    if (!volumeFile.open())
        return result;

    QTextStream out(&volumeFile);

    out << "Time 4/4\n";
    out << "Groove " << groove << "\n";

    for (const QString &track : tracks)
    {
        out << "Print VOLUME:" << track
            << " : $_" << track << "_Volume\n";
    }

    out.flush();
    volumeFile.flush();

    QProcess process;

    process.start("mma", QStringList() << volumeFile.fileName());

    if (!process.waitForFinished(5000))
    {
        process.kill();
        return result;
    }

    const QString output =
        QString::fromLocal8Bit(process.readAllStandardOutput());

    for (const QString &line : output.split('\n'))
    {
        if (!line.startsWith("VOLUME:"))
            continue;

        const int separator = line.indexOf(" :");

        if (separator < 0)
            continue;

        const QString track = line.mid(
            QString("VOLUME:").length(),
            separator - QString("VOLUME:").length()).trimmed();

        const QString values =
            line.mid(separator + 2).trimmed();

        if (!track.isEmpty() && !values.isEmpty())
        {
            result.insert(
                track,
                values.split(' ', Qt::SkipEmptyParts));
        }
    }

    qDebug() << "MMA MIX LEVELS:" << result;

    return result;
}

// QMap<QString, QStringList> MainWindow::getMmaMixLevels(const QString &groove)
// {
//     QMap<QString, QStringList> result;

//     QTemporaryFile trackFile;

//     if (!trackFile.open())
//         return result;

//     QTextStream out(&trackFile);

//     out << "Time 4/4\n";
//     out << "Groove " << groove << "\n";
//     out << "Print PISTES : $_Tracklist\n";

//     out.flush();
//     trackFile.flush();

//     QProcess process;
//     process.start("mma", QStringList() << trackFile.fileName());

//     if (!process.waitForFinished(5000))
//     {
//         process.kill();
//         return result;
//     }

//     QString output =
//         QString::fromLocal8Bit(process.readAllStandardOutput());

//     QStringList tracks;

//     for (const QString &line : output.split('\n'))
//     {
//         if (line.startsWith("PISTES :"))
//         {
//             tracks = line.mid(8).trimmed()
//                          .split(' ', Qt::SkipEmptyParts);
//             break;
//         }
//     }

//     if (tracks.isEmpty())
//         return result;

//     QTemporaryFile volumeFile;

//     if (!volumeFile.open())
//         return result;

//     QTextStream volumeOut(&volumeFile);

//     volumeOut << "Time 4/4\n";
//     volumeOut << "Groove " << groove << "\n";

//     for (const QString &track : tracks)
//     {
//         volumeOut << "Print VOLUME:" << track
//                   << " : $_" << track << "_Volume\n";
//     }

//     volumeFile.flush();
//     volumeOut.flush();
    
//     process.start("mma", QStringList() << volumeFile.fileName());

//     if (!process.waitForFinished(5000))
//     {
//         process.kill();
//         return result;
//     }

//     output =
//         QString::fromLocal8Bit(process.readAllStandardOutput());

//     for (const QString &line : output.split('\n'))
//     {
//         if (!line.startsWith("VOLUME:"))
//             continue;

//         int separator = line.indexOf(" :");

//         if (separator < 0)
//             continue;

//         QString track = line.mid(
//             QString("VOLUME:").length(),
//             separator - QString("VOLUME:").length()).trimmed();

//         QString values =
//             line.mid(separator + 2).trimmed();

//         if (!track.isEmpty() && !values.isEmpty())
//         {
//             result.insert(
//                 track,
//                 values.split(' ', Qt::SkipEmptyParts));
//         }
//     }

//     return result;
// }



// void MainWindow::writeVerseMix(MMAConversionContext &ctx, int verse)
// {
//     const QString grooveName = ctx.activeGroove.isEmpty()
//                              ? ctx.groove
//                              : ctx.activeGroove;

//     if (!ctx.grooveVolumeCache.contains(grooveName))
//     {
//         QMap<QString, QStringList> levels =
//             getMmaMixLevels(grooveName);

//         QMap<QString, int> baseVolumes;

//         for (auto it = levels.cbegin(); it != levels.cend(); ++it)
//         {
//             if (it.value().isEmpty())
//                 continue;

//             bool ok = false;
//             const int volume = it.value().first().toInt(&ok);

//             if (ok)
//                 baseVolumes.insert(it.key(), volume);
//         }

//         ctx.grooveVolumeCache.insert(grooveName, baseVolumes);
//     }

//     const QMap<QString, int> baseVolumes =
//         ctx.grooveVolumeCache.value(grooveName);

//     static const int chordLevels[] = {80, 100, 90};
//     static const int drumLevels[]  = {70, 100, 85};
//     static const int tambourineLevels[] = {0, 0, 70};
//     static const int cabasaLevels[] = {0, 60, 100};
//     static const int congaLevels[] = {0, 50, 100};

//     const int index = (verse - 1) % 3;

//     for (auto it = baseVolumes.cbegin(); it != baseVolumes.cend(); ++it)
//     {
//         const QString track = it.key().toUpper();
//         int factor = 100;

//         if (track.startsWith("CHORD"))
//             factor = chordLevels[index];
//         else if (track.contains("TAMBOURINE"))
//             factor = tambourineLevels[index];
//         else if (track.contains("CABASA"))
//             factor = cabasaLevels[index];
//         else if (track.contains("CONGA"))
//             factor = congaLevels[index];
//         else if (track.startsWith("DRUM"))
//             factor = drumLevels[index];

//         const int volume = it.value() * factor / 100;

//         ctx.fullSong += it.key()
//                      + " Volume "
//                      + QString::number(volume)
//                      + "\n";
//     }

//     ctx.fullSong += "\n";
// }

void MainWindow::writeVerseMix(MMAConversionContext &ctx, int verse)
{
    const QString grooveName = ctx.activeGroove.isEmpty()
                             ? ctx.groove
                             : ctx.activeGroove;

    if (!ctx.grooveVolumeCache.contains(grooveName))
    {
        QMap<QString, QStringList> levels =
            getMmaMixLevels(grooveName);

        QMap<QString, int> baseVolumes;

        for (auto it = levels.cbegin(); it != levels.cend(); ++it)
        {
            if (it.value().isEmpty())
                continue;

            bool ok = false;
            const int volume = it.value().first().toInt(&ok);

            if (ok)
                baseVolumes.insert(it.key(), volume);
        }

        ctx.grooveVolumeCache.insert(grooveName, baseVolumes);
    }

    const QMap<QString, int> baseVolumes =
        ctx.grooveVolumeCache.value(grooveName);

    // Trois ambiances alternées.
    static const int bassLevels[]   = {100, 35, 65};
    static const int chordLevels[]  = {35, 100, 45};
    static const int drumLevels[]   = {100, 40, 80};
    static const int percLevels[]   = {10, 65, 100};
    static const int otherLevels[]  = {100, 25, 60};

    const int index = (verse - 1) % 3;

    // Volumes initiaux.
    ctx.fullSong += "// Original groove volumes\n";

    for (auto it = baseVolumes.cbegin(); it != baseVolumes.cend(); ++it)
    {
        ctx.fullSong += "// "
                     + it.key()
                     + " Volume "
                     + QString::number(it.value())
                     + "\n";
    }

    ctx.fullSong += "\n// Automatic volumes - verse "
                 + QString::number(verse)
                 + "\n";

    for (auto it = baseVolumes.cbegin(); it != baseVolumes.cend(); ++it)
    {
        const QString track = it.key().toUpper();

        int factor = otherLevels[index];

        if (track.startsWith("BASS"))
            factor = bassLevels[index];
        else if (track.startsWith("CHORD")
                 || track.startsWith("ARPEGGIO"))
            factor = chordLevels[index];
        else if (track.contains("TAMBOURINE")
                 || track.contains("CABASA")
                 || track.contains("CONGA"))
            factor = percLevels[index];
        else if (track.startsWith("DRUM"))
            factor = drumLevels[index];

        const int volume = it.value() * factor / 100;

        ctx.fullSong += it.key()
                     + " Volume "
                     + QString::number(volume)
                     + "\n";
    }

    ctx.fullSong += "\n";
}


QString MainWindow::normalizeChord(QString chord)
{
            chord.remove(QRegularExpression("\\(.*?\\)"));

            chord.replace("Rém", "Dm");
            chord.replace("Ré", "D");
            chord.replace("Mim", "Em");
            chord.replace("Mi", "E");
            chord.replace("Lam", "Am");
            chord.replace("Sim", "Bm");

            chord.replace("Do", "C");
            chord.replace("Fa", "F");
            chord.replace("Sol", "G");
            chord.replace("La", "A");
            chord.replace("Si", "B");

            chord.replace("Sib", "Bb");
            chord.replace("Lab", "Ab");
            chord.replace("Réb", "Db");
            chord.replace("Mib", "Eb");
            chord.replace("Solb", "Gb");

            return chord.trimmed();
}


QString MainWindow::convertVerseToMMA(
    MMAConversionContext &ctx,
    const QStringList &verse)
{
    QString result;

    QRegularExpression re("\\[(.*?)\\]");

    for (const QString &line : verse)
    {
        QRegularExpressionMatchIterator it = re.globalMatch(line);

        while (it.hasNext())
        {
            auto match = it.next();
            QString token = match.captured(1);

            token.remove(QRegularExpression("\\(.*?\\)"));

            // Accord, durée éventuelle (:2) et répétition éventuelle (x2, x3...)
            QRegularExpression tokenRe(
                "^(.*?)(?::(\\d+))?(?:x(\\d+))?$");

            auto m = tokenRe.match(token);

            if (!m.hasMatch())
                continue;

            QString chord = normalizeChord(m.captured(1));

            int duration = 4;
            if (!m.captured(2).isEmpty())
                duration = m.captured(2).toInt();

            int repeat = 1;
            if (!m.captured(3).isEmpty())
                repeat = m.captured(3).toInt();

            if (duration == 2 && it.hasNext())
            {
                // Accord suivant : deuxième moitié de la mesure
                auto nextMatch = it.next();
                QString nextToken = nextMatch.captured(1);

                nextToken.remove(QRegularExpression("\\(.*?\\)"));

                auto nextParsed = tokenRe.match(nextToken);

                if (nextParsed.hasMatch())
                {
                    QString nextChord =
                        normalizeChord(nextParsed.captured(1));

                    result += QString("%1 %2 %3\n")
                                  .arg(ctx.measureCounter)
                                  .arg(chord)
                                  .arg(nextChord);

                    ctx.lastChordOfSong = nextChord;
                    ctx.measureCounter++;
                }
                else
                {
                    result += QString("%1 %2\n")
                                  .arg(ctx.measureCounter)
                                  .arg(chord);

                    ctx.lastChordOfSong = chord;
                    ctx.measureCounter++;
                }
            }
            else
            {
                for (int i = 0; i < repeat; ++i)
                {
                    result += QString("%1 %2\n")
                                  .arg(ctx.measureCounter)
                                  .arg(chord);

                    ctx.lastChordOfSong = chord;
                    ctx.measureCounter++;
                }
            }
        }
    }

    return result;
}


// void MainWindow::writeGrooveVoices(MMAConversionContext &ctx, const QString &grooveName)
// {
//     QString name = grooveName.trimmed();

//     if (name.endsWith(".mma", Qt::CaseInsensitive))
//         name.chop(4);

//     const QString libPath = "/usr/share/mma/lib";
//     QString groovePath;

//     // Respecte explicitement le sous-répertoire MMA :
//     // stdlib:swing -> /usr/share/mma/lib/stdlib/swing.mma
//     const int colon = name.indexOf(':');

//     if (colon >= 0) {
//         const QString library = name.left(colon);
//         const QString groove = name.mid(colon + 1);

//         groovePath = QDir(libPath).filePath(
//             library + "/" + groove + ".mma");
//     }
//     else {
//         QDirIterator it(libPath,
//                         QStringList() << "*.mma",
//                         QDir::Files,
//                         QDirIterator::Subdirectories);

//         while (it.hasNext()) {
//             const QString path = it.next();

//             if (QFileInfo(path).completeBaseName().compare(
//                     name, Qt::CaseInsensitive) == 0) {
//                 groovePath = path;
//                 break;
//             }
//         }
//     }

//     if (groovePath.isEmpty() || !QFile::exists(groovePath)) {
//         qWarning() << "Groove not found:" << grooveName
//                    << groovePath;
//         return;
//     }

//     QFile grooveFile(groovePath);

//     if (!grooveFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
//         qWarning() << "Cannot open groove:" << groovePath;
//         return;
//     }

//     QTextStream in(&grooveFile);

//     QString currentTrack;
//     QList<QPair<QString, QString>> voices;
//     QMap<QString, QString> instruments;

//     static const QRegularExpression beginRx(
//         R"(^\s*Begin\s+(\S+)\s*$)",
//         QRegularExpression::CaseInsensitiveOption);

//     static const QRegularExpression voiceRx(
//         R"(^\s*Voice\s+(\S+))",
//         QRegularExpression::CaseInsensitiveOption);

//     static const QRegularExpression endRx(
//         R"(^\s*End\s*$)",
//         QRegularExpression::CaseInsensitiveOption);

//     while (!in.atEnd()) {
//         const QString line = in.readLine().trimmed();

//         const auto beginMatch = beginRx.match(line);

//         if (beginMatch.hasMatch()) {
//             currentTrack = beginMatch.captured(1);
//             continue;
//         }

//         if (endRx.match(line).hasMatch()) {
//             currentTrack.clear();
//             continue;
//         }

//         const auto voiceMatch = voiceRx.match(line);

//         if (voiceMatch.hasMatch() && !currentTrack.isEmpty())
//             voices.append(qMakePair(currentTrack, voiceMatch.captured(1)));
//     }

//     if (voices.isEmpty()) {
//         qWarning() << "No Voice found in:" << groovePath;
//         return;
//     }

//     QSettings s;
//     QString defaultBass = s.value("DefaultBass").toString().trimmed();
//     QString defaultChord = s.value("DefaultChord").toString().trimmed();
//     ctx.out << tr("// If you change this groove, the following lines will be recalculated.\n");
//     ctx.out << tr("// Feel free to change the instrument names here without changing ");
//     ctx.out << grooveName << ".\n\n";

//     ctx.out << "Begin AllGrooves\n";

//     bool bassReplaced = false;
//     bool chordReplaced = false;

//     for (const auto &item : voices)
//     {
//         QString track = item.first;
//         QString voice = item.second;

//         if (track.startsWith("Bass", Qt::CaseInsensitive)
//             && !bassReplaced)
//         {
//             voice = defaultBass;
//             bassReplaced = true;
//         }
//         else if (track.startsWith("Chord", Qt::CaseInsensitive)
//                  && !chordReplaced)
//         {
//             voice = defaultChord;
//             chordReplaced = true;
//         }

// qDebug() << "GROOVE VOICE:"
//          << "track =" << track
//          << "voice =" << voice;


//         ctx.out << "    " << track
//                 << " Voice " << voice << "\n";
//     }

//     // Récupération des volumes définis dans le groove
//     QMap<QString, QStringList> levels =
//         getMmaMixLevels(grooveName);

//     ctx.grooveBaseVolumes.clear();
//     QMap<QString, int> baseVolumes;

//     for (auto it = levels.cbegin(); it != levels.cend(); ++it)
//     {
//         if (it.value().isEmpty())
//             continue;

//         bool ok = false;
//         int volume = it.value().first().toInt(&ok);

//         if (ok)
//         {
//             ctx.grooveBaseVolumes.insert(it.key(), volume);
//             baseVolumes.insert(it.key(), volume);
//         }
//     }

//     ctx.grooveVolumeCache.insert(grooveName, baseVolumes);

//     // Écriture des volumes dans AllGrooves
//     for (auto it = levels.cbegin(); it != levels.cend(); ++it)
//     {
//         if (it.value().isEmpty())
//             continue;

//         ctx.out << "    " << it.key()
//                 << " Volume " << it.value().first() << "\n";
//     }

//     ctx.out << "End\n\n";
// }
void MainWindow::writeGrooveVoices(MMAConversionContext &ctx,
                                   const QString &grooveName)
{
    QString name = grooveName.trimmed();

    if (name.endsWith(".mma", Qt::CaseInsensitive))
        name.chop(4);

    const QString libPath = "/usr/share/mma/lib";
    QString groovePath;

    const int colon = name.indexOf(':');

    if (colon >= 0)
    {
        const QString library = name.left(colon);
        const QString groove = name.mid(colon + 1);

        const QString libraryPath =
            QDir(libPath).filePath(library);

        // Recherche insensible à la casse.
        QDir dir(libraryPath);

        const QStringList files =
            dir.entryList(QStringList() << "*.mma", QDir::Files);

        for (const QString &file : files)
        {
            if (QFileInfo(file).completeBaseName().compare(
                    groove, Qt::CaseInsensitive) == 0)
            {
                groovePath = dir.filePath(file);
                break;
            }
        }
    }
    else
    {
        QDirIterator it(libPath,
                        QStringList() << "*.mma",
                        QDir::Files,
                        QDirIterator::Subdirectories);

        while (it.hasNext())
        {
            const QString path = it.next();

            if (QFileInfo(path).completeBaseName().compare(
                    name, Qt::CaseInsensitive) == 0)
            {
                groovePath = path;
                break;
            }
        }
    }

    if (groovePath.isEmpty())
    {
        qWarning() << "Groove not found:" << grooveName;
        return;
    }

    QFile grooveFile(groovePath);

    if (!grooveFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qWarning() << "Cannot open groove:" << groovePath;
        return;
    }

    QTextStream in(&grooveFile);

    QString currentTrack;
    QStringList instruments;

    static const QRegularExpression beginRx(
        R"(^\s*Begin\s+(\S+)\s*$)",
        QRegularExpression::CaseInsensitiveOption);

    static const QRegularExpression voiceRx(
        R"(^\s*Voice\s+(\S+))",
        QRegularExpression::CaseInsensitiveOption);

    static const QRegularExpression toneRx(
        R"(^\s*Tone\s+(\S+))",
        QRegularExpression::CaseInsensitiveOption);

    static const QRegularExpression endRx(
        R"(^\s*End\s*$)",
        QRegularExpression::CaseInsensitiveOption);

    while (!in.atEnd())
    {
        const QString line = in.readLine().trimmed();

        const auto beginMatch = beginRx.match(line);

        if (beginMatch.hasMatch())
        {
            currentTrack = beginMatch.captured(1);
            continue;
        }

        if (endRx.match(line).hasMatch())
        {
            currentTrack.clear();
            continue;
        }

        if (currentTrack.isEmpty())
            continue;

        auto match = voiceRx.match(line);

        if (match.hasMatch())
        {
            instruments << currentTrack
                         + " Voice "
                         + match.captured(1);
            continue;
        }

        match = toneRx.match(line);

        if (match.hasMatch())
        {
            instruments << currentTrack
                         + " Tone "
                         + match.captured(1);
        }
    }

    if (instruments.isEmpty())
    {
        qWarning() << "No instruments found in:" << groovePath;
        return;
    }

    QSettings s;

    const QString defaultBass =
        s.value("DefaultBass").toString().trimmed();

    const QString defaultChord =
        s.value("DefaultChord").toString().trimmed();

    ctx.out << tr("// Instruments can be modified below.\n\n");
    ctx.out << "Begin AllGrooves\n";

    bool bassReplaced = false;
    bool chordReplaced = false;

    for (QString instrument : instruments)
    {
        const int voicePos = instrument.indexOf(" Voice ");

        if (voicePos >= 0)
        {
            const QString track = instrument.left(voicePos);

            if (track.startsWith("Bass", Qt::CaseInsensitive)
                && !bassReplaced
                && !defaultBass.isEmpty())
            {
                instrument = track + " Voice " + defaultBass;
                bassReplaced = true;
            }
            else if (track.startsWith("Chord", Qt::CaseInsensitive)
                     && !chordReplaced
                     && !defaultChord.isEmpty())
            {
                instrument = track + " Voice " + defaultChord;
                chordReplaced = true;
            }
        }

        ctx.out << "    " << instrument << "\n";
    }

    QMap<QString, QStringList> levels =
        getMmaMixLevels(grooveName);

    ctx.grooveBaseVolumes.clear();

    QMap<QString, int> baseVolumes;

    for (auto it = levels.cbegin(); it != levels.cend(); ++it)
    {
        if (it.value().isEmpty())
            continue;

        bool ok = false;
        const int volume = it.value().first().toInt(&ok);

        if (ok)
        {
            ctx.grooveBaseVolumes.insert(it.key(), volume);
            baseVolumes.insert(it.key(), volume);
        }
    }

    ctx.grooveVolumeCache.insert(grooveName, baseVolumes);

    for (auto it = levels.cbegin(); it != levels.cend(); ++it)
    {
        if (it.value().isEmpty())
            continue;

        ctx.out << "    " << it.key()
                << " Volume " << it.value().first() << "\n";
    }

    ctx.out << "End\n\n";
}

void MainWindow::flushCurrentVerse(MMAConversionContext &ctx)
{
    qDebug() << "FLUSH:"
             << "verse =" << ctx.verseNumber
             << "solo =" << ctx.inSolo
             << "chorus =" << ctx.inChorus
             << "lines =" << ctx.currentVerse.size();

    if (ctx.currentVerse.isEmpty())
        return;

    if (ctx.inSolo || ctx.inChorus)
    {
        QString verseText =
            convertVerseToMMA(ctx, ctx.currentVerse);

        if (ctx.inChorus)
        {
            ctx.fullSong += "// CHORUS\n";
            ctx.fullSong += verseText + "\n";

            const QStringList measures =
                verseText.split('\n', Qt::SkipEmptyParts);

            for (const QString &line : measures)
            {
                const int separator = line.indexOf(' ');

                if (separator >= 0)
                    ctx.chorusPattern
                        << line.mid(separator + 1).trimmed();
            }
        }
        else
        {
            ctx.fullSong += "// SOLO\n";
            ctx.fullSong += verseText + "\n";
        }
    }
    else
    {
        // Incrémente le numéro du couplet.
        ++ctx.verseNumber;

        if (ctx.firstSequence)
        {
            QString verseText =
                convertVerseToMMA(ctx, ctx.currentVerse);

            const QStringList measures =
                verseText.split('\n', Qt::SkipEmptyParts);

            // Ignore les blocs sans accords.
            if (measures.isEmpty())
            {
                --ctx.verseNumber;
                ctx.currentVerse.clear();
                return;
            }

            const int separator = measures.first().indexOf(' ');

            if (separator >= 0)
            {
                const QString firstChord =
                    measures.first().mid(separator + 1)
                        .section(' ', 0, 0);

                QStringList shiftedMeasures;

                for (const QString &line : measures)
                {
                    const int pos = line.indexOf(' ');

                    if (pos >= 0)
                    {
                        const int number = line.left(pos).toInt();

                        shiftedMeasures
                            << QString("%1%2")
                                   .arg(number + 2)
                                   .arg(line.mid(pos));
                    }
                }

                ctx.fullSong += "MidiMark INTRO\n";
                ctx.fullSong += "// INTRO\n";
                ctx.fullSong += QString("1 %1\n").arg(firstChord);
                ctx.fullSong += QString("2 %1\n\n").arg(firstChord);

                ctx.fullSong += "MidiMark VERSE_1\n";
                ctx.fullSong += "// VERSE 1\n";

                writeVerseMix(ctx, ctx.verseNumber);

                ctx.fullSong += shiftedMeasures.join('\n') + "\n";

                ctx.measureCounter += 2;
            }

            // Mémorise la grille du premier couplet.
            for (const QString &line : measures)
            {
                const int separator = line.indexOf(' ');

                if (separator >= 0)
                    ctx.firstVersePattern
                        << line.mid(separator + 1).trimmed();
            }

            ctx.firstSequence = false;
        }
        else
        {
            if (ctx.grooveVariants.size() > 1)
            {
                const QString nextGroove = chooseNextGroove(ctx);

                if (!nextGroove.isEmpty())
                    ctx.fullSong += "Groove " + nextGroove + "\n\n";
            }

            ctx.fullSong +=
                QString("MidiMark VERSE_%1\n").arg(ctx.verseNumber);

            ctx.fullSong +=
                QString("// VERSE %1\n").arg(ctx.verseNumber);

            writeVerseMix(ctx, ctx.verseNumber);

            // Reprend la grille du premier couplet.
            for (const QString &chords : ctx.firstVersePattern)
            {
                ctx.fullSong += QString("%1 %2\n")
                                    .arg(ctx.measureCounter++)
                                    .arg(chords);

                ctx.lastChordOfSong = chords.section(' ', -1);
            }

            ctx.fullSong += "\n";

            // Réinjecte le refrain après chaque couplet.
            if (!ctx.chorusPattern.isEmpty())
            {
                ctx.fullSong += "// CHORUS\n";

                for (const QString &chords : ctx.chorusPattern)
                {
                    ctx.fullSong += QString("%1 %2\n")
                                        .arg(ctx.measureCounter++)
                                        .arg(chords);

                    ctx.lastChordOfSong = chords.section(' ', -1);
                }

                ctx.fullSong += "\n";
            }
        }
    }

    ctx.currentVerse.clear();
}


void MainWindow::flushSong(MMAConversionContext &ctx)
{
    const QString grov = ctx.groove.trimmed();

    flushCurrentVerse(ctx);

    if (ctx.fullSong.isEmpty())
        return;

    // Introduction au métronome uniquement si un groove est défini.
    if (!grov.isEmpty()
        && ctx.clickbegin
        && ctx.settings->value("ClickAtBegin").toBool())
    {
        ctx.out << "Tempo " << ctx.tempo << "\n";
        ctx.out << "Time " << ctx.time << "\n\n";

        ctx.out << "Groove Metronome2-4\n";
        ctx.out << "1 z\n";
        ctx.out << "2 z\n\n";

        ctx.clickbegin = false;
    }

    // Groove principal.
    if (!grov.isEmpty())
    {
        ctx.out << "Groove " << grov << "\n\n";

        // Définition des voix et des volumes.
        writeGrooveVoices(ctx, grov);

        ctx.GrooveMade = true;
    }

    ctx.out << "Tempo " << ctx.tempo << "\n";
    ctx.out << "Time " << ctx.time << "\n";
    ctx.out << ctx.fullSong;
    ctx.out << "\n";

    // Groove de fin.
    if (!grov.isEmpty() && !ctx.lastChordOfSong.isEmpty())
    {
        QString endGrooveKey = ctx.activeGroove.isEmpty()
                             ? grov
                             : ctx.activeGroove;

        endGrooveKey.replace(':', '/');

        QString endGroove =
            ctx.settings->value("MMA/" + endGrooveKey).toString();

        if (!endGroove.isEmpty())
        {
            ctx.out << "Groove " << endGroove << "\n";
            ctx.out << "1 " << ctx.lastChordOfSong << "\n\n";

            ctx.out.flush();
            ctx.file.flush();
        }
    }

    ctx.fullSong.clear();
    ctx.measureCounter = 1;
    ctx.verseNumber = 0;
    ctx.firstSequence = true;
    ctx.firstVersePattern.clear();
}


// void MainWindow::flushSong(MMAConversionContext &ctx)
// {
//     QString grov = ctx.groove.isEmpty()
//                  ? ctx.Defaultgroove
//                  : ctx.groove;

//     flushCurrentVerse(ctx);

//     if (ctx.fullSong.isEmpty())
//         return;

//     // Introduction au métronome.
//     if (ctx.clickbegin &&
//         ctx.settings->value("ClickAtBegin").toBool())
//     {
//         ctx.out << "Tempo " << ctx.tempo << "\n";
//         ctx.out << "Time " << ctx.time << "\n\n";

//         ctx.out << "Groove Metronome2-4\n";
//         ctx.out << "1 z\n";
//         ctx.out << "2 z\n\n";

//         ctx.clickbegin = false;
//     }

//     // Sélection du groove principal.
//     ctx.out << "Groove " << grov << "\n\n";

//     // Définition des voix et des volumes.
//     writeGrooveVoices(ctx, grov);

//     ctx.GrooveMade = true;

//     ctx.out << "Tempo " << ctx.tempo << "\n";
//     ctx.out << "Time " << ctx.time << "\n";
//     ctx.out << ctx.fullSong;
//     ctx.out << "\n";

//     // Recherche du groove de fin dans SQLite.
//     if (!ctx.lastChordOfSong.isEmpty())
//     {
//         QString grooveName = ctx.activeGroove.isEmpty()
//                            ? grov
//                            : ctx.activeGroove;

//         grooveName.replace('/', ':');

//         QString endGroove;

//         QSqlQuery query;

//         if (!query.prepare(
//                 "SELECT Ending FROM MMAGrooves "
//                 "WHERE Name = :name LIMIT 1"))
//         {
//             qWarning() << "Cannot prepare ending query:"
//                        << query.lastError().text();
//         }
//         else
//         {
//             query.bindValue(":name", grooveName);

//             if (query.exec())
//             {
//                 if (query.next())
//                     endGroove = query.value(0).toString();
//             }
//             else
//             {
//                 qWarning() << "Cannot retrieve ending:"
//                            << query.lastError().text();
//             }
//         }

//         if (!endGroove.isEmpty())
//         {
//             ctx.out << "Groove " << endGroove << "\n";
//             ctx.out << "1 " << ctx.lastChordOfSong << "\n\n";

//             ctx.out.flush();
//             ctx.file.flush();
//         }
//     }

//     ctx.fullSong.clear();
//     ctx.measureCounter = 1;
//     ctx.verseNumber = 0;
//     ctx.firstSequence = true;
//     ctx.firstVersePattern.clear();
// }

QStringList MainWindow::ExtractSongLines(const QStringList &allLines,
                                         const QString &songTitle)
{
    QStringList songLines;

    QString wantedTitle = QFileInfo(songTitle).completeBaseName();

    static const QRegularExpression titleRx(
        R"(^\s*\{\s*title\s*:\s*([^}]*)\}\s*$)",
        QRegularExpression::CaseInsensitiveOption);

    bool found = false;

    for (const QString &line : allLines)
    {
        const QString trimmed = line.trimmed();

        if (trimmed.compare("{new_song}", Qt::CaseInsensitive) == 0)
        {
            if (found)
                break;

            continue;
        }

        const auto match = titleRx.match(trimmed);

        if (match.hasMatch())
        {
            QString title = match.captured(1).trimmed();
            title.remove(QRegularExpression("^['\"]|['\"]$"));

            if (found)
                break;

//            if (title.compare(wantedTitle, Qt::CaseInsensitive) != 0)
            if (makeSongFileName(title).compare(
        wantedTitle, Qt::CaseInsensitive) != 0)
                continue;

            found = true;
        }

        if (found)
            songLines.append(line);
    }

    return songLines;
}

void MainWindow::ConvertMMASongToWav(QString filename)
{
    QApplication::setOverrideCursor(Qt::WaitCursor);
    QApplication::processEvents();
    QFileInfo info(filename);
    QDir dir(info.absolutePath());
    QStringList oldFiles = dir.entryList(
    QStringList() << "*.wav", QDir::Files);

    for (const QString &file : oldFiles)
    dir.remove(file);
    QTimer::singleShot(100, this, [=]()
    {
    QSettings settings;
    QString error;

    QString songName = info.completeBaseName();

    MidiToWav::Convert(songName, settings, &error);
    QStringList files =dir.entryList(QStringList() << "*.wav", QDir::Files, QDir::Name);
    QApplication::restoreOverrideCursor();
    
    QMessageBox::information(this,
                             tr("MIDI to WAV convertion"),
                             tr("The files %1 have been generated\ninside the %2 directory\n in %3 Hz .").arg(files.join("\n")).arg(dir.path()).arg(QString("%1").arg(DialogConfiguration::getDefaultSampleRate())));
    });
}
void MainWindow::ConvertOneSongToMMA(QString filename)
{
    QSettings s;
    QApplication::setOverrideCursor(Qt::WaitCursor);

    const QString songname =
        QFileInfo(filename).completeBaseName();

    const QStringList allLines =
        ui->textEditCho3File->document()->toPlainText()
            .split('\n');

    const QStringList lines =
        ExtractSongLines(allLines, songname);

    if (lines.isEmpty())
    {
        qWarning() << "Song not found:" << songname;
        return;
    }

    const QString directoryName =
        s.value("DestinationDirectoryMMAFiles").toString();

    if (directoryName.isEmpty())
    {
        qWarning() << "DestinationDirectoryMMAFiles is empty";
        return;
    }

    const QString fileName =
        QDir(directoryName).filePath(
            songname + "/" + songname + ".mma");

    if (!QDir().mkpath(QFileInfo(fileName).absolutePath()))
    {
        qWarning() << "Cannot create directory:"
                   << QFileInfo(fileName).absolutePath();
        return;
    }

    if (!ConvertSongToMMA(lines, fileName, s))
        qWarning() << "Cannot convert song:" << songname;
    else
        qDebug() << "Song converted:" << fileName;
    QApplication::restoreOverrideCursor();

}


bool MainWindow::ConvertSongToMMA(const QStringList &lines,
                                  const QString &fileName,
                                  QSettings &settings)
{
    static const QRegularExpression titleRe(
        R"(^\s*\{\s*title\s*:\s*(.*?)\s*\}\s*$)",
        QRegularExpression::CaseInsensitiveOption);

    static const QRegularExpression timeRe(R"(^\{time:(.*?) *\}$)");
    static const QRegularExpression tempoRe(R"(^\{tempo:(.*?) *\}$)");
    static const QRegularExpression grooveRe(R"(^\{style:(.*?) *\}$)");

    if (lines.isEmpty())
        return false;

    QString title =
        titleRe.match(lines.first().trimmed()).captured(1).trimmed();

    title.remove(QRegularExpression("^['\"]|['\"]$"));

    if (title.isEmpty())
        return false;

    QString songname = makeSongFileName(title);

    MMAConversionContext ctx;

    ctx.settings = &settings;
    ctx.Defaultgroove =
        settings.value("DefaultGroove", "stdlib:swing").toString();
    ctx.clickbegin = true;

    ctx.file.setFileName(fileName);

    if (!ctx.file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        qWarning() << "Cannot open MMA file:" << fileName;
        return false;
    }

    ctx.out.setDevice(&ctx.file);

    ctx.out << tr("// Generated by ChordV\n");
    ctx.out << tr("// SongName ") << songname << "\n";
    ctx.out << tr("// Title ") << title << "\"\n\n";
    ctx.out << tr("// *** IMPORTANT **** ") << "\n";
    ctx.out << tr("// This file is generated automatically)") << "\n";
    ctx.out << tr("// If you want to modify this file rename it") << "\n";
    ctx.out << tr("// On the next generation all your modifications will be lost !") << "\n\n";

    // Recherche le groove défini dans le morceau.
    for (const QString &sourceLine : lines)
    {
        const auto match = grooveRe.match(sourceLine.trimmed());

        if (match.hasMatch())
        {
            ctx.groove = match.captured(1).trimmed();
            ctx.groove.replace("/", ":");
            break;
        }
    }

    // Aucun groove par défaut si aucun style n'est défini.
    ctx.activeGroove = ctx.groove;
    ctx.grooveVariants = findGrooveVariants(ctx.groove);

    qDebug() << "GROOVE:" << ctx.groove;
    qDebug() << "GROOVE VARIANTS:" << ctx.grooveVariants;

    for (int i = 1; i < lines.size(); ++i)
    {
        const QString line = lines.at(i).trimmed();

        if (line == "{start_of_solo}" || line == "{start_of_chorus}")
        {
            flushCurrentVerse(ctx);

            if (line == "{start_of_solo}")
                ctx.inSolo = true;
            else
                ctx.inChorus = true;

            continue;
        }

        if (line == "{end_of_solo}" || line == "{end_of_chorus}")
        {
            flushCurrentVerse(ctx);

            if (line == "{end_of_solo}")
                ctx.inSolo = false;
            else
                ctx.inChorus = false;

            continue;
        }

        if (line.isEmpty())
        {
            flushCurrentVerse(ctx);
            continue;
        }

        if (line.startsWith('{'))
        {
            auto match = timeRe.match(line);

            if (match.hasMatch())
            {
                ctx.time = match.captured(1).trimmed();
                ctx.TimeMade = true;
                continue;
            }

            match = tempoRe.match(line);

            if (match.hasMatch())
            {
                ctx.tempo = match.captured(1).trimmed();
                ctx.TempoMade = true;
                continue;
            }

            match = grooveRe.match(line);

            if (match.hasMatch())
                continue;
        }

        ctx.currentVerse << line;
    }

    flushSong(ctx);

    ctx.out.flush();
    ctx.file.flush();
    ctx.file.close();

    return true;
}

// bool MainWindow::ConvertSongToMMA(const QStringList &lines,
//                                   const QString &fileName,
//                                   QSettings &settings)
// {
//     static const QRegularExpression titleRe(
//     R"(^\s*\{\s*title\s*:\s*(.*?)\s*\}\s*$)",
//     QRegularExpression::CaseInsensitiveOption);
//     static const QRegularExpression timeRe(R"(^\{time:(.*?) *\}$)");
//     static const QRegularExpression tempoRe(R"(^\{tempo:(.*?) *\}$)");
//     static const QRegularExpression grooveRe(R"(^\{style:(.*?) *\}$)");

//     if (lines.isEmpty())
//         return false;

//     QString title =
//     titleRe.match(lines.first().trimmed()).captured(1).trimmed();
//     title.remove(QRegularExpression("^['\"]|['\"]$"));
//     if (title.isEmpty())
//         return false;

//     QString songname = makeSongFileName(title);

//     MMAConversionContext ctx;
//     ctx.settings = &settings;
//     ctx.Defaultgroove = settings.value("DefaultGroove", "stdlib:swing").toString();
//     ctx.clickbegin = true;

//     ctx.file.setFileName(fileName);
//     if (!ctx.file.open(QIODevice::WriteOnly | QIODevice::Text))
//     {
//         qWarning() << "Cannot open MMA file:" << fileName;
//         return false;
//     }

//     ctx.out.setDevice(&ctx.file);
//     ctx.out << tr("// Generated by ChordV\n");
//     ctx.out << tr("// SongName ") << songname << "\n";
//     ctx.out << tr("// Title ") << title << "\"\n\n";
//     ctx.out << tr("// *** IMPORTANT **** ") << "\n";
//     ctx.out << tr("// This file is generated automatically)") << "\n";
//     ctx.out << tr("// If you want to modify this file rename it") << "\n";
//     ctx.out << tr("// On the next generation all your modifications will be lost !") << "\n\n";

//     // Recherche le groove défini dans le morceau.
//     for (const QString &sourceLine : lines)
//     {
//         const auto match = grooveRe.match(sourceLine.trimmed());
//         if (match.hasMatch())
//         {
//             ctx.groove = match.captured(1).trimmed();
//             ctx.groove.replace("/", ":");
//             break;
//         }
//     }

//     if (ctx.groove.isEmpty())
//         ctx.groove = ctx.Defaultgroove;

//     ctx.activeGroove = ctx.groove;
//     ctx.grooveVariants = findGrooveVariants(ctx.groove);

//     qDebug() << "GROOVE VARIANTS:" << ctx.grooveVariants;

//     // Initialise le tempo et la signature.
//     // ctx.out << "Tempo " << ctx.tempo << "\n";
//     // ctx.out << "Time " << ctx.time << "\n\n";

//     // Clic de début.
//     // if (settings.value("ClickAtBegin", false).toBool())
//     // {
//     // ctx.out << "Groove Metronome2-4\n";
//     // ctx.out << "z * 2\n\n";
//     // }

//     // // Groove principal.
//     // ctx.out << "Groove " << ctx.groove << "\n\n";
//     // writeGrooveVoices(ctx, ctx.groove);
//     // ctx.GrooveMade = true;
        
//     for (int i = 1; i < lines.size(); ++i)
//     {
//         const QString line = lines.at(i).trimmed();

//         if (line == "{start_of_solo}" || line == "{start_of_chorus}")
//         {
//             flushCurrentVerse(ctx);
//             if (line == "{start_of_solo}")
//                 ctx.inSolo = true;
//             else
//                 ctx.inChorus = true;
//             continue;
//         }

//         if (line == "{end_of_solo}" || line == "{end_of_chorus}")
//         {
//             flushCurrentVerse(ctx);
//             if (line == "{end_of_solo}")
//                 ctx.inSolo = false;
//             else
//                 ctx.inChorus = false;
//             continue;
//         }

//         if (line.isEmpty())
//         {
//             flushCurrentVerse(ctx);
//             continue;
//         }

//         if (line.startsWith('{'))
//         {
//             auto match = timeRe.match(line);
//             if (match.hasMatch())
//             {
//                 ctx.time = match.captured(1).trimmed();
//                 ctx.TimeMade = true;
//                 continue;
//             }

//             match = tempoRe.match(line);
//             if (match.hasMatch())
//             {
//                 ctx.tempo = match.captured(1).trimmed();
//                 ctx.TempoMade = true;
//                 continue;
//             }

//             match = grooveRe.match(line);
//             if (match.hasMatch())
//                 continue;
//         }


//         ctx.currentVerse << line;
//     }

//     flushSong(ctx);
//     ctx.out.flush();
//     ctx.file.flush();
//     ctx.file.close();
//     return true;
// }



void MainWindow::PlayMmaFile(const QString &fileName, bool stop)
{
    // Si TiMidity joue déjà, on arrête la lecture.
    if (m_timidityProcess &&
        m_timidityProcess->state() != QProcess::NotRunning)
    {
        m_timidityProcess->terminate();

        if (!m_timidityProcess->waitForFinished(1000))
        {
            m_timidityProcess->kill();
            m_timidityProcess->waitForFinished();
        }

        return;
    }

    QFileInfo info(fileName);

    if (!info.exists())
    {
        qWarning() << "MMA file not found:" << fileName;
        return;
    }

    const QString directory = info.absolutePath();

    QProcess mma;
    mma.setWorkingDirectory(directory);
    mma.start("mma", QStringList() << info.fileName());

    if (!mma.waitForStarted() || !mma.waitForFinished(-1) ||
        mma.exitStatus() != QProcess::NormalExit ||
        mma.exitCode() != 0)
    {
        qWarning() << "MMA error:" << mma.readAllStandardError();
        return;
    }

    const QString midiFile =
        QDir(directory).filePath(
            info.completeBaseName() + ".mid");

    if (!QFileInfo::exists(midiFile))
    {
        qWarning() << "MIDI file not generated:" << midiFile;
        return;
    }

    if (!m_timidityProcess)
        m_timidityProcess = new QProcess(this);

    m_timidityProcess->setWorkingDirectory(directory);
    m_timidityProcess->start("timidity",
                             QStringList() << QFileInfo(midiFile).fileName());

    if (!m_timidityProcess->waitForStarted())
        qWarning() << "Cannot start TiMidity:"
                   << m_timidityProcess->errorString();
}


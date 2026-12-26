#include "miditowav.h"
#include <MidiFile.h>
#include "dialogconfiguration.h"


#include <QDir>
#include <QFileInfo>
#include <QProcess>
#include <QTemporaryDir>
#include <QRegularExpression>

#include <string>

using namespace smf;

static QString TrackName(const MidiFile &midi, int track)
{
    for (int i = 0; i < midi[track].getEventCount(); ++i)
    {
        const MidiEvent &event = midi[track][i];

        if (event.isTrackName())
            return QString::fromStdString(event.getMetaContent());
    }

    return QString("Track_%1").arg(track);
}

static QString SafeFileName(QString name)
{
    name.replace(QRegularExpression("[/\\\\:*?\"<>|]"), "_");
    return name.trimmed();
}

bool MidiToWav::Convert(const QString &songName,
                        QSettings &settings,
                        QString *error)
{
    QString root = settings.value(
                               "DestinationDirectoryMMAFiles").toString();

    if (root.isEmpty())
    {
        if (error)
            *error = "DestinationDirectoryMMAFiles n'est pas défini.";
        return false;
    }

    QString songDir = QDir(root).filePath(songName);
    QString midiPath = QDir(songDir).filePath(songName + ".mid");

    if (!QFileInfo::exists(midiPath))
    {
        if (error)
            *error = "Fichier MIDI introuvable : " + midiPath;
        return false;
    }

    QDir().mkpath(songDir);

    MidiFile input;

    if (!input.read(midiPath.toStdString()) || !input.status())
    {
        if (error)
            *error = "Impossible de lire le fichier MIDI.";
        return false;
    }

    if (input.getTrackCount() < 2)
    {
        if (error)
            *error = "Le MIDI ne contient aucune piste musicale.";
        return false;
    }

    QTemporaryDir temporaryDir(
        QDir::tempPath() + "/ChordV-XXXXXX");

    if (!temporaryDir.isValid())
    {
        if (error)
            *error = "Impossible de créer le répertoire temporaire.";
        return false;
    }

    // La piste 0 contient les métadonnées :
    // tempo, signature, titre, etc.

    for (int track = 1;
         track < input.getTrackCount();
         ++track)
    {
        QString name = SafeFileName(TrackName(input, track));

        if (name.isEmpty())
            name = QString("Track_%1").arg(track);

        QString temporaryMidi = QDir(temporaryDir.path())
                                    .filePath(name + ".mid");

        QString wavPath = QDir(songDir).filePath(name + ".wav");

        // Création d'un MIDI avec :
        // piste 0 originale + piste musicale sélectionnée.

        MidiFile output;
        // output.addTrack();

        // output.setTicksPerQuarterNote(
        //     input.getTicksPerQuarterNote());

        // for (int i = 0; i < input[0].getEventCount(); ++i)
        //     output.addEvent(input[0][i]);

        // for (int i = 0; i < input[track].getEventCount(); ++i)
        //     output.addEvent(1, input[track][i]);
        
        output.setTicksPerQuarterNote(
        input.getTicksPerQuarterNote());

        output.addTrack(2);

        for (int i = 0; i < input[0].getEventCount(); ++i)
            output.addEvent(0, input[0][i]) ;

        for (int i = 0; i < input[track].getEventCount(); ++i)  
            output.addEvent(1, input[track][i]);        

        if (!output.write(temporaryMidi.toStdString()))
        {
            if (error)
                *error = "Impossible d'écrire : " + temporaryMidi;
            return false;
        }

        // Conversion MIDI vers WAV avec TiMidity.

        QProcess process;

        process.setProgram("timidity");
        process.setArguments({
            "-OwM",
            "-o", wavPath,
            "-s",QString("%1").arg(DialogConfiguration::getDefaultSampleRate()),
            temporaryMidi
        });

output.setTicksPerQuarterNote(
    input.getTicksPerQuarterNote());

output.addTrack(2);

for (int i = 0; i < input[0].getEventCount(); ++i)
    output.addEvent(0, input[0][i]);

for (int i = 0; i < input[track].getEventCount(); ++i)
    output.addEvent(1, input[track][i]);

        process.start();

        if (!process.waitForStarted())
        {
            if (error)
                *error = "Impossible de lancer TiMidity.";
            return false;
        }

        if (!process.waitForFinished(-1))
        {
        
            process.kill(); 

            if (error)
                *error = "Erreur pendant la conversion TiMidity.";
            return false;
        }

        if (process.exitStatus() != QProcess::NormalExit ||
            process.exitCode() != 0)
        {
            if (error)
                *error = QString::fromLocal8Bit(
                    process.readAllStandardError());
            return false;
        }
        qDebug() << "TiMidity exit code :" << process.exitCode();
        qDebug() << "TiMidity stdout :" << process.readAllStandardOutput();
        qDebug() << "TiMidity stderr :" << process.readAllStandardError();
    }

    return true;
}

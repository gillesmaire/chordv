#ifndef MIDITOWAV_H
#define MIDITOWAV_H

#include <QString>
#include <QSettings>


class MidiToWav
{
public:
    MidiToWav();
    static bool Convert(const QString &songName,
                        QSettings &settings,
                        QString *error = nullptr);
};

#endif // MIDITOWAV_H

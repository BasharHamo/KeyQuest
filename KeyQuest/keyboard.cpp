#include "keyboard.h"
#include <thread>
#include <unistd.h>
#include <QCoreApplication>
#include <QtCore/QFile>
#include <QStandardPaths>


Keyboard::Keyboard() {
    settings = new_fluid_settings();
    if (!settings) {
        qDebug() << "ERROR: Failed to create FluidSynth settings!";
        return;
    }

// **Set Correct Audio Driver Based on OS**
#ifdef Q_OS_MAC
    fluid_settings_setstr(settings, "audio.driver", "coreaudio");
#elif defined(Q_OS_WIN)
    fluid_settings_setstr(settings, "audio.driver", "dsound");
#elif defined(Q_OS_LINUX)
    fluid_settings_setstr(settings, "audio.driver", "pulseaudio");
#endif

    synth = new_fluid_synth(settings);
    if (!synth) {
        qDebug() << "ERROR: Failed to create FluidSynth synthesizer!";
        return;
    }

    adriver = new_fluid_audio_driver(settings, synth);
    if (!adriver) {
        qDebug() << "ERROR: Failed to create FluidSynth audio driver!";
        return;
    }

    // Extract the SoundFont from Qt Resources
    QString tempPath = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/piano.sf2";
    QFile soundFontFile(":/sounds/piano.sf2"); // Make sure this matches your .qrc prefix!

    if (!QFile::exists(tempPath)) { // Check if file is already extracted
        if (soundFontFile.exists()) { // Check if the file exists in resources
            if (soundFontFile.open(QIODevice::ReadOnly)) {
                QFile tempFile(tempPath);
                if (tempFile.open(QIODevice::WriteOnly)) {
                    if (tempFile.write(soundFontFile.readAll()) == -1) {
                        qDebug() << "ERROR: Failed to write SoundFont to disk!";
                        return;
                    }
                    tempFile.close();

#ifdef Q_OS_WIN
                    QFile::setPermissions(tempPath, QFile::ReadUser | QFile::WriteUser);
#else
                    QFile::setPermissions(tempPath, QFile::ReadOwner | QFile::WriteOwner);
#endif
                    qDebug() << "Extracted SoundFont to:" << tempPath;
                } else {
                    qDebug() << "ERROR: Failed to create temp file!";
                    return;
                }
                soundFontFile.close();
            } else {
                qDebug() << "ERROR: Failed to open resource SoundFont file!";
                return;
            }
        } else {
            qDebug() << "ERROR: SoundFont resource not found!";
            return;
        }
    } else {
        qDebug() << "SoundFont already exists at:" << tempPath;
    }

    // **Load SoundFont in FluidSynth**
    int sf_id = fluid_synth_sfload(synth, tempPath.toUtf8().constData(), 1);
    if (sf_id == -1) {
        qDebug() << "ERROR: Failed to load SoundFont!";
    } else {
        qDebug() << "SoundFont Loaded Successfully!";
    }
}


Keyboard::~Keyboard() {
    delete_fluid_audio_driver(adriver);
    delete_fluid_synth(synth);
    delete_fluid_settings(settings);
}


void Keyboard::playNote(int note) {
    if (!synth) return;

    std::lock_guard<std::mutex> lock(mtx);
    fluid_synth_noteon(synth, 0, note, 127);

    // Play note asynchronously to prevent UI blocking
    std::thread([this, note]() {
        usleep(500 * 1000);  // Play for 500ms
        std::lock_guard<std::mutex> lock(mtx);
        fluid_synth_noteoff(synth, 0, note);
    }).detach();
}

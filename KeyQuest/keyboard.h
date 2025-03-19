#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <fluidsynth.h>
#include <mutex>

class Keyboard {
public:
    Keyboard();
    ~Keyboard();

    void playNote(int note);

private:
    fluid_settings_t* settings;
    fluid_synth_t* synth;
    fluid_audio_driver_t* adriver;
    std::mutex mtx;
};

#endif // KEYBOARD_H

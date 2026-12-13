#include <cstddef>
#include <iostream>
#include <cstring>
#include "oscillator.h"
#include "mixer.h"
#include "renderer.h"
#include "dump.h"

size_t SAMPLE_RATE = 48000;
bool dumpFile = false;

int main(int argc, char** argv) {   
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "dump") == 0) {
            dumpFile = true;
        }
    }
    Oscillator osc(432, Wave::SINE, 240);
    int duration = 5;
    Mixer m;
    Renderer r(SAMPLE_RATE);

    std::vector<std::vector<float>> voices = {tone};
    std::vector<float> mixed = m.mix(voices);
    r.initialize_pa();
    r.render_data(mixed.data(), sizeof(float)*mixed.size());
    if (dumpFile) write_wav(mixed);
}
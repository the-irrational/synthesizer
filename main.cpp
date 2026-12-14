#include <cstddef>
#include <iostream>
#include <cstring>
#include "oscillator.h"
#include "mixer.h"
#include "renderer.h"
#include "dump.h"

size_t SAMPLE_RATE = 48000;
size_t PERIOD = 5000;
bool dumpFile = false;

int main(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "dump") == 0) {
            dumpFile = true;
        }
    }
    Oscillator osc(200, Wave::SQUARE, PERIOD);
    Mixer mixer(SAMPLE_RATE, PERIOD);
    mixer.add_source(osc.get_buffer());
    Renderer renderer(SAMPLE_RATE, PERIOD, mixer.get_buffer());

    renderer.initialize_pa();

    osc.start();
    mixer.start();
    renderer.start();
    std::cin.get();
}

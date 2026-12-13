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
    Renderer renderer(SAMPLE_RATE, osc.get_buffer());

    renderer.initialize_pa();

    osc.start();
    renderer.start();
    std::cin.get();
}

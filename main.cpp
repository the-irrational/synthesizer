#include <cstddef>
#include <iostream>
#include <cstring>
#include "oscillator.cpp"
#include "mixer.cpp"
#include "renderer.cpp"
#include "dump.cpp"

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
    Oscillator osc2(300, Wave::SINE, PERIOD);
    Mixer mixer(SAMPLE_RATE, PERIOD);
    mixer.add_source(osc.get_buffer());
    mixer.add_source(osc2.get_buffer());
    Renderer renderer(SAMPLE_RATE, PERIOD, mixer.get_buffer());

    renderer.initialize_pa();

    osc.start();
    osc2.start();
    mixer.start();
    renderer.start();
    std::cin.get();
}

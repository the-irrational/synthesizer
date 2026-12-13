#include <cstddef>
#include <iostream>
#include "oscillator.h"
#include "mixer.h"
#include "renderer.h"

size_t SAMPLE_RATE = 48000;

int main() {
    Oscillator osc(432, Wave::SINE);
    int duration = 5;
    while(true) {
    auto tone = osc.fill_buffer(duration);

    std::vector<std::vector<float>> voices = {tone};
    Mixer m;
    std::vector<float> mixed = m.mix(voices);
    Renderer r(SAMPLE_RATE);
    r.initialize_pa();
    r.render_data(mixed.data(), sizeof(float)*mixed.size());
    }
}
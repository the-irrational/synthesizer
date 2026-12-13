#include <cstddef>
#include <fstream>
#include <pulse/simple.h>
#include <iostream>
#include "oscillator.h"
#include "mixer.h"


int main() {
    pa_simple *s;
    pa_sample_spec ss;

    ss.format = PA_SAMPLE_FLOAT32NE;
    ss.channels = 1;
    ss.rate = 48000;

    int error = 0;
    s = pa_simple_new(NULL,           // Use o servidor padrão.
                  "rory_osc",         // Nome do aplicativo
                  PA_STREAM_PLAYBACK,
                  NULL,               // Use o dispositivo padrão.
                  "Música",           // Descrição do stream.
                  &ss,                // Formato do sample.
                  NULL,
                  NULL,
                  &error
                  );


    if (s == NULL || error < 0) {
        std::cout << "pa_simple_server failed setup. code" << error << "\n";
        return 0;
    }
    
    Oscillator osc1(432, Wave::SINE);
    Oscillator osc2(432, Wave::SINE);
    int duration = 10;
    std::vector<float> first_buffer = osc1.fill_buffer(duration);
    std::vector<float> second_buffer = osc2.fill_buffer(duration);
    first_buffer.insert(first_buffer.end(), second_buffer.begin(), second_buffer.end());
    std::vector<std::vector<float>> voices = {
        first_buffer
    };
    Mixer m;
    float* data = m.mix(voices).data();
    std::ofstream ofs("mix.f32", std::ios_base::binary);
    if (ofs.is_open()) {
        ofs.write(reinterpret_cast<const char*>(data), sizeof(float)*first_buffer.size());
        ofs.close();
    }
    pa_simple_write(s, data, sizeof(float)*first_buffer.size(), &error);
    if (error != 0) {
        std::cout << "pa_simple_write returned " << error << "\n";
    }
    pa_simple_drain(s, &error);
    if (error != 0) {
        std::cout << "pa_simple_drain returned " << error << "\n";
    }
}



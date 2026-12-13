#include <cstddef>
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
    s = pa_simple_new(NULL,               // Use the default server.
                  "rory_osc",           // Our application's name.
                  PA_STREAM_PLAYBACK,
                  NULL,               // Use the default device.
                  "Music",            // Description of our stream.
                  &ss,                // Our sample format.
                  NULL,               // Use default channel map
                  NULL,               // Use default buffering attributes.
                  &error               // Ignore error code.
                  );


    if (s == NULL || error < 0) {
        std::cout << "pa_simple_server failed setup. code" << error << "\n";
        return 0;
    }
    
    Oscillator A4(432, Wave::SQUARE);
    Oscillator E5(647.27, Wave::SINE);
    Oscillator C6(769.74, Wave::SINE);
    int duration = 2;

    std::vector<std::vector<float>> mixes = {
        A4.fill_buffer(duration),
        E5.fill_buffer(duration),
        C6.fill_buffer(duration)
    };
    Mixer m;
    pa_simple_write(s, m.mix(mixes).data(), ss.rate*sizeof(float)*duration, &error);
    if (error != 0) {
        std::cout << "pa_simple_write returned " << error << "\n";
    }
    pa_simple_drain(s, &error);
    if (error != 0) {
        std::cout << "pa_simple_drain returned " << error << "\n";
    }
}



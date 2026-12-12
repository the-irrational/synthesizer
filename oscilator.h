#include <cmath>
#include <vector>
#include <iostream>

enum Wave {
    SINE,
    SINE_NEG,
    SQUARE,
    SQUARE_NEG,
    TRI,
    TRI_NEG,
    MAX
};

class Oscilator {
        private:
            float amplitude;
            int sample_rate;
            float angular_frequency;
            Wave wave;

            using WaveFunction = float (Oscilator::*)(float);
            WaveFunction wave_function;

            float sin_tone(float t) {
                float phase = angular_frequency * t;
                return amplitude * sin(phase);
            }

            float square_tone(float t) {
                float sample = 0.0f;
                float scale = 4.0f * amplitude / M_PI;
                float phase = angular_frequency * t;

                for (int i = 0; i < 10; i++) {
                    int harmonic = 2 * i + 1;
                    sample += sin(harmonic * phase) / harmonic;
                }
                return sample * scale;
            }

        public:
            Oscilator(float frequency, Wave wave, float amplitude = 0.10, int sample_rate = 48000) {
                this->amplitude = amplitude;
                this->sample_rate = sample_rate;
                angular_frequency = 2.0 * M_PI * frequency;
                this->wave = wave;
                switch (this->wave) {
                    case SINE:
                        wave_function = &Oscilator::sin_tone;
                        break;

                    case SQUARE:
                        wave_function = &Oscilator::square_tone;
                        break;
                }
            }


            std::vector<float> fill_buffer(int duration) {
                std::cout << "Sample rate: " << sample_rate
                          << ", duration: " << duration
                          << ", samples: " << sample_rate * duration
                          << std::endl
                          << "Generating " << angular_frequency << " rad/s"
                          << ", waveform: " << static_cast<int>(wave)
                          << ", duration: " << duration << "s\n";
                std::vector<float> buffer(sample_rate * duration);
                size_t i = 0;
                for (float& sample : buffer) {
                    float time = static_cast<float>(i++) / sample_rate;
                    sample = (this->*wave_function)(time);
                }
                return buffer;
            }
};

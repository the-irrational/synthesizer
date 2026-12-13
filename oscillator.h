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

class Oscillator {
        private:
            float amplitude_;
            int sample_rate_;
            float angular_frequency_;
            Wave wave_;

            using WaveFunction = float (Oscillator::*)(float);
            WaveFunction wave_function_;

            float sin_tone(float t) {
                float phase = angular_frequency_ * t;
                return amplitude_ * sin(phase);
            }

            float square_tone(float t) {
                float sample = 0.0f;
                float scale = 4.0f * amplitude_ / M_PI;
                float phase = angular_frequency_ * t;

                for (int i = 0; i < 10; i++) {
                    int harmonic = 2 * i + 1;
                    sample += sin(harmonic * phase) / harmonic;
                }
                return sample * scale;
            }

        public:
            Oscillator(float frequency, Wave wave, float amplitude = 0.10, int sample_rate = 48000) {
                amplitude_ = amplitude;
                sample_rate_ = sample_rate;
                angular_frequency_ = 2.0 * M_PI * frequency;
                wave_ = wave;
                switch (wave_) {
                    case SINE:
                        wave_function_ = &Oscillator::sin_tone;
                        break;

                    case SQUARE:
                        wave_function_ = &Oscillator::square_tone;
                        break;
                    default:
                        wave_function_ = &Oscillator::sin_tone;
                }
            }


            std::vector<float> fill_buffer(int duration) {
                std::vector<float> buffer(sample_rate_ * duration);
                size_t i = 0;
                float hz = 1.0f / static_cast<float>(sample_rate_);
                for (float& sample : buffer) {
                    float time = static_cast<float>(i++) * hz;
                    sample = (this->*wave_function_)(time);
                }
                return buffer;
            }
};

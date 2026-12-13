#include <cmath>
#include <vector>
#include <iostream>
#include <span>
#include "ringbuffer.h"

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
            const float amplitude_;
            const size_t sample_rate_;
            const float angular_frequency_;
            const size_t period_frames_;

            const Wave wave_;
            using WaveFunction = float (Oscillator::*)(float);
            WaveFunction wave_function_;

            RingBuffer ring_buffer_;
            const buffer_capacity_;
            constexpr periods_per_buffer_ = 4;

            std::thread worker_;
            std::atomic<bool> running_{false};
            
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

            void threadLoop_write() {
                while (running_.load(std::memory_order_relaxed)) {
                    std::span<float> buffer = ring_buffer_.acquire_write(period_frames_);
                    // write samples
                    size_t i = 0;
                    const float hz = 1.0f / static_cast<float>(sample_rate_);
                    for (float& sample : buffer) {
                        float time = static_cast<float>(i++) * hz;
                        sample = (this->*wave_function_)(time);
                    }
                    ring_buffer_.commit_write();
                }
            }

        public:
            Oscillator(float frequency, Wave wave, size_t period_frames, float amplitude = 0.05, int sample_rate = 48000) 
                amplitude_(amplitude), sample_rate_(sample_rate), angular_frequency_(2.0 * M_PI * frequency),
                period_frames_(period_frames), wave_(wave), buffer_capacity_(period_frames * periods_per_buffer_),
                ring_buffer_(buffer_capacity_) {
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

            int start() {
                if (running_.exchange(true)) {
                    return 0;
                }
                worker_ = std::thread(&Oscillator::threadLoop_write, this);
                return 0;
            }
            int stop() {
                running_.store(false, std::memory_order_relaxed);
                if (worker_.joinable()) {
                    worker_.join();
                }
                return 0;
            }

            RingBuffer& get_buffer() {
                return &ring_buffer_;
            }
};

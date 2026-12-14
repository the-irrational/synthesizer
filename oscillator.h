#include <cmath>
#include <vector>
#include <iostream>
#include <span>
#include <thread>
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
            static constexpr size_t periods_per_buffer_ = 4;

            const float amplitude_;
            const size_t sample_rate_;
            const size_t period_frames_;

            float phase_;
            const float phase_increment_;

            const Wave wave_;
            using WaveFunction = float (Oscillator::*)();
            WaveFunction wave_function_;

            const size_t buffer_capacity_;
            RingBuffer ring_buffer_;

            std::thread worker_;
            std::atomic<bool> running_{false};

            float sin_tone() {
                apply_phase_increment();
                return amplitude_ * sin(phase_);
            }

            float square_tone() {
                float sample = 0.0f;
                float scale = 4.0f * amplitude_ / M_PI;
                apply_phase_increment();
                for (int i = 0; i < 10; i++) {
                    int harmonic = 2 * i + 1;
                    sample += sin(harmonic * phase_) / harmonic;
                }
                return sample * scale;
            }

            void apply_phase_increment() {
                phase_ += phase_increment_;
                if (phase_ >= 2.0f * M_PI) {
                    phase_ -= 2.0f * M_PI;
                }
            }

            void threadLoop_write() {
                while (running_.load(std::memory_order_relaxed)) {
                    std::span<float> buffer = ring_buffer_.acquire_write(period_frames_);
                    // write samples
                    for (float& sample : buffer) {
                        sample = (this->*wave_function_)();
                    }
                    ring_buffer_.commit_write();
                }
            }

        public:
            Oscillator(float frequency, Wave wave, size_t period_frames, float amplitude = 0.05, int sample_rate = 48000):
                amplitude_(amplitude), sample_rate_(sample_rate), period_frames_(period_frames),
                phase_(0.0f), phase_increment_(2.0 * M_PI * frequency / sample_rate), wave_(wave),
                buffer_capacity_(period_frames_ * periods_per_buffer_), ring_buffer_(buffer_capacity_)  {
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
                return ring_buffer_;
            }
};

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

            float sin_tone();
            float square_tone();
            void apply_phase_increment();

            void threadLoop_write();

        public:
            Oscillator(float frequency, Wave wave, size_t period_frames, float amplitude = 0.05, int sample_rate = 48000);

            int start();
            int stop();

            RingBuffer& get_buffer() {
                return ring_buffer_;
            }
};

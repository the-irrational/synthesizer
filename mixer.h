#include <iostream>
#include <vector>
#include <algorithm>
#include "ringbuffer.h"

enum Normalization {
    None,
    PeakSafe,
    ConstantPower,
    PeakNormalized,
    Max
};

class Mixer {
    private:
        static constexpr size_t periods_per_buffer_ = 4;
        const size_t sample_rate_;
        const size_t period_frames_;

        std::vector<std::reference_wrapper<RingBuffer>> sources_;

        const size_t buffer_capacity_;
        RingBuffer ring_buffer_;

        std::thread worker_;
        std::atomic<bool> running_{false};

        void mix_internal(std::vector<float>& mixed, Normalization strategy);

        void normalize(std::vector<float>& buffer, size_t signal_count, Normalization strategy);

        void threadLoop_mix();


    public:
        Mixer(size_t sample_rate, size_t period_frames);

        int start();
        int stop();

        RingBuffer& get_buffer() {
            return ring_buffer_;
        }

        void add_source(RingBuffer& buffer) {
            sources_.emplace_back(buffer);
        }
};

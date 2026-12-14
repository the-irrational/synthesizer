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

        void mix_internal(std::vector<float>& mixed, Normalization strategy) {
            for (const auto& source : sources_) {
                std::span<const float> buffer = source.get().acquire_read(period_frames_);
                std::transform(
                    mixed.begin(), mixed.end(),
                    buffer.begin(),
                    mixed.begin(),
                    [](float x, float y) {
                        return x + y;
                    }
                );
                source.get().commit_read();
            }
            normalize(mixed, sources_.size(), strategy);
        }

        void normalize(std::vector<float>& buffer, size_t signal_count, Normalization strategy) {
            float gain = 0.0f;
            switch (strategy) {
                case PeakSafe:
                    gain = 1.0f / static_cast<float>(signal_count);
                    break;
                case ConstantPower:
                    gain = 1.0f / std::sqrt(static_cast<float>(signal_count));
                    break;
                case PeakNormalized: {
                    float peak = 0.0f;
                    for (const auto& sample : buffer) {
                        peak = std::max(peak, std::abs(sample));
                    }
                    // only apply the attenuation if the peak is above max
                    if (peak <= 1.0f) {
                        return;
                    }
                    gain = 1.0 / peak;
                    break;
                }
                default:
                    return;
            }
            for (auto& sample : buffer) {
                sample = sample * gain;
            }
        }

        void threadLoop_mix() {
            while (running_.load(std::memory_order_relaxed)) {
                // start with zeroes
                std::vector<float> mixed(period_frames_, 0.0f);
                mix_internal(mixed, PeakSafe);
                std::span<float> buffer = ring_buffer_.acquire_write(period_frames_);
                // eventually check if the sizes match kkkkk
                std::copy(mixed.begin(), mixed.end(), buffer.begin());
                ring_buffer_.commit_write();
            }
        }


    public:
        Mixer(size_t sample_rate, size_t period_frames):
            sample_rate_(sample_rate),
            period_frames_(period_frames),
            buffer_capacity_(period_frames_ * periods_per_buffer_),
            ring_buffer_(buffer_capacity_) {
                sources_ = {};
            }

        int start() {
            if (running_.exchange(true)) {
                return 0;
            }
            worker_ = std::thread(&Mixer::threadLoop_mix, this);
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

        void add_source(RingBuffer& buffer) {
            sources_.emplace_back(buffer);
        }
};

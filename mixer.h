#include <iostream>
#include <vector>
#include <algorithm>

enum Normalization {
    None,
    PeakSafe,
    ConstantPower,
    PeakNormalized,
    Max
};

class Mixer {
    private:
        void mix_internal(const std::vector<std::vector<float>> buffers, std::vector<float>& mixed, Normalization strategy) {
            for (const auto& buffer : buffers) {
                std::transform(
                    mixed.begin(), mixed.end(),
                    buffer.begin(),
                    mixed.begin(),
                    [](float x, float y) {
                        return x + y;
                    }
                );
            }
            normalize(mixed, buffers.size(), strategy);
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


    public:
        Mixer() {};
        std::vector<float> mix(const std::vector<std::vector<float>>& buffers) {
            if (buffers.empty()) {
                std::cout << "Must supply atleast one buffer\n";
                return {};
            }
            std::size_t length = buffers.front().size();
            bool same_length = std::all_of(
                buffers.begin(),
                buffers.end(),
                [length](const auto& buffer) {
                    return buffer.size() == length;
                }
            );
            if (!same_length) {
                std::cout << "Buffers must be of equal length\n";
                return {};
            }

            // start with zeroes
            std::vector<float> mixed(length, 0.0f);
            mix_internal(buffers, mixed, PeakNormalized);
            return mixed;
        }
};

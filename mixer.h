#include <iostream>
#include <vector>
#include <algorithm>

class Mixer {
    private:
        void mix_peak_safe(const std::vector<std::vector<float>> buffers, std::vector<float>& mixed) {
            float gain = 1.0f / buffers.size();
            for (const auto& buffer : buffers) {
                std::transform(
                    mixed.begin(), mixed.end(),
                    buffer.begin(),
                    mixed.begin(),
                    [gain](float x, float y) {
                        return x + y * gain;
                    }
                );
            }
        }

        void mix_constant_power(const std::vector<std::vector<float>> buffers, std::vector<float>& mixed) {
            float gain = 1.0f / std::sqrt(static_cast<float>(buffers.size()));
            for (const auto& buffer : buffers) {
                std::transform(
                    mixed.begin(), mixed.end(),
                    buffer.begin(),
                    mixed.begin(),
                    [gain](float x, float y) {
                        return x + y * gain;
                    }
                );
            }

        }

        void mix_peak_normalized(const std::vector<std::vector<float>> buffers, std::vector<float>& mixed) {
            for (const auto& buffer : buffers) {
                std::transform(
                    mixed.begin(), mixed.end(),
                    buffer.begin(),
                    mixed.begin(),
                    std::plus<float>()
                );
                float peak = 0.0f;
                for (const auto& sample : mixed) {
                    peak = std::max(peak, std::abs(sample));
                }
                // only apply the attenuation if the peak is above max
                if (peak == 1.0f) {
                    return;
                }
                float gain = 1.0 / peak;
                for (auto& sample : mixed) {
                    sample = sample * gain;
                }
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
            mix_peak_safe(buffers, mixed);
            return mixed;
        }
};

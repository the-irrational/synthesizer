#include <iostream>
#include <vector>
#include <algorithm>

class Mixer {
    private:
        void mix_average(const std::vector<std::vector<float>> buffers, std::vector<float>& mixed) {
            for (const auto& buffer : buffers) {
                int ratio = buffers.size();
                std::transform(
                    mixed.begin(), mixed.end(),
                    buffer.begin(),
                    mixed.begin(),
                    [ratio](float x, float y) {
                        return x + y/ratio;
                    }
                );
            }
        }

        std::vector<float> mix_normalized(const std::vector<std::vector<float>> buffers) {
            float peak = 0;
            return {};
        }

    public:
        Mixer() {};
        std::vector<float> mix(const std::vector<std::vector<float>>& buffers) {
            if (buffers.empty()) {
                std::cout << "Must supply atleast one buffer\n";
                return {};
            }
            int length = buffers.front().size();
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
            mix_average(buffers, mixed);
            return mixed;
        }
};

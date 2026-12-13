#include <fstream>
void write_wav(std::vector<float> mixed) {
    std::ofstream wav("mixed.wav", std::ios::binary);

    const uint32_t channel_count = 1;
    const uint32_t bits_per_sample = 16;
    const uint32_t data_size = mixed.size() * sizeof(int16_t);

    wav.write("RIFF", 4);
    uint32_t riff_size = 36 + data_size;
    wav.write(reinterpret_cast<const char*>(&riff_size), 4);
    wav.write("WAVEfmt ", 8);

    uint32_t fmt_size = 16;
    uint16_t format = 1;
    uint16_t channels = channel_count;
    uint32_t sample_rate = 48000;
    uint32_t byte_rate = sample_rate * channel_count * (bits_per_sample / 8);
    uint16_t block_align = channel_count * (bits_per_sample / 8);
    uint16_t bits = bits_per_sample;

    wav.write(reinterpret_cast<const char*>(&fmt_size), 4);
    wav.write(reinterpret_cast<const char*>(&format), 2);
    wav.write(reinterpret_cast<const char*>(&channels), 2);
    wav.write(reinterpret_cast<const char*>(&sample_rate), 4);
    wav.write(reinterpret_cast<const char*>(&byte_rate), 4);
    wav.write(reinterpret_cast<const char*>(&block_align), 2);
    wav.write(reinterpret_cast<const char*>(&bits), 2);
    wav.write("data", 4);
    wav.write(reinterpret_cast<const char*>(&data_size), 4);

    for (float sample : mixed) {
        sample = std::clamp(sample, -1.0f, 1.0f);
        int16_t pcm = static_cast<int16_t>(sample * 32767.0f);
        wav.write(reinterpret_cast<const char*>(&pcm), sizeof(pcm));
    }
}
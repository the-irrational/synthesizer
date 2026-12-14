#include "renderer.h"

Renderer::Renderer(size_t sample_rate, size_t period_size, RingBuffer& buffer):
    buffer_(buffer) {
    ss_.format = PA_SAMPLE_FLOAT32NE;
    ss_.channels = 1;
    ss_.rate = sample_rate;
    period_size_ = period_size;
}

void Renderer::threadLoop_read() {
    while (running_.load(std::memory_order_relaxed)) {
        auto samples = buffer_.acquire_read(period_size_);
        render_data(samples.data(), samples.size() * sizeof(float));
        buffer_.commit_read();
    }
}

void Renderer::initialize_pa() {
    if (s_) return;
    int* error = nullptr;
    s_ = pa_simple_new(NULL,           // Use o servidor padrão.
            "rory_osc",         // Nome do aplicativo
            PA_STREAM_PLAYBACK,
            NULL,               // Use o dispositivo padrão.
            "Música",           // Descrição do stream.
            &ss_,                // Formato do sample.
            NULL,
            NULL,
            error
            );
    if (error) {
        std::cout << "pa init error " << &error << std::endl;
    }
}

void Renderer::render_data(const float* data, size_t size) {
    int* error = nullptr;
    pa_simple_write(s_, data, size, error);
    if (error) {
        std::cout << "write error " << &error << std::endl;
    }
}

int Renderer::start() {
    if (running_.exchange(true)) {
        return 0;
    }
    worker_ = std::thread(&Renderer::threadLoop_read, this);
    return 0;
}

int Renderer::stop() {
    running_.store(false, std::memory_order_relaxed);
    if (worker_.joinable()) {
        worker_.join();
    }
    return 0;
}

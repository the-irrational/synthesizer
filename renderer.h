#include <pulse/simple.h>
#include <thread>
#include <atomic>
#include <iostream>
#include "ringbuffer.h"

class Renderer {
    private:
        pa_simple *s_ = nullptr;
        pa_sample_spec ss_;
        size_t period_size_;
        RingBuffer& buffer_;
        std::thread worker_;
        std::atomic<bool> running_{false};

        void threadLoop_read() {
            while (running_.load(std::memory_order_relaxed)) {
                auto samples = buffer_.acquire_read(period_size_);
                render_data(samples.data(), samples.size() * sizeof(float));
                buffer_.commit_read();
            }
        }

    public:
        Renderer(size_t sample_rate, size_t period_size, RingBuffer& buffer) : buffer_(buffer) {
            ss_.format = PA_SAMPLE_FLOAT32NE;
            ss_.channels = 1;
            ss_.rate = sample_rate;
            period_size_ = period_size;
        }

        void initialize_pa() {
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

        void render_data(const float* data, size_t size) {
            int* error = nullptr;
            pa_simple_write(s_, data, size, error);
            if (error) {
                std::cout << "write error " << &error << std::endl;
            }
        }

        int start() {
            if (running_.exchange(true)) {
                return 0;
            }
            worker_ = std::thread(&Renderer::threadLoop_read, this);
            return 0;
        }

        int stop() {
            running_.store(false, std::memory_order_relaxed);
            if (worker_.joinable()) {
                worker_.join();
            }
            return 0;
        }
};

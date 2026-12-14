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

        void threadLoop_read();

    public:
        Renderer(size_t sample_rate, size_t period_size, RingBuffer& buffer);

        void initialize_pa();
        void render_data(const float* data, size_t size);

        int start();
        int stop();
};

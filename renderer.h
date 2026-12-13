#include <pulse/simple.h>

class Renderer {
    private:
        pa_simple *s_ = nullptr;
        pa_sample_spec ss_;

    public: 
        Renderer(size_t sample_rate) {
            ss_.format = PA_SAMPLE_FLOAT32NE;
            ss_.channels = 1;
            ss_.rate = sample_rate;
        }

        void initialize_pa() {
            if (s_) return;
            s_ = pa_simple_new(NULL,           // Use o servidor padrão.
                  "rory_osc",         // Nome do aplicativo
                  PA_STREAM_PLAYBACK,
                  NULL,               // Use o dispositivo padrão.
                  "Música",           // Descrição do stream.
                  &ss_,                // Formato do sample.
                  NULL,
                  NULL,
                  NULL
                  );
        }

        void render_data(float* data, size_t size) {
            pa_simple_write(s_, data, size, NULL);
            pa_simple_drain(s_, NULL);
        }
};
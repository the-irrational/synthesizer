#include <vector>
#include <span>
#include <atomic>

class RingBuffer {
    private:
        std::vector<float> buffer_;
        const size_t frame_capacity_;
        std::atomic<size_t> write_index_ = 0;
        std::atomic<size_t> read_index_ = 0;
        size_t pending_write_frames_ = 0;
        size_t pending_read_frames_ = 0;

    public: 
        RingBuffer(size_t capacity) frame_capacity_(capacity) {
            buffer_(capacity);
        }
        std::span<float> acquire_write(size_t frames) {
            if (pending_write_frames_ > 0) {
                return {};
            }
            pending_write_frames_ = frames;
            size_t occupied_frames = write_index_ - read_index_;
            size_t free_frames = frame_capacity_ - occupied_frames;
            size_t old = read_index_;
            while (pending_write_frames_ > free_frames) {
                read_index_.wait(old);
                occupied_frames = write_index_ - read_index_;
                free_frames = frame_capacity_ - occupied_frames;
                old = read_index_;
            }
            return std::span<float>{buffer_}.subspan(write_index_ % frame_capacity_, frames);
        }
        std::span<const float> acquire_read(size_t frames) {
            if (pending_read_frames_ > 0) {
                return {};
            }
            pending_read_frames_ = frames;
            size_t old = write_index_;
            size_t occupied_frames = write_index_ - read_index_;
            if (pending_read_frames_ > occupied_frames) {
                write_index_.wait(old);
                occupied_frames = write_index_ - read_index_;
                old = write_index_;
            }
            return std::span<const float>{buffer_}.subspan(read_index_ % frame_capacity_, frames);
        }
        void commit_write() {
            if (pending_write_frames_ == 0) {
                return;
            }
            write_index_ = write_index_ + pending_write_frames_;
            write_index_.notify_one();
            pending_write_frames_ = 0;
        }
        void commit_read() {
            if (pending_read_frames_ == 0) {
                return;
            }
            read_index_ = read_index_ + pending_read_frames_;
            read_index_.notify_one();
            pending_read_frames_ = 0;
        }
}
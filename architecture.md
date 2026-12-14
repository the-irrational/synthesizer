Implementing this as a starting point. Many open questions



Oscillators will each have their own threadLoop, and write into a shared RingBuffer object.
```mermaid
---
title: RingBuffers Shared between Mixer and Osc
---
classDiagram
Oscillator <|-- RingBuffer
Oscillator : -RingBuffer reference
Oscillator : -size_t period_frames_
Oscillator : -thread worker_
Oscillator : -atomic<bool> running_
Oscillator : +start()
Oscillator : +stop()
Oscillator : RingBuffer get_buffer()
Oscillator : -threadLoop_write()

Renderer <|-- RingBuffer
Renderer : -pa_simple s
Renderer : -RingBuffer& buffer_
Renderer : -thread worker


RingBuffer : -vector buffer_
RingBuffer : -const size_t capacity_
RingBuffer : -atomic<size_t> write_index_
RingBuffer : -atomic<size_t> read_index_
RingBuffer : -size_t pending_write_frames_
RingBuffer : -size_t pending_read_frames_
RingBuffer : +span acquire_write(size_t frames)
RingBuffer : +span acquire_read(size_t frames)
RingBuffer : +void commit_write()
RingBuffer : +void commit_read()
```

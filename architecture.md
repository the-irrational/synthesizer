Extremely simple two thread model. Independent input thread sends note requests to the Controller carrying requested frequency and on/off status.
Controller will create Oscillators and prepare audio in batches, then send the audio down to the mixer. Mixer is on the same thread. Mixer will combine multiple oscillators and prepare the audio to send to the renderer, which will make simple_pa api calls.
```mermaid
sequenceDiagram
    Keyboard->>InputThread: KEY
    InputThread-->Controller: start/stop+frequency
    Controller->>Oscillator: create/destroy+frequency
    Oscillator->>Controller: 256 frame packets
    Controller->>Mixer: samples from oscillators
    Mixer->>Controller: mixed samples
    Controller->>Renderer: send mixed samples
    Renderer->>Simple PulseAudio: write + drain
    Simple PulseAudio->>Renderer: return value
    Renderer->>Controller: return
```

Implementing this as a starting point. Many open questions
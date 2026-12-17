#include "Audio.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

namespace {
struct Tone {
    const char* name;
    float from;
    float to;
    float duration;
    float volume;
    bool square;
};

const Tone Tones[] = {
    {"jump", 260.0f, 620.0f, 0.18f, 0.22f, true},
    {"ring", 1180.0f, 1580.0f, 0.22f, 0.28f, false},
    {"roll", 420.0f, 140.0f, 0.22f, 0.22f, true},
    {"charge", 180.0f, 760.0f, 0.2f, 0.22f, true},
    {"release", 820.0f, 180.0f, 0.3f, 0.24f, true},
    {"hit", 320.0f, 70.0f, 0.2f, 0.32f, true},
    {"hurt", 200.0f, 90.0f, 0.4f, 0.32f, true},
    {"switch", 90.0f, 60.0f, 0.08f, 0.6f, true},
    {"alarm", 1960.0f, 1960.0f, 0.09f, 0.3f, true},
    {"toast", 500.0f, 980.0f, 0.12f, 0.22f, false},
    {"spring", 220.0f, 1100.0f, 0.28f, 0.24f, true},
    {"checkpoint", 700.0f, 1400.0f, 0.3f, 0.26f, false},
    {"boom", 130.0f, 35.0f, 0.35f, 0.5f, true},
    {"enemy", 420.0f, 90.0f, 0.22f, 0.32f, true}
};

Sound synthesize(const Tone& tone) {
    constexpr int SampleRate = 44100;
    int count = static_cast<int>(tone.duration * SampleRate);
    std::vector<int16_t> samples(count);
    float phase = 0.0f;
    for (int i = 0; i < count; ++i) {
        float progress = static_cast<float>(i) / count;
        phase += (tone.from + (tone.to - tone.from) * progress) / SampleRate;
        float wave = std::sin(phase * 2.0f * PI);
        if (tone.square) {
            wave = wave >= 0.0f ? 0.6f : -0.6f;
        }
        float envelope = std::min(progress * 40.0f, 1.0f) * (1.0f - progress);
        samples[i] = static_cast<int16_t>(wave * envelope * tone.volume * 32767.0f);
    }
    Wave wave{static_cast<unsigned int>(count), SampleRate, 16, 1, samples.data()};
    return LoadSoundFromWave(wave);
}
}

void Audio::load() {
    InitAudioDevice();
    for (size_t i = 0; i < sounds.size(); ++i) {
        std::string path = std::string("sounds/") + Tones[i].name + ".wav";
        int size = 0;
        unsigned char* data = LoadFileData(path.c_str(), &size);
        if (data != nullptr && size > 0) {
            Wave wave = LoadWaveFromMemory(".wav", data, size);
            sounds[i] = LoadSoundFromWave(wave);
            UnloadWave(wave);
        }
        UnloadFileData(data);
        if (!IsSoundValid(sounds[i])) {
            sounds[i] = synthesize(Tones[i]);
        }
    }
    music = LoadMusicStream("music/bedroom.ogg");
    hasMusic = IsMusicValid(music);
    if (hasMusic) {
        PlayMusicStream(music);
    }
}

void Audio::unload() {
    for (Sound& sound : sounds) {
        UnloadSound(sound);
    }
    if (hasMusic) {
        UnloadMusicStream(music);
    }
    CloseAudioDevice();
}

void Audio::update() {
    if (hasMusic) {
        UpdateMusicStream(music);
    }
}

void Audio::play(SoundId id) const {
    PlaySound(sounds[static_cast<size_t>(id)]);
}

void Audio::setPaused(bool paused) const {
    if (!hasMusic) {
        return;
    }
    if (paused) {
        PauseMusicStream(music);
    } else {
        ResumeMusicStream(music);
    }
}

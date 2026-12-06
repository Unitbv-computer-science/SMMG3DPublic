#include "smmg/audio/Audio.h"

#include "smmg/core/Log.h"

#if SMMG_WITH_AUDIO
#include <miniaudio.h>
#endif

#include <list>

namespace smmg::audio {

#if SMMG_WITH_AUDIO

struct AudioEngine::Impl {
    ma_engine engine{};
    bool ok = false;
    std::list<ma_sound> oneShots; // efectele PlayAt, sterse dupa ce se termina

    void Collect()
    {
        for (auto it = oneShots.begin(); it != oneShots.end();) {
            if (ma_sound_at_end(&*it)) {
                ma_sound_uninit(&*it);
                it = oneShots.erase(it);
            } else {
                ++it;
            }
        }
    }
};

AudioEngine::AudioEngine() : impl(std::make_unique<Impl>())
{
    if (ma_engine_init(nullptr, &impl->engine) == MA_SUCCESS) {
        impl->ok = true;
    } else {
        log::Warn("Sunet indisponibil: nu exista un dispozitiv de iesire");
    }
}

AudioEngine::~AudioEngine()
{
    if (impl->ok) {
        for (ma_sound& s : impl->oneShots) {
            ma_sound_uninit(&s);
        }
        ma_engine_uninit(&impl->engine);
    }
}

bool AudioEngine::Available() const { return impl->ok; }

void AudioEngine::SetListener(const glm::vec3& p, const glm::vec3& f, const glm::vec3& u)
{
    if (!impl->ok) return;
    ma_engine_listener_set_position(&impl->engine, 0, p.x, p.y, p.z);
    ma_engine_listener_set_direction(&impl->engine, 0, f.x, f.y, f.z);
    ma_engine_listener_set_world_up(&impl->engine, 0, u.x, u.y, u.z);
    impl->Collect();
}

void AudioEngine::SetMasterVolume(float volume)
{
    if (impl->ok) ma_engine_set_volume(&impl->engine, volume);
}

void AudioEngine::Play(const std::string& path, float volume)
{
    if (!impl->ok) return;
    impl->Collect();
    ma_sound& s = impl->oneShots.emplace_back();
    if (ma_sound_init_from_file(&impl->engine, path.c_str(), MA_SOUND_FLAG_NO_SPATIALIZATION, nullptr, nullptr, &s) !=
        MA_SUCCESS) {
        log::Warn("Nu pot citi sunetul {}", path);
        impl->oneShots.pop_back();
        return;
    }
    ma_sound_set_volume(&s, volume);
    ma_sound_start(&s);
}

void AudioEngine::PlayAt(const std::string& path, const glm::vec3& p, float volume, float pitch)
{
    if (!impl->ok) return;
    impl->Collect();
    ma_sound& s = impl->oneShots.emplace_back();
    if (ma_sound_init_from_file(&impl->engine, path.c_str(), 0, nullptr, nullptr, &s) != MA_SUCCESS) {
        log::Warn("Nu pot citi sunetul {}", path);
        impl->oneShots.pop_back();
        return;
    }
    ma_sound_set_position(&s, p.x, p.y, p.z);
    ma_sound_set_min_distance(&s, 5.0f);
    ma_sound_set_max_distance(&s, 1000.0f);
    ma_sound_set_volume(&s, volume);
    ma_sound_set_pitch(&s, pitch);
    ma_sound_start(&s);
}

struct Sound::Impl {
    ma_sound sound{};
    bool ok = false;
    ~Impl()
    {
        if (ok) ma_sound_uninit(&sound);
    }
};

Sound::Sound(AudioEngine& engine, const std::string& path, const SoundOptions& o) : impl(std::make_unique<Impl>())
{
    if (!engine.Available()) return;
    ma_uint32 flags = 0;
    if (!o.spatial) flags |= MA_SOUND_FLAG_NO_SPATIALIZATION;
    if (o.stream) flags |= MA_SOUND_FLAG_STREAM;
    if (ma_sound_init_from_file(&engine.Native()->engine, path.c_str(), flags, nullptr, nullptr, &impl->sound) !=
        MA_SUCCESS) {
        log::Warn("Nu pot citi sunetul {}", path);
        return;
    }
    impl->ok = true;
    ma_sound_set_looping(&impl->sound, o.loop ? MA_TRUE : MA_FALSE);
    ma_sound_set_volume(&impl->sound, o.volume);
    ma_sound_set_min_distance(&impl->sound, o.minDistance);
    ma_sound_set_max_distance(&impl->sound, o.maxDistance);
}

Sound::~Sound() = default;
Sound::Sound(Sound&&) noexcept = default;
Sound& Sound::operator=(Sound&&) noexcept = default;

void Sound::Play()
{
    if (impl && impl->ok && !ma_sound_is_playing(&impl->sound)) {
        if (ma_sound_at_end(&impl->sound)) ma_sound_seek_to_pcm_frame(&impl->sound, 0);
        ma_sound_start(&impl->sound);
    }
}
void Sound::Stop()
{
    if (impl && impl->ok) ma_sound_stop(&impl->sound);
}
bool Sound::IsPlaying() const { return impl && impl->ok && ma_sound_is_playing(&impl->sound); }
void Sound::SetVolume(float v)
{
    if (impl && impl->ok) ma_sound_set_volume(&impl->sound, v);
}
void Sound::SetPitch(float p)
{
    if (impl && impl->ok) ma_sound_set_pitch(&impl->sound, p);
}
void Sound::SetPosition(const glm::vec3& p)
{
    if (impl && impl->ok) ma_sound_set_position(&impl->sound, p.x, p.y, p.z);
}
void Sound::SetVelocity(const glm::vec3& v)
{
    if (impl && impl->ok) ma_sound_set_velocity(&impl->sound, v.x, v.y, v.z);
}

#else // fara sunet: toate functiile nu fac nimic

struct AudioEngine::Impl {};
AudioEngine::AudioEngine() : impl(std::make_unique<Impl>()) {}
AudioEngine::~AudioEngine() = default;
bool AudioEngine::Available() const { return false; }
void AudioEngine::SetListener(const glm::vec3&, const glm::vec3&, const glm::vec3&) {}
void AudioEngine::SetMasterVolume(float) {}
void AudioEngine::Play(const std::string&, float) {}
void AudioEngine::PlayAt(const std::string&, const glm::vec3&, float, float) {}
struct Sound::Impl {};
Sound::Sound(AudioEngine&, const std::string&, const SoundOptions&) {}
Sound::~Sound() = default;
Sound::Sound(Sound&&) noexcept = default;
Sound& Sound::operator=(Sound&&) noexcept = default;
void Sound::Play() {}
void Sound::Stop() {}
bool Sound::IsPlaying() const { return false; }
void Sound::SetVolume(float) {}
void Sound::SetPitch(float) {}
void Sound::SetPosition(const glm::vec3&) {}
void Sound::SetVelocity(const glm::vec3&) {}

#endif

} // namespace smmg::audio

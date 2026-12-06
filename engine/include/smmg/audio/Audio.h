#pragma once

// Sunet cu miniaudio: efecte scurte, sunete in bucla si sunete 3D (volumul scade cu distanta, stanga-dreapta
// dupa directia camerei). Fisiere WAV, MP3, FLAC sau OGG; sunetele comune sunt in resources/sounds.
//
//   smmg::audio::AudioEngine audio;                         // un singur obiect in aplicatie
//   audio.Play(Resource("sounds/impact.ogg"));              // efect scurt, fara pozitie
//   smmg::audio::Sound engine(audio, Resource("sounds/motor.ogg"), {.loop = true, .spatial = true});
//   engine.Play();
//   // la fiecare cadru:
//   audio.SetListener(camera.Position(), camera.Front());
//   engine.SetPosition(carPosition);
//   engine.SetPitch(0.8f + speed / 40.0f);                  // turatia motorului
//
// Daca sistemul nu are placa de sunet (de exemplu pe un server), totul merge mai departe fara sunet.

#include <glm/glm.hpp>

#include <memory>
#include <string>

namespace smmg::audio {

class AudioEngine {
public:
    AudioEngine();
    ~AudioEngine();
    AudioEngine(const AudioEngine&) = delete;
    AudioEngine& operator=(const AudioEngine&) = delete;

    // true daca exista un dispozitiv de iesire.
    bool Available() const;

    // Pozitia si orientarea ascultatorului (de obicei camera), pentru sunetele 3D.
    void SetListener(const glm::vec3& position, const glm::vec3& forward, const glm::vec3& up = {0.0f, 1.0f, 0.0f});
    void SetMasterVolume(float volume);

    // Efect scurt, redat o data (clic, impact, pas). Fisierul se citeste la fiecare apel.
    void Play(const std::string& path, float volume = 1.0f);
    // Efect scurt redat intr-un punct din lume (explozie, claxon, tunet departe).
    void PlayAt(const std::string& path, const glm::vec3& position, float volume = 1.0f, float pitch = 1.0f);

    struct Impl;
    Impl* Native() const { return impl.get(); }

private:
    std::unique_ptr<Impl> impl;
};

struct SoundOptions {
    bool loop = false;
    bool spatial = false;    // true: sunet 3D, cu pozitie (SetPosition)
    bool stream = false;     // true pentru fisiere lungi (muzica, ambianta): se citesc pe bucati
    float volume = 1.0f;
    float minDistance = 5.0f;   // pana la aceasta distanta volumul e maxim
    float maxDistance = 500.0f; // de aici volumul nu mai scade
};

// Un sunet controlat de program: motor, vant, ploaie, muzica de fundal.
class Sound {
public:
    Sound(AudioEngine& engine, const std::string& path, const SoundOptions& options = {});
    ~Sound();
    Sound(Sound&&) noexcept;
    Sound& operator=(Sound&&) noexcept;
    Sound(const Sound&) = delete;
    Sound& operator=(const Sound&) = delete;

    void Play();          // de la inceput, daca nu ruleaza deja
    void Stop();
    bool IsPlaying() const;

    void SetVolume(float volume);  // 0..1 (si peste 1 pentru amplificare)
    void SetPitch(float pitch);    // 1 = normal, 2 = o octava mai sus si de doua ori mai repede
    void SetPosition(const glm::vec3& position);
    void SetVelocity(const glm::vec3& velocity); // pentru efectul Doppler

private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};

} // namespace smmg::audio

#include "sound.h"
#include <SDL2/SDL.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define AUDIO_FREQ 44100

static SDL_AudioDeviceID audio_device = 0;

int audio_init(void) {
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
        return -1;
    }

    SDL_AudioSpec want;
    SDL_zero(want);
    want.freq = AUDIO_FREQ;
    want.format = AUDIO_S16SYS;
    want.channels = 1;
    want.samples = 1024;

    audio_device = SDL_OpenAudioDevice(NULL, 0, &want, NULL, 0);
    if (audio_device == 0) {
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        return -1;
    }

    SDL_PauseAudioDevice(audio_device, 0);
    return 0;
}

static void queue_tone(double frequency, int duration_ms, double volume) {
    int samples = (AUDIO_FREQ * duration_ms) / 1000;
    Sint16 *buffer = malloc((size_t)samples * sizeof(Sint16));
    if (buffer == NULL) {
        return;
    }

    for (int i = 0; i < samples; i++) {
        double envelope = 1.0;
        int fade = AUDIO_FREQ / 100;
        if (i < fade) {
            envelope = (double)i / fade;
        } else if (i > samples - fade) {
            envelope = (double)(samples - i) / fade;
        }
        double sample = sin(2.0 * M_PI * frequency * i / AUDIO_FREQ);
        buffer[i] = (Sint16)(sample * envelope * volume * 32767.0);
    }

    SDL_QueueAudio(audio_device, buffer, (Uint32)((size_t)samples * sizeof(Sint16)));
    free(buffer);
}

void audio_play(sound_id_t id) {
    if (audio_device == 0) {
        return;
    }

    SDL_ClearQueuedAudio(audio_device);
    switch (id) {
        case SOUND_START:
            queue_tone(440.0, 90, 0.12);
            queue_tone(660.0, 120, 0.12);
            break;
        case SOUND_PAUSE:
            queue_tone(330.0, 70, 0.10);
            break;
        case SOUND_WIN:
            queue_tone(523.25, 100, 0.13);
            queue_tone(659.25, 100, 0.13);
            queue_tone(783.99, 180, 0.13);
            break;
        case SOUND_LOSE:
            queue_tone(330.0, 150, 0.13);
            queue_tone(220.0, 260, 0.13);
            break;
    }
}

void audio_clean(void) {
    if (audio_device != 0) {
        SDL_CloseAudioDevice(audio_device);
        audio_device = 0;
    }
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
}

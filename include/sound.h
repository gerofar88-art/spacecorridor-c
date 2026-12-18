#ifndef SOUND_H
#define SOUND_H

typedef enum {
    SOUND_START = 0,
    SOUND_PAUSE,
    SOUND_WIN,
    SOUND_LOSE
} sound_id_t;

int audio_init(void);
void audio_play(sound_id_t id);
void audio_clean(void);

#endif

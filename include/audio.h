#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>

#include "raylib.h"
#include "game_state.h"

#define AUDIO_SFX_POLYPHONY 4

typedef struct SoundPool
{
    Sound slots[AUDIO_SFX_POLYPHONY];
    int next_slot;
    bool loaded;
} SoundPool;

typedef struct AudioSystem
{
    bool initialized;
    Music music_menu;
    Music music_stage;
    bool music_menu_loaded;
    bool music_stage_loaded;
    bool stage_paused;
    SoundPool sfx_shoot;
    SoundPool sfx_explosion;
    SoundPool sfx_player_hurt;
    SoundPool sfx_ui_select;
    SoundPool sfx_ui_confirm;
} AudioSystem;

void audio_init(AudioSystem *audio);
void audio_update(AudioSystem *audio, const GameState *state);
void audio_destroy(AudioSystem *audio);

#endif // AUDIO_H

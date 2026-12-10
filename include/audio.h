#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>

#include "raylib.h"
#include "game_state.h"

#define AUDIO_SFX_POLYPHONY 4 // Numero massimo di riproduzioni sovrapposte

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

/// @brief Inizializza il dispositivo audio e carica gli asset
/// @param audio Puntatore al sistema audio
void audio_init(AudioSystem *audio);

/// @brief Aggiorna gli stream musicali e riproduce gli eventi FX
/// @param audio Puntatore al sistema audio
/// @param state Stato corrente del gioco
void audio_update(AudioSystem *audio, const GameState *state);

/// @brief Scarica tutti gli asset audio e chiude il dispositivo
/// @param audio Puntatore al sistema audio
void audio_destroy(AudioSystem *audio);

#endif // AUDIO_H

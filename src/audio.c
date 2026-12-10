#include "audio.h"

#include <string.h>

#define AUDIO_MUSIC_MENU_PATH   "assets/audio/Strikers 1945 II (OST Arcade) - In the Name of Strikers (Main Title) [NwvvvveLdeg].mp3"
#define AUDIO_MUSIC_STAGE_PATH  "assets/audio/Strikers 1945 II (OST Arcade) - Devil's Tower (Town Stage) [z_P79mub7gk].mp3"
#define AUDIO_SFX_SHOOT_PATH    "assets/audio/player_shoot.ogg"
#define AUDIO_SFX_EXPLOSION_PATH "assets/audio/explosion.ogg"
#define AUDIO_SFX_HURT_PATH     "assets/audio/player_hurt.ogg"
#define AUDIO_SFX_UI_SELECT_PATH "assets/audio/UI_Select.wav"
#define AUDIO_SFX_UI_CONFIRM_PATH "assets/audio/UI_Confirm.wav"

static void sound_pool_load(SoundPool *pool, const char *path, float volume)
{
    memset(pool, 0, sizeof(*pool));

    Sound base = LoadSound(path);
    if (!IsSoundValid(base))
    {
        return;
    }

    SetSoundVolume(base, volume);
    pool->slots[0] = base;
    for (int i = 1; i < AUDIO_SFX_POLYPHONY; ++i)
    {
        pool->slots[i] = LoadSoundAlias(base);
        SetSoundVolume(pool->slots[i], volume);
    }

    pool->next_slot = 0;
    pool->loaded = true;
}

static void sound_pool_play(SoundPool *pool)
{
    if (!pool || !pool->loaded)
    {
        return;
    }

    Sound s = pool->slots[pool->next_slot];
    if (IsSoundValid(s))
    {
        PlaySound(s);
    }
    pool->next_slot = (pool->next_slot + 1) % AUDIO_SFX_POLYPHONY;
}

static void sound_pool_unload(SoundPool *pool)
{
    if (!pool || !pool->loaded)
    {
        return;
    }

    for (int i = 1; i < AUDIO_SFX_POLYPHONY; ++i)
    {
        if (IsSoundValid(pool->slots[i]))
        {
            UnloadSoundAlias(pool->slots[i]);
        }
    }
    if (IsSoundValid(pool->slots[0]))
    {
        UnloadSound(pool->slots[0]);
    }
    memset(pool, 0, sizeof(*pool));
}

void audio_init(AudioSystem *audio)
{
    if (!audio)
    {
        return;
    }

    memset(audio, 0, sizeof(*audio));

    InitAudioDevice();
    if (!IsAudioDeviceReady())
    {
        return;
    }

    audio->initialized = true;

    audio->music_menu = LoadMusicStream(AUDIO_MUSIC_MENU_PATH);
    if (IsMusicValid(audio->music_menu))
    {
        audio->music_menu.looping = true;
        SetMusicVolume(audio->music_menu, 0.45f);
        audio->music_menu_loaded = true;
    }

    audio->music_stage = LoadMusicStream(AUDIO_MUSIC_STAGE_PATH);
    if (IsMusicValid(audio->music_stage))
    {
        audio->music_stage.looping = true;
        SetMusicVolume(audio->music_stage, 0.45f);
        audio->music_stage_loaded = true;
    }

    sound_pool_load(&audio->sfx_shoot, AUDIO_SFX_SHOOT_PATH, 0.55f);
    sound_pool_load(&audio->sfx_explosion, AUDIO_SFX_EXPLOSION_PATH, 0.70f);
    sound_pool_load(&audio->sfx_player_hurt, AUDIO_SFX_HURT_PATH, 0.75f);
    sound_pool_load(&audio->sfx_ui_select, AUDIO_SFX_UI_SELECT_PATH, 0.65f);
    sound_pool_load(&audio->sfx_ui_confirm, AUDIO_SFX_UI_CONFIRM_PATH, 0.65f);
}

static void audio_update_music(AudioSystem *audio, const GameState *state)
{
    switch (state->screen)
    {
    case SCREEN_MENU:
        if (audio->music_stage_loaded && IsMusicStreamPlaying(audio->music_stage))
        {
            StopMusicStream(audio->music_stage);
        }
        audio->stage_paused = false;

        if (audio->music_menu_loaded)
        {
            if (!IsMusicStreamPlaying(audio->music_menu))
            {
                PlayMusicStream(audio->music_menu);
            }
            UpdateMusicStream(audio->music_menu);
        }
        break;

    case SCREEN_PLAYING:
        if (audio->music_menu_loaded && IsMusicStreamPlaying(audio->music_menu))
        {
            StopMusicStream(audio->music_menu);
        }

        if (audio->music_stage_loaded)
        {
            if (state->paused)
            {
                if (!audio->stage_paused && IsMusicStreamPlaying(audio->music_stage))
                {
                    PauseMusicStream(audio->music_stage);
                    audio->stage_paused = true;
                }
            }
            else
            {
                if (audio->stage_paused)
                {
                    ResumeMusicStream(audio->music_stage);
                    audio->stage_paused = false;
                }
                else if (!IsMusicStreamPlaying(audio->music_stage))
                {
                    PlayMusicStream(audio->music_stage);
                }
                UpdateMusicStream(audio->music_stage);
            }
        }
        break;

    case SCREEN_GAME_OVER:
        if (audio->music_menu_loaded && IsMusicStreamPlaying(audio->music_menu))
        {
            StopMusicStream(audio->music_menu);
        }
        if (audio->music_stage_loaded && IsMusicStreamPlaying(audio->music_stage))
        {
            StopMusicStream(audio->music_stage);
        }
        audio->stage_paused = false;
        break;
    }
}

void audio_update(AudioSystem *audio, const GameState *state)
{
    if (!audio || !audio->initialized || !state)
    {
        return;
    }

    audio_update_music(audio, state);

    unsigned int events = state->audio_events;
    if (events & AUDIO_EVENT_PLAYER_SHOOT)
    {
        sound_pool_play(&audio->sfx_shoot);
    }
    if (events & AUDIO_EVENT_EXPLOSION)
    {
        sound_pool_play(&audio->sfx_explosion);
    }
    if (events & AUDIO_EVENT_PLAYER_HURT)
    {
        sound_pool_play(&audio->sfx_player_hurt);
    }
    if (events & AUDIO_EVENT_UI_SELECT)
    {
        sound_pool_play(&audio->sfx_ui_select);
    }
    if (events & AUDIO_EVENT_UI_CONFIRM)
    {
        sound_pool_play(&audio->sfx_ui_confirm);
    }
}

void audio_destroy(AudioSystem *audio)
{
    if (!audio || !audio->initialized)
    {
        return;
    }

    if (audio->music_menu_loaded)
    {
        StopMusicStream(audio->music_menu);
        UnloadMusicStream(audio->music_menu);
    }

    if (audio->music_stage_loaded)
    {
        StopMusicStream(audio->music_stage);
        UnloadMusicStream(audio->music_stage);
    }

    sound_pool_unload(&audio->sfx_shoot);
    sound_pool_unload(&audio->sfx_explosion);
    sound_pool_unload(&audio->sfx_player_hurt);
    sound_pool_unload(&audio->sfx_ui_select);
    sound_pool_unload(&audio->sfx_ui_confirm);

    CloseAudioDevice();
    memset(audio, 0, sizeof(*audio));
}

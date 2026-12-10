#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include <stdbool.h>

#include "raylib.h"

typedef struct Rect
{
    float x; // Coordinata X dell'angolo superiore sinistro
    float y; // Coordinata Y dell'angolo superiore sinistro
    float w; // Larghezza del rettangolo
    float h; // Altezza del rettangolo
} Rect;

typedef enum GameScreen
{
    SCREEN_MENU = 0,
    SCREEN_PLAYING,
    SCREEN_GAME_OVER,
    SCREEN_WIP,
} GameScreen;

typedef struct PlayerInput
{
    float move_x;
    float move_y;
    bool shoot;
    bool confirm;
    bool pause;
} PlayerInput;

typedef struct Player
{
    Vector2 pos;
    float w; // Larghezza hitbox e sprite
    float h; // Altezza hitbox e sprite
    float speed;
    int hp;
    int max_hp;
    int lives;
    float fire_cooldown;
    float invuln_timer;
    float control_lock_timer; // Tempo residuo di blocco comandi dopo morte
    int anim_frame;
    float anim_timer;
    bool active;
} Player;

typedef enum BulletOwner
{
    BULLET_PLAYER = 0,
    BULLET_ENEMY
} BulletOwner;

typedef struct Bullet
{
    Vector2 pos;
    Vector2 vel;
    float w; // Larghezza hitbox
    float h; // Altezza hitbox
    int damage;
    BulletOwner owner;
    bool active;
} Bullet;

typedef enum EnemyType
{
    ENEMY_FIGHTER = 0,
    ENEMY_ZIGZAG,
    ENEMY_BOMBER
} EnemyType;

typedef struct Enemy
{
    Vector2 pos;
    Vector2 vel;
    float w; // Larghezza hitbox e sprite
    float h; // Altezza hitbox e sprite
    int hp;
    int score_value; // Punti assegnati alla distruzione
    float timer;
    float fire_cooldown;
    EnemyType type;
    bool active;
} Enemy;

typedef struct Explosion
{
    Vector2 pos;
    float timer;
    float duration;
    int frame;
    int max_frames;
    bool active;
} Explosion;

typedef struct Island
{
    Vector2 pos;
    float w; // Larghezza sprite isola
    float h; // Altezza sprite isola
    int variant;
    bool active;
} Island;

typedef enum AudioEventFlags
{
    AUDIO_EVENT_NONE = 0,
    AUDIO_EVENT_PLAYER_SHOOT = 1 << 0,
    AUDIO_EVENT_EXPLOSION = 1 << 1,
    AUDIO_EVENT_PLAYER_HURT = 1 << 2,
    AUDIO_EVENT_UI_SELECT = 1 << 3,
    AUDIO_EVENT_UI_CONFIRM = 1 << 4
} AudioEventFlags;

typedef enum
{
    MENU_PLAY,
    MENU_OPTIONS,
    MENU_CREDITS,
    MENU_SCORING,
    MENU_QUIT,
    MAIN_MENU_COUNT
} MainMenuOption;

#endif // GAME_TYPES_H

#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include <stdbool.h>

#include "raylib.h"

typedef struct Rect
{
    float x;
    float y;
    float w;
    float h;
} Rect;

typedef enum GameScreen
{
    SCREEN_MENU = 0,
    SCREEN_PLAYING,
    SCREEN_GAME_OVER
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
    float w;
    float h;
    float speed;
    int hp;
    int max_hp;
    int lives;
    float fire_cooldown;
    float invuln_timer;
    float control_lock_timer;
    int weapon_level;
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
    float w;
    float h;
    int damage;
    BulletOwner owner;
    bool active;
} Bullet;

typedef enum EnemyType
{
    ENEMY_FIGHTER = 0,
    ENEMY_ZIGZAG,
    ENEMY_BOMBER,
    ENEMY_BOSS
} EnemyType;

typedef struct Enemy
{
    Vector2 pos;
    Vector2 vel;
    float w;
    float h;
    int hp;
    int score_value;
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

typedef enum PowerUpType
{
    POWERUP_WEAPON = 0,
    POWERUP_HEAL
} PowerUpType;

typedef struct PowerUp
{
    Vector2 pos;
    Vector2 vel;
    float w;
    float h;
    PowerUpType type;
    bool active;
} PowerUp;

typedef struct Island
{
    Vector2 pos;
    float w;
    float h;
    int variant;
    bool active;
} Island;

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

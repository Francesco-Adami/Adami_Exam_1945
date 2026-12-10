#ifndef GAME_CONFIG_H
#define GAME_CONFIG_H

// Impostazioni finestra e loop
#define SCREEN_WIDTH       640
#define SCREEN_HEIGHT      480
#define TARGET_FPS         60
#define GAME_TITLE         "1945"

// Parametri player
#define PLAYER_WIDTH                64.0f
#define PLAYER_HEIGHT               64.0f
#define PLAYER_SPEED                240.0f
#define PLAYER_MAX_HP               18
#define PLAYER_START_LIVES          3
#define PLAYER_ANIM_FRAME_COUNT     3
#define PLAYER_ANIM_FRAME_DURATION  0.08f
#define PLAYER_FIRE_COOLDOWN        0.18f
#define PLAYER_RESPAWN_DURATION     3.0f
#define PLAYER_BLINK_INTERVAL       0.12f
#define ENEMY_COLLISION_DAMAGE      6

// Parametri proiettili player
#define PLAYER_BULLET_WIDTH         11.0f
#define PLAYER_BULLET_HEIGHT        21.0f
#define PLAYER_BULLET_SPEED         520.0f
#define PLAYER_BULLET_DAMAGE        1

// Parametri proiettili nemici
#define ENEMY_BULLET_WIDTH          10.0f
#define ENEMY_BULLET_HEIGHT         11.0f
#define ENEMY_BULLET_SPEED          220.0f
#define ENEMY_BULLET_DAMAGE         1

// Scorrimento livello e HUD
#define SCROLL_SPEED                60.0f
#define HUD_HEIGHT                  64.0f

// Capacità pre-allocate dei pool
#define BULLET_POOL_CAPACITY        128
#define ENEMY_POOL_CAPACITY         32
#define EXPLOSION_POOL_CAPACITY     32
#define ISLAND_POOL_CAPACITY        6

// Parametri isole di sfondo
#define ISLAND_WIDTH                64.0f
#define ISLAND_HEIGHT               64.0f
#define ISLAND_VARIANT_COUNT        3
#define ISLAND_SPAWN_MIN_INTERVAL   2.5f
#define ISLAND_SPAWN_MAX_INTERVAL   5.5f
#define ISLAND_MIN_PADDING          24.0f

// Parametri nemico fighter
#define ENEMY_FIGHTER_WIDTH         32.0f
#define ENEMY_FIGHTER_HEIGHT        32.0f
#define ENEMY_FIGHTER_SPEED         120.0f
#define ENEMY_FIGHTER_HP            2
#define ENEMY_FIGHTER_SCORE         100
#define ENEMY_FIGHTER_FIRE_COOLDOWN 1.6f

// Parametri nemico zigzag
#define ENEMY_ZIGZAG_WIDTH          32.0f
#define ENEMY_ZIGZAG_HEIGHT         32.0f
#define ENEMY_ZIGZAG_SPEED_Y        95.0f
#define ENEMY_ZIGZAG_SPEED_X        140.0f
#define ENEMY_ZIGZAG_FREQ           3.0f
#define ENEMY_ZIGZAG_HP             2
#define ENEMY_ZIGZAG_SCORE          150
#define ENEMY_ZIGZAG_FIRE_COOLDOWN  1.8f

// Parametri nemico bomber
#define ENEMY_BOMBER_WIDTH          98.0f
#define ENEMY_BOMBER_HEIGHT         98.0f
#define ENEMY_BOMBER_SPEED          55.0f
#define ENEMY_BOMBER_HP             8
#define ENEMY_BOMBER_SCORE          400
#define ENEMY_BOMBER_FIRE_COOLDOWN  2.2f

// Intervallo di spawn nemici
#define ENEMY_SPAWN_MIN_INTERVAL    1.2f
#define ENEMY_SPAWN_MAX_INTERVAL    2.4f

// Parametri animazione esplosioni
#define EXPLOSION_WIDTH             32.0f
#define EXPLOSION_HEIGHT            32.0f
#define EXPLOSION_FRAME_COUNT       6
#define EXPLOSION_FRAME_DURATION    0.06f

#endif // GAME_CONFIG_H

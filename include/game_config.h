#ifndef GAME_CONFIG_H
#define GAME_CONFIG_H

#define SCREEN_WIDTH       640
#define SCREEN_HEIGHT      480
#define TARGET_FPS         60
#define GAME_TITLE         "1945"

#define PLAYER_WIDTH                64.0f
#define PLAYER_HEIGHT               64.0f
#define PLAYER_SPEED                240.0f
#define PLAYER_MAX_HP               18
#define PLAYER_START_LIVES          3
#define PLAYER_ANIM_FRAME_COUNT     3
#define PLAYER_ANIM_FRAME_DURATION  0.08f
#define PLAYER_FIRE_COOLDOWN        0.18f

#define PLAYER_BULLET_WIDTH         11.0f
#define PLAYER_BULLET_HEIGHT        21.0f
#define PLAYER_BULLET_SPEED         520.0f
#define PLAYER_BULLET_DAMAGE        1

#define ENEMY_BULLET_WIDTH          10.0f
#define ENEMY_BULLET_HEIGHT         11.0f
#define ENEMY_BULLET_SPEED          220.0f
#define ENEMY_BULLET_DAMAGE         1

#define SCROLL_SPEED                60.0f
#define HUD_HEIGHT                  64.0f

#endif // GAME_CONFIG_H

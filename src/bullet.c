#include "bullet.h"

#include <stddef.h>

#include "game_config.h"
#include "pool.h"

static bool bullet_is_offscreen(const Bullet *bullet)
{
    float playfield_bottom = (float)SCREEN_HEIGHT - HUD_HEIGHT;

    return (bullet->pos.y + bullet->h < 0.0f) ||
           (bullet->pos.y > playfield_bottom) ||
           (bullet->pos.x + bullet->w < 0.0f) ||
           (bullet->pos.x > (float)SCREEN_WIDTH);
}

Bullet *bullet_spawn(aiv_vector_t *bullets,
                     Vector2 pos,
                     Vector2 vel,
                     float w,
                     float h,
                     int damage,
                     BulletOwner owner)
{
    if (!bullets)
    {
        return NULL;
    }

    Bullet *b = POOL_ACQUIRE(bullets, Bullet);
    if (!b)
    {
        return NULL;
    }

    b->pos = pos;
    b->vel = vel;
    b->w = w;
    b->h = h;
    b->damage = damage;
    b->owner = owner;
    return b;
}

Bullet *bullet_spawn_player(aiv_vector_t *bullets, const Player *player)
{
    if (!bullets || !player || !player->active)
    {
        return NULL;
    }

    float center_x = player->pos.x + (player->w - PLAYER_BULLET_WIDTH) * 0.5f;
    float spawn_y = player->pos.y - PLAYER_BULLET_HEIGHT * 0.5f;
    Vector2 vel_up = {0.0f, -PLAYER_BULLET_SPEED};

    return bullet_spawn(bullets,
                        (Vector2){center_x, spawn_y},
                        vel_up,
                        PLAYER_BULLET_WIDTH,
                        PLAYER_BULLET_HEIGHT,
                        PLAYER_BULLET_DAMAGE,
                        BULLET_PLAYER);
}

Bullet *bullet_spawn_enemy(aiv_vector_t *bullets, Vector2 pos, Vector2 vel)
{
    return bullet_spawn(bullets,
                        pos,
                        vel,
                        ENEMY_BULLET_WIDTH,
                        ENEMY_BULLET_HEIGHT,
                        ENEMY_BULLET_DAMAGE,
                        BULLET_ENEMY);
}

void bullets_update(aiv_vector_t *bullets, float dt)
{
    if (!bullets || dt < 0.0f)
    {
        return;
    }

    for (size_t i = 0; i < bullets->count; ++i)
    {
        Bullet *b = (Bullet *)aiv_vector_at(bullets, i);
        if (!b->active)
        {
            continue;
        }

        b->pos.x += b->vel.x * dt;
        b->pos.y += b->vel.y * dt;

        if (bullet_is_offscreen(b))
        {
            POOL_RELEASE(b, Bullet);
        }
    }
}

#include "bullet.h"

#include "game_config.h"
#include "game_utils.h"

static bool bullet_is_offscreen(const Bullet *bullet)
{
    float playfield_bottom = (float)SCREEN_HEIGHT - HUD_HEIGHT;

    return (bullet->pos.y + bullet->h < 0.0f) ||
           (bullet->pos.y > playfield_bottom) ||
           (bullet->pos.x + bullet->w < 0.0f) ||
           (bullet->pos.x > (float)SCREEN_WIDTH);
}

void bullet_spawn(aiv_vector_t *bullets,
                  Vector2 pos,
                  Vector2 vel,
                  float w,
                  float h,
                  int damage,
                  BulletOwner owner)
{
    if (!bullets)
    {
        return;
    }

    Bullet b = {0};
    b.pos = pos;
    b.vel = vel;
    b.w = w;
    b.h = h;
    b.damage = damage;
    b.owner = owner;
    b.active = true;

    aiv_vector_add(bullets, &b);
}

void bullet_spawn_player(aiv_vector_t *bullets, const Player *player)
{
    if (!bullets || !player || !player->active)
    {
        return;
    }

    float center_x = player->pos.x + (player->w - PLAYER_BULLET_WIDTH) * 0.5f;
    float spawn_y = player->pos.y - PLAYER_BULLET_HEIGHT * 0.5f;
    Vector2 vel_up = {0.0f, -PLAYER_BULLET_SPEED};

    bullet_spawn(bullets,
                 (Vector2){center_x, spawn_y},
                 vel_up,
                 PLAYER_BULLET_WIDTH,
                 PLAYER_BULLET_HEIGHT,
                 PLAYER_BULLET_DAMAGE,
                 BULLET_PLAYER);
}

void bullet_spawn_enemy(aiv_vector_t *bullets, Vector2 pos, Vector2 vel)
{
    bullet_spawn(bullets,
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

    size_t i = 0;
    while (i < bullets->count)
    {
        Bullet *b = (Bullet *)aiv_vector_at(bullets, i);

        if (b->active)
        {
            b->pos.x += b->vel.x * dt;
            b->pos.y += b->vel.y * dt;

            if (bullet_is_offscreen(b))
            {
                b->active = false;
            }
        }

        if (!b->active)
        {
            vec_remove_swap(bullets, i);
        }
        else
        {
            ++i;
        }
    }
}

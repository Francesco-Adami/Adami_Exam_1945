#include "explosion.h"

#include <stddef.h>

#include "game_config.h"
#include "pool.h"

Explosion *explosion_spawn(aiv_vector_t *explosions, Vector2 center)
{
    if (!explosions)
    {
        return NULL;
    }

    Explosion *exp = POOL_ACQUIRE(explosions, Explosion);
    if (!exp)
    {
        return NULL;
    }

    exp->pos.x = center.x - EXPLOSION_WIDTH * 0.5f;
    exp->pos.y = center.y - EXPLOSION_HEIGHT * 0.5f;
    exp->timer = 0.0f;
    exp->duration = EXPLOSION_FRAME_DURATION * (float)EXPLOSION_FRAME_COUNT;
    exp->frame = 0;
    exp->max_frames = EXPLOSION_FRAME_COUNT;
    return exp;
}

void explosions_update(aiv_vector_t *explosions, float dt)
{
    if (!explosions || dt < 0.0f)
    {
        return;
    }

    for (size_t i = 0; i < explosions->count; ++i)
    {
        Explosion *exp = (Explosion *)aiv_vector_at(explosions, i);
        if (!exp->active)
        {
            continue;
        }

        exp->timer += dt;
        if (exp->duration <= 0.0f || exp->max_frames <= 0 || exp->timer >= exp->duration)
        {
            POOL_RELEASE(exp, Explosion);
            continue;
        }

        float frame_duration = exp->duration / (float)exp->max_frames;
        int frame = (int)(exp->timer / frame_duration);
        if (frame >= exp->max_frames)
        {
            POOL_RELEASE(exp, Explosion);
        }
        else
        {
            exp->frame = frame;
        }
    }
}

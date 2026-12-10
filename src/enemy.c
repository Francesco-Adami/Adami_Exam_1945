#include "enemy.h"

#include <math.h>
#include <stddef.h>

#include "bullet.h"
#include "game_config.h"
#include "game_utils.h"
#include "pool.h"

static bool enemy_is_offscreen(const Enemy *enemy)
{
    float playfield_bottom = (float)SCREEN_HEIGHT - HUD_HEIGHT; // Limite inferiore sopra l'HUD

    // True se il nemico è uscito oltre i bordi utili
    return (enemy->pos.y > playfield_bottom) ||
           (enemy->pos.x + enemy->w < -enemy->w) ||
           (enemy->pos.x > (float)SCREEN_WIDTH + enemy->w);
}

static bool enemy_can_shoot(const Enemy *enemy)
{
    float playfield_bottom = (float)SCREEN_HEIGHT - HUD_HEIGHT;
    // Spara solo quando è interamente visibile nell'area di gioco
    return (enemy->pos.y >= 0.0f) && (enemy->pos.y + enemy->h < playfield_bottom);
}

static Vector2 enemy_bullet_origin(const Enemy *enemy)
{
    // Punto di uscita del proiettile centrato sotto il nemico
    return (Vector2){
        enemy->pos.x + (enemy->w - ENEMY_BULLET_WIDTH) * 0.5f,
        enemy->pos.y + enemy->h};
}

static Vector2 aim_velocity_at_player(Vector2 origin, const Player *player, float speed)
{
    if (!player || !player->active)
    {
        return (Vector2){0.0f, speed}; // Fallback verticale se il player non è attivo
    }

    // Calcola il vettore normalizzato verso il centro del player
    float target_x = player->pos.x + player->w * 0.5f;
    float target_y = player->pos.y + player->h * 0.5f;
    float dx = target_x - origin.x;
    float dy = target_y - origin.y;
    float len = sqrtf(dx * dx + dy * dy);

    if (len <= 0.001f)
    {
        return (Vector2){0.0f, speed}; // Evita divisione per zero
    }

    return (Vector2){(dx / len) * speed, (dy / len) * speed};
}

static void update_fighter_movement(Enemy *enemy, float dt)
{
    // Movimento rettilineo uniforme
    enemy->pos.x += enemy->vel.x * dt;
    enemy->pos.y += enemy->vel.y * dt;
}

static void update_zigzag_movement(Enemy *enemy, float dt)
{
    // Oscilla orizzontalmente col coseno mentre scende
    enemy->vel.x = cosf(enemy->timer * ENEMY_ZIGZAG_FREQ) * ENEMY_ZIGZAG_SPEED_X;
    enemy->pos.x += enemy->vel.x * dt;
    enemy->pos.y += enemy->vel.y * dt;
    enemy->pos.x = clampf(enemy->pos.x, 0.0f, (float)SCREEN_WIDTH - enemy->w); // Resta entro i bordi laterali
}

static void update_bomber_movement(Enemy *enemy, float dt)
{
    // Discesa lenta in linea retta
    enemy->pos.x += enemy->vel.x * dt;
    enemy->pos.y += enemy->vel.y * dt;
}

static void enemy_fire(Enemy *enemy, aiv_vector_t *bullets, const Player *player)
{
    if (!bullets)
    {
        return;
    }

    Vector2 origin = enemy_bullet_origin(enemy);

    switch (enemy->type)
    {
    case ENEMY_FIGHTER:
        // Colpo singolo dritto verso il basso
        bullet_spawn_enemy(bullets, origin, (Vector2){0.0f, ENEMY_BULLET_SPEED});
        enemy->fire_cooldown = ENEMY_FIGHTER_FIRE_COOLDOWN;
        break;

    case ENEMY_ZIGZAG:
        // Colpo singolo mirato verso il player
        bullet_spawn_enemy(bullets, origin, aim_velocity_at_player(origin, player, ENEMY_BULLET_SPEED));
        enemy->fire_cooldown = ENEMY_ZIGZAG_FIRE_COOLDOWN;
        break;

    case ENEMY_BOMBER:
    {
        // Raffica a ventaglio da 3 proiettili verso il basso
        float spread_x = ENEMY_BULLET_SPEED * 0.35f;
        float spread_y = ENEMY_BULLET_SPEED * 0.94f;
        bullet_spawn_enemy(bullets, origin, (Vector2){-spread_x, spread_y});
        bullet_spawn_enemy(bullets, origin, (Vector2){0.0f, ENEMY_BULLET_SPEED});
        bullet_spawn_enemy(bullets, origin, (Vector2){spread_x, spread_y});
        enemy->fire_cooldown = ENEMY_BOMBER_FIRE_COOLDOWN;
        break;
    }

    default:
        bullet_spawn_enemy(bullets, origin, (Vector2){0.0f, ENEMY_BULLET_SPEED});
        enemy->fire_cooldown = ENEMY_FIGHTER_FIRE_COOLDOWN;
        break;
    }
}

void enemies_reset(aiv_vector_t *enemies,
                   float *spawn_timer,
                   unsigned int *rng_state)
{
    if (enemies)
    {
        pool_reset(enemies); // Disattiva tutti i nemici nel pool
    }

    if (spawn_timer)
    {
        if (rng_state)
        {
            *spawn_timer = rng_range_float(rng_state, ENEMY_SPAWN_MIN_INTERVAL, ENEMY_SPAWN_MAX_INTERVAL);
        }
        else
        {
            *spawn_timer = ENEMY_SPAWN_MIN_INTERVAL; // Fallback deterministico senza RNG
        }
    }
}

Enemy *enemy_spawn(aiv_vector_t *enemies, EnemyType type, Vector2 pos)
{
    if (!enemies)
    {
        return NULL;
    }

    Enemy *enemy = POOL_ACQUIRE(enemies, Enemy); // Acquisisce uno slot dal pool nemici
    if (!enemy)
    {
        return NULL;
    }

    enemy->pos = pos;
    enemy->type = type;
    enemy->timer = 0.0f;

    // Configura dimensioni, HP, punteggio e fuoco per tipo
    switch (type)
    {
    case ENEMY_FIGHTER:
        enemy->w = ENEMY_FIGHTER_WIDTH;
        enemy->h = ENEMY_FIGHTER_HEIGHT;
        enemy->vel = (Vector2){0.0f, ENEMY_FIGHTER_SPEED};
        enemy->hp = ENEMY_FIGHTER_HP;
        enemy->score_value = ENEMY_FIGHTER_SCORE;
        enemy->fire_cooldown = ENEMY_FIGHTER_FIRE_COOLDOWN * 0.5f;
        break;

    case ENEMY_ZIGZAG:
        enemy->w = ENEMY_ZIGZAG_WIDTH;
        enemy->h = ENEMY_ZIGZAG_HEIGHT;
        enemy->vel = (Vector2){ENEMY_ZIGZAG_SPEED_X, ENEMY_ZIGZAG_SPEED_Y};
        enemy->hp = ENEMY_ZIGZAG_HP;
        enemy->score_value = ENEMY_ZIGZAG_SCORE;
        enemy->fire_cooldown = ENEMY_ZIGZAG_FIRE_COOLDOWN * 0.6f;
        break;

    case ENEMY_BOMBER:
    default:
        enemy->w = ENEMY_BOMBER_WIDTH;
        enemy->h = ENEMY_BOMBER_HEIGHT;
        enemy->vel = (Vector2){0.0f, ENEMY_BOMBER_SPEED};
        enemy->hp = ENEMY_BOMBER_HP;
        enemy->score_value = ENEMY_BOMBER_SCORE;
        enemy->fire_cooldown = ENEMY_BOMBER_FIRE_COOLDOWN * 0.5f;
        break;
    }

    return enemy;
}

Enemy *enemy_spawn_random(aiv_vector_t *enemies,
                          int wave,
                          unsigned int *rng_state)
{
    if (!enemies || !rng_state)
    {
        return NULL;
    }

    // Estrae il tipo nemico con probabilità scalate per ondata
    int roll = rng_range_int(rng_state, 0, 99);
    int bomber_chance = (wave >= 2) ? 20 : 12;
    int zigzag_chance = 35;

    EnemyType type = ENEMY_FIGHTER;
    float w = ENEMY_FIGHTER_WIDTH;
    float h = ENEMY_FIGHTER_HEIGHT;

    if (roll < bomber_chance)
    {
        type = ENEMY_BOMBER;
        w = ENEMY_BOMBER_WIDTH;
        h = ENEMY_BOMBER_HEIGHT;
    }
    else if (roll < bomber_chance + zigzag_chance)
    {
        type = ENEMY_ZIGZAG;
        w = ENEMY_ZIGZAG_WIDTH;
        h = ENEMY_ZIGZAG_HEIGHT;
    }

    // Posizione X casuale entro i bordi e Y sopra lo schermo
    float x = rng_range_float(rng_state, 0.0f, (float)SCREEN_WIDTH - w);
    float y = -h;

    return enemy_spawn(enemies, type, (Vector2){x, y});
}

void enemies_update(aiv_vector_t *enemies,
                    aiv_vector_t *bullets,
                    const Player *player,
                    int wave,
                    float *spawn_timer,
                    unsigned int *rng_state,
                    float dt)
{
    if (!enemies || dt < 0.0f)
    {
        return;
    }

    // Aggiorna tutti i nemici già attivi prima del nuovo spawn
    for (size_t i = 0; i < enemies->count; ++i)
    {
        Enemy *enemy = (Enemy *)aiv_vector_at(enemies, i);
        if (!enemy->active)
        {
            continue;
        }

        enemy->timer += dt; // Aggiorna il tempo di vita del nemico

        switch (enemy->type)
        {
        case ENEMY_FIGHTER:
            update_fighter_movement(enemy, dt);
            break;
        case ENEMY_ZIGZAG:
            update_zigzag_movement(enemy, dt);
            break;
        case ENEMY_BOMBER:
        default:
            update_bomber_movement(enemy, dt);
            break;
        }

        if (enemy_is_offscreen(enemy))
        {
            POOL_RELEASE(enemy, Enemy); // Rilascia i nemici usciti dallo schermo
            continue;
        }

        // Gestisce il cooldown di fuoco se il nemico è visibile
        enemy->fire_cooldown -= dt;
        if (enemy->fire_cooldown <= 0.0f && enemy_can_shoot(enemy))
        {
            enemy_fire(enemy, bullets, player);
        }
    }

    // Gestisce lo spawn periodico accelerando con le ondate
    if (spawn_timer && rng_state)
    {
        *spawn_timer -= dt;
        if (*spawn_timer <= 0.0f)
        {
            enemy_spawn_random(enemies, wave, rng_state);

            float wave_scale = 1.0f - (float)(wave > 1 ? wave - 1 : 0) * 0.08f;
            wave_scale = clampf(wave_scale, 0.45f, 1.0f);
            *spawn_timer = rng_range_float(rng_state,
                                           ENEMY_SPAWN_MIN_INTERVAL * wave_scale,
                                           ENEMY_SPAWN_MAX_INTERVAL * wave_scale);
        }
    }
}

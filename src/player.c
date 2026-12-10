#include "player.h"

#include <math.h>

#include "bullet.h"
#include "game_config.h"
#include "game_utils.h"

static void player_set_spawn_position(Player *player)
{
    // Posiziona il player centrato in basso sopra l'HUD
    player->pos.x = (SCREEN_WIDTH - player->w) * 0.5f;
    player->pos.y = SCREEN_HEIGHT - HUD_HEIGHT - player->h - 32.0f;
}

void player_reset(Player *player)
{
    if (!player)
    {
        return;
    }

    player->w = PLAYER_WIDTH;
    player->h = PLAYER_HEIGHT;
    player_set_spawn_position(player);
    player->speed = PLAYER_SPEED;
    player->max_hp = PLAYER_MAX_HP;
    player->hp = PLAYER_MAX_HP;
    player->lives = PLAYER_START_LIVES;
    player->fire_cooldown = 0.0f;
    player->invuln_timer = 0.0f;
    player->control_lock_timer = 0.0f;
    player->anim_frame = 0;
    player->anim_timer = 0.0f;
    player->active = true;
}

void player_update(Player *player, const PlayerInput *input, float dt)
{
    if (!player || !player->active || dt < 0.0f)
    {
        return;
    }

    if (player->control_lock_timer > 0.0f)
    {
        // Blocca i controlli durante i 3 secondi post-morte
        player->control_lock_timer -= dt;
        if (player->control_lock_timer < 0.0f)
        {
            player->control_lock_timer = 0.0f;
        }
    }
    else if (input)
    {
        float dx = input->move_x;
        float dy = input->move_y;

        if (dx != 0.0f || dy != 0.0f)
        {
            // Normalizza il vettore per mantenere costante la velocità diagonale
            float len = sqrtf(dx * dx + dy * dy);
            if (len > 0.0f)
            {
                dx /= len;
                dy /= len;
            }

            player->pos.x += dx * player->speed * dt;
            player->pos.y += dy * player->speed * dt;
            // Limita la posizione entro l'area di gioco sopra l'HUD
            player->pos.x = clampf(player->pos.x, 0.0f, (float)SCREEN_WIDTH - player->w);
            player->pos.y = clampf(player->pos.y, 0.0f, (float)SCREEN_HEIGHT - player->h - HUD_HEIGHT);
        }
    }

    // Aggiorna il cooldown di fuoco
    if (player->fire_cooldown > 0.0f)
    {
        player->fire_cooldown -= dt;
        if (player->fire_cooldown < 0.0f)
        {
            player->fire_cooldown = 0.0f;
        }
    }

    // Aggiorna il timer di invulnerabilità
    if (player->invuln_timer > 0.0f)
    {
        player->invuln_timer -= dt;
        if (player->invuln_timer < 0.0f)
        {
            player->invuln_timer = 0.0f;
        }
    }

    // Avanza in loop l'animazione a 3 frame delle eliche
    player->anim_timer += dt;
    while (player->anim_timer >= PLAYER_ANIM_FRAME_DURATION)
    {
        player->anim_timer -= PLAYER_ANIM_FRAME_DURATION;
        player->anim_frame = (player->anim_frame + 1) % PLAYER_ANIM_FRAME_COUNT;
    }
}

bool player_try_shoot(Player *player, const PlayerInput *input, aiv_vector_t *bullets)
{
    if (!player || !input || !bullets || !player->active)
    {
        return false;
    }

    if (player->control_lock_timer > 0.0f)
    {
        return false;
    }

    if (!input->shoot || player->fire_cooldown > 0.0f)
    {
        return false;
    }

    if (!bullet_spawn_player(bullets, player))
    {
        return false;
    }
    player->fire_cooldown = PLAYER_FIRE_COOLDOWN; // Imposta l'attesa per il colpo successivo
    return true;
}

bool player_take_damage(Player *player, int damage, bool *lost_life)
{
    if (lost_life)
    {
        *lost_life = false; // Inizializza il flag di uscita
    }

    if (!player || !player->active || damage <= 0 || player->invuln_timer > 0.0f)
    {
        return false;
    }

    player->hp -= damage; // Riduce l'energia corrente
    if (player->hp <= 0)
    {
        player->lives--; // Scala una vita all'azzeramento dell'energia
        if (lost_life)
        {
            *lost_life = true;
        }

        if (player->lives <= 0)
        {
            // Vite esaurite: disattiva il player
            player->lives = 0;
            player->hp = 0;
            player->active = false;
        }
        else
        {
            // Respawn con energia piena, blink e comandi bloccati 3s
            player->hp = player->max_hp;
            player_set_spawn_position(player);
            player->fire_cooldown = 0.0f;
            player->invuln_timer = PLAYER_RESPAWN_DURATION;
            player->control_lock_timer = PLAYER_RESPAWN_DURATION;
        }
    }

    return true;
}

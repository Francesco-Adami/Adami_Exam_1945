#include <math.h>
#include <stdbool.h>

#include "aiv-unit.h"
#include "aiv_vector.h"
#include "background.h"
#include "bullet.h"
#include "collision.h"
#include "enemy.h"
#include "explosion.h"
#include "game_config.h"
#include "game_state.h"
#include "game_utils.h"
#include "player.h"
#include "pool.h"

static bool float_near(float a, float b, float eps)
{
    return fabsf(a - b) <= eps;
}

AIV_UNIT_TEST(test_screen_config)
{
    AIV_UNIT_INT_EQ(640, SCREEN_WIDTH);
    AIV_UNIT_INT_EQ(480, SCREEN_HEIGHT);
    AIV_UNIT_INT_EQ(60, TARGET_FPS);
}

AIV_UNIT_TEST(test_aiv_vector_basic)
{
    aiv_vector_t vec;
    aiv_vector_init(&vec, sizeof(int));

    int value = 42;
    aiv_vector_add(&vec, &value);

    AIV_UNIT_INT_EQ(1, (int)aiv_vector_size(&vec));
    AIV_UNIT_INT_EQ(42, *(int *)aiv_vector_at(&vec, 0));

    aiv_vector_destroy(&vec);
}

AIV_UNIT_TEST(test_vec_remove_swap_and_clear)
{
    aiv_vector_t vec;
    aiv_vector_init(&vec, sizeof(int));

    int a = 10, b = 20, c = 30;
    aiv_vector_add(&vec, &a);
    aiv_vector_add(&vec, &b);
    aiv_vector_add(&vec, &c);

    vec_remove_swap(&vec, 0);
    AIV_UNIT_INT_EQ(2, (int)aiv_vector_size(&vec));
    AIV_UNIT_INT_EQ(30, *(int *)aiv_vector_at(&vec, 0));
    AIV_UNIT_INT_EQ(20, *(int *)aiv_vector_at(&vec, 1));

    vec_clear(&vec);
    AIV_UNIT_INT_EQ(0, (int)aiv_vector_size(&vec));

    aiv_vector_destroy(&vec);
}

AIV_UNIT_TEST(test_rect_overlaps)
{
    Rect a = {0.0f, 0.0f, 32.0f, 32.0f};
    Rect b = {16.0f, 16.0f, 32.0f, 32.0f};
    Rect c = {32.0f, 0.0f, 32.0f, 32.0f};

    AIV_UNIT_TRUE(rect_overlaps(a, b));
    AIV_UNIT_TRUE(!rect_overlaps(a, c));
}

AIV_UNIT_TEST(test_game_state_lifecycle_and_reset)
{
    GameState state;
    game_state_init(&state);

    AIV_UNIT_INT_EQ(SCREEN_MENU, (int)state.screen);
    AIV_UNIT_INT_EQ(PLAYER_MAX_HP, state.player.hp);
    AIV_UNIT_INT_EQ(PLAYER_START_LIVES, state.player.lives);
    AIV_UNIT_INT_EQ(BULLET_POOL_CAPACITY, (int)aiv_vector_size(&state.bullets));
    AIV_UNIT_INT_EQ(ENEMY_POOL_CAPACITY, (int)aiv_vector_size(&state.enemies));
    AIV_UNIT_INT_EQ(ISLAND_POOL_CAPACITY, (int)aiv_vector_size(&state.islands));
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.enemies, Enemy));

    void *bullets_buffer = state.bullets.items;
    void *enemies_buffer = state.enemies.items;

    Bullet *bullet = POOL_ACQUIRE(&state.bullets, Bullet);
    AIV_UNIT_TRUE(bullet != NULL);
    AIV_UNIT_INT_EQ(1, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));
    state.score = 1500;
    state.wave = 3;

    game_state_reset(&state);

    AIV_UNIT_INT_EQ(0, state.score);
    AIV_UNIT_INT_EQ(1500, state.high_score);
    AIV_UNIT_INT_EQ(1, state.wave);
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));
    AIV_UNIT_TRUE(state.bullets.items == bullets_buffer);
    AIV_UNIT_TRUE(state.enemies.items == enemies_buffer);

    game_state_destroy(&state);
    AIV_UNIT_TRUE(state.bullets.items == NULL);
    AIV_UNIT_TRUE(state.enemies.items == NULL);
    AIV_UNIT_TRUE(state.islands.items == NULL);
}

AIV_UNIT_TEST(test_game_state_screen_transitions)
{
    GameState state;
    game_state_init(&state);

    PlayerInput input = {0};
    input.confirm = true;
    game_state_update(&state, &input, 1.0f / 60.0f);
    AIV_UNIT_INT_EQ(SCREEN_PLAYING, (int)state.screen);

    input.confirm = false;
    input.pause = true;
    game_state_update(&state, &input, 1.0f / 60.0f);
    AIV_UNIT_TRUE(state.paused);

    state.screen = SCREEN_GAME_OVER;
    input.pause = false;
    input.confirm = true;
    game_state_update(&state, &input, 1.0f / 60.0f);
    AIV_UNIT_INT_EQ(SCREEN_PLAYING, (int)state.screen);
    AIV_UNIT_TRUE(!state.paused);

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_player_animation_loop)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;

    PlayerInput input = {0};

    AIV_UNIT_INT_EQ(0, state.player.anim_frame);

    game_state_update(&state, &input, PLAYER_ANIM_FRAME_DURATION);
    AIV_UNIT_INT_EQ(1, state.player.anim_frame);

    game_state_update(&state, &input, PLAYER_ANIM_FRAME_DURATION);
    AIV_UNIT_INT_EQ(2, state.player.anim_frame);

    game_state_update(&state, &input, PLAYER_ANIM_FRAME_DURATION);
    AIV_UNIT_INT_EQ(0, state.player.anim_frame);

    state.paused = true;
    game_state_update(&state, &input, PLAYER_ANIM_FRAME_DURATION);
    AIV_UNIT_INT_EQ(0, state.player.anim_frame);

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_player_movement_cardinal)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;

    float dt = 0.5f;
    float start_x = state.player.pos.x;
    float start_y = state.player.pos.y;

    PlayerInput input = {0};
    input.move_x = 1.0f;
    game_state_update(&state, &input, dt);
    AIV_UNIT_TRUE(float_near(state.player.pos.x, start_x + PLAYER_SPEED * dt, 0.01f));
    AIV_UNIT_TRUE(float_near(state.player.pos.y, start_y, 0.01f));

    input.move_x = -1.0f;
    game_state_update(&state, &input, dt);
    AIV_UNIT_TRUE(float_near(state.player.pos.x, start_x, 0.01f));

    input.move_x = 0.0f;
    input.move_y = -1.0f;
    game_state_update(&state, &input, dt);
    AIV_UNIT_TRUE(float_near(state.player.pos.y, start_y - PLAYER_SPEED * dt, 0.01f));

    input.move_y = 1.0f;
    game_state_update(&state, &input, dt);
    AIV_UNIT_TRUE(float_near(state.player.pos.y, start_y, 0.01f));

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_player_movement_diagonal_normalized)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;
    state.player.pos.x = 200.0f;
    state.player.pos.y = 200.0f;

    float dt = 0.25f;
    PlayerInput input = {0};
    input.move_x = 1.0f;
    input.move_y = -1.0f;
    game_state_update(&state, &input, dt);

    float dx = state.player.pos.x - 200.0f;
    float dy = state.player.pos.y - 200.0f;
    float dist = sqrtf(dx * dx + dy * dy);

    AIV_UNIT_TRUE(float_near(dist, PLAYER_SPEED * dt, 0.01f));

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_player_movement_clamping)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;

    PlayerInput input = {0};
    input.move_x = -1.0f;
    input.move_y = -1.0f;
    game_state_update(&state, &input, 10.0f);
    AIV_UNIT_TRUE(float_near(state.player.pos.x, 0.0f, 0.01f));
    AIV_UNIT_TRUE(float_near(state.player.pos.y, 0.0f, 0.01f));

    input.move_x = 1.0f;
    input.move_y = 1.0f;
    game_state_update(&state, &input, 10.0f);
    AIV_UNIT_TRUE(float_near(state.player.pos.x, (float)SCREEN_WIDTH - PLAYER_WIDTH, 0.01f));
    AIV_UNIT_TRUE(float_near(state.player.pos.y, (float)SCREEN_HEIGHT - PLAYER_HEIGHT - HUD_HEIGHT, 0.01f));

    float clamped_x = state.player.pos.x;
    state.paused = true;
    input.move_x = -1.0f;
    input.move_y = 0.0f;
    game_state_update(&state, &input, 0.5f);
    AIV_UNIT_TRUE(float_near(state.player.pos.x, clamped_x, 0.01f));

    state.paused = false;
    state.player.active = false;
    game_state_update(&state, &input, 0.5f);
    AIV_UNIT_TRUE(float_near(state.player.pos.x, clamped_x, 0.01f));

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_player_shooting_and_cooldown)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;

    PlayerInput input = {0};
    input.shoot = true;

    game_state_update(&state, &input, 0.016f);
    AIV_UNIT_INT_EQ(1, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));

    const Bullet *b = (const Bullet *)aiv_vector_at(&state.bullets, 0);
    AIV_UNIT_TRUE(b->active);
    AIV_UNIT_INT_EQ(BULLET_PLAYER, (int)b->owner);
    AIV_UNIT_TRUE(b->vel.y < 0.0f);

    // Still in cooldown: no second bullet yet
    game_state_update(&state, &input, 0.05f);
    AIV_UNIT_INT_EQ(1, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));

    // Cooldown elapsed: spawns a second bullet
    game_state_update(&state, &input, PLAYER_FIRE_COOLDOWN);
    AIV_UNIT_INT_EQ(2, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_bullet_movement_and_despawn)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;

    PlayerInput input = {0};
    input.shoot = true;
    game_state_update(&state, &input, 0.016f);
    AIV_UNIT_INT_EQ(1, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));

    float y_before = ((const Bullet *)aiv_vector_at(&state.bullets, 0))->pos.y;

    input.shoot = false;
    game_state_update(&state, &input, 0.1f);
    float y_after = ((const Bullet *)aiv_vector_at(&state.bullets, 0))->pos.y;
    AIV_UNIT_TRUE(float_near(y_after, y_before - PLAYER_BULLET_SPEED * 0.1f, 0.01f));

    // Advance enough time to fly past top edge and despawn
    game_state_update(&state, &input, 2.0f);
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));

    // Enemy bullet flying downward despawns past HUD top
    Bullet *eb = bullet_spawn_enemy(&state.bullets,
                                    (Vector2){100.0f, (float)SCREEN_HEIGHT - HUD_HEIGHT - 10.0f},
                                    (Vector2){0.0f, ENEMY_BULLET_SPEED});
    AIV_UNIT_TRUE(eb != NULL);
    AIV_UNIT_INT_EQ(1, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));
    game_state_update(&state, &input, 0.5f);
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_pool_reuse_and_exhaustion)
{
    aiv_vector_t enemy_pool;
    AIV_UNIT_TRUE(pool_init(&enemy_pool, sizeof(Enemy), 2));
    void *initial_buffer = enemy_pool.items;

    Enemy *e0 = POOL_ACQUIRE(&enemy_pool, Enemy);
    Enemy *e1 = POOL_ACQUIRE(&enemy_pool, Enemy);
    Enemy *e2 = POOL_ACQUIRE(&enemy_pool, Enemy);

    AIV_UNIT_TRUE(e0 != NULL);
    AIV_UNIT_TRUE(e1 != NULL);
    AIV_UNIT_TRUE(e2 == NULL);
    AIV_UNIT_INT_EQ(2, (int)POOL_COUNT_ACTIVE(&enemy_pool, Enemy));

    e0->hp = 99;
    POOL_RELEASE(e0, Enemy);
    AIV_UNIT_INT_EQ(1, (int)POOL_COUNT_ACTIVE(&enemy_pool, Enemy));

    Enemy *reused = POOL_ACQUIRE(&enemy_pool, Enemy);
    AIV_UNIT_TRUE(reused == e0);
    AIV_UNIT_INT_EQ(0, reused->hp);
    AIV_UNIT_TRUE(enemy_pool.items == initial_buffer);

    pool_destroy(&enemy_pool);
    AIV_UNIT_TRUE(enemy_pool.items == NULL);
}

AIV_UNIT_TEST(test_islands_spawn_scroll_and_despawn)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;

    size_t initial_active = POOL_COUNT_ACTIVE(&state.islands, Island);
    AIV_UNIT_TRUE(initial_active >= 1 && initial_active <= ISLAND_POOL_CAPACITY);

    const Island *first = NULL;
    for (size_t i = 0; i < state.islands.count; ++i)
    {
        const Island *isl = (const Island *)aiv_vector_at(&state.islands, i);
        if (isl->active)
        {
            AIV_UNIT_TRUE(isl->pos.x >= 0.0f && isl->pos.x <= (float)SCREEN_WIDTH - ISLAND_WIDTH);
            AIV_UNIT_TRUE(isl->variant >= 0 && isl->variant < ISLAND_VARIANT_COUNT);
            if (!first)
            {
                first = isl;
            }
        }
    }
    AIV_UNIT_TRUE(first != NULL);

    float y_before = first->pos.y;
    PlayerInput input = {0};
    game_state_update(&state, &input, 0.5f);
    AIV_UNIT_TRUE(float_near(first->pos.y, y_before + SCROLL_SPEED * 0.5f, 0.01f));

    // Clear pool, force timer expiry, verify spawn above top edge and eventual despawn
    pool_reset(&state.islands);
    state.island_spawn_timer = 0.05f;
    game_state_update(&state, &input, 0.1f);
    AIV_UNIT_INT_EQ(1, (int)POOL_COUNT_ACTIVE(&state.islands, Island));

    const Island *spawned = (const Island *)aiv_vector_at(&state.islands, 0);
    AIV_UNIT_TRUE(spawned->active);
    AIV_UNIT_TRUE(float_near(spawned->pos.y, -ISLAND_HEIGHT, 0.01f));

    // Scroll until spawned island exits past HUD top (distance = SCREEN_HEIGHT - HUD_HEIGHT + ISLAND_HEIGHT = 480)
    state.island_spawn_timer = 100.0f;
    game_state_update(&state, &input, 8.5f);
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.islands, Island));

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_enemy_spawn_types_and_movement)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;
    state.enemy_spawn_timer = 100.0f;

    Enemy *fighter = enemy_spawn(&state.enemies, ENEMY_FIGHTER, (Vector2){100.0f, 50.0f});
    Enemy *zigzag = enemy_spawn(&state.enemies, ENEMY_ZIGZAG, (Vector2){250.0f, 50.0f});
    Enemy *bomber = enemy_spawn(&state.enemies, ENEMY_BOMBER, (Vector2){400.0f, 50.0f});

    AIV_UNIT_TRUE(fighter != NULL && zigzag != NULL && bomber != NULL);
    AIV_UNIT_INT_EQ(ENEMY_FIGHTER_HP, fighter->hp);
    AIV_UNIT_INT_EQ(ENEMY_BOMBER_HP, bomber->hp);
    AIV_UNIT_INT_EQ(3, (int)POOL_COUNT_ACTIVE(&state.enemies, Enemy));

    PlayerInput input = {0};
    game_state_update(&state, &input, 0.25f);

    // Fighter flies straight down
    AIV_UNIT_TRUE(float_near(fighter->pos.x, 100.0f, 0.01f));
    AIV_UNIT_TRUE(float_near(fighter->pos.y, 50.0f + ENEMY_FIGHTER_SPEED * 0.25f, 0.01f));

    // Zigzag moves horizontally as well as downward
    AIV_UNIT_TRUE(fabsf(zigzag->pos.x - 250.0f) > 1.0f);
    AIV_UNIT_TRUE(float_near(zigzag->pos.y, 50.0f + ENEMY_ZIGZAG_SPEED_Y * 0.25f, 0.01f));

    // Bomber flies straight down slower
    AIV_UNIT_TRUE(float_near(bomber->pos.x, 400.0f, 0.01f));
    AIV_UNIT_TRUE(float_near(bomber->pos.y, 50.0f + ENEMY_BOMBER_SPEED * 0.25f, 0.01f));

    // Advance enough for all 3 to exit past playfield bottom
    game_state_update(&state, &input, 10.0f);
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.enemies, Enemy));

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_enemy_shooting_and_spawner)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;
    state.enemy_spawn_timer = 100.0f;

    Enemy *bomber = enemy_spawn(&state.enemies, ENEMY_BOMBER, (Vector2){200.0f, 40.0f});
    AIV_UNIT_TRUE(bomber != NULL);
    bomber->fire_cooldown = 0.05f;

    PlayerInput input = {0};
    game_state_update(&state, &input, 0.1f);
    // Bomber fires a 3-bullet spread
    AIV_UNIT_INT_EQ(3, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));

    // Verify timer-based random spawning
    pool_reset(&state.enemies);
    state.enemy_spawn_timer = 0.05f;
    game_state_update(&state, &input, 0.1f);
    AIV_UNIT_INT_EQ(1, (int)POOL_COUNT_ACTIVE(&state.enemies, Enemy));

    const Enemy *spawned = (const Enemy *)aiv_vector_at(&state.enemies, 0);
    AIV_UNIT_TRUE(spawned->active);
    AIV_UNIT_TRUE(spawned->pos.y < 0.0f);
    AIV_UNIT_TRUE(spawned->pos.x >= 0.0f && spawned->pos.x <= (float)SCREEN_WIDTH - spawned->w);

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_collision_player_bullet_vs_enemy)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;

    Enemy *e = enemy_spawn(&state.enemies, ENEMY_FIGHTER, (Vector2){200.0f, 100.0f});
    AIV_UNIT_TRUE(e != NULL);
    AIV_UNIT_INT_EQ(ENEMY_FIGHTER_HP, e->hp);

    // First hit: damages enemy, consumes bullet
    bullet_spawn(&state.bullets,
                 (Vector2){205.0f, 105.0f},
                 (Vector2){0.0f, -PLAYER_BULLET_SPEED},
                 PLAYER_BULLET_WIDTH,
                 PLAYER_BULLET_HEIGHT,
                 1,
                 BULLET_PLAYER);
    collisions_update(&state);

    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));
    AIV_UNIT_TRUE(e->active);
    AIV_UNIT_INT_EQ(ENEMY_FIGHTER_HP - 1, e->hp);
    AIV_UNIT_INT_EQ(0, state.score);

    // Second hit: kills enemy and awards score
    bullet_spawn(&state.bullets,
                 (Vector2){205.0f, 105.0f},
                 (Vector2){0.0f, -PLAYER_BULLET_SPEED},
                 PLAYER_BULLET_WIDTH,
                 PLAYER_BULLET_HEIGHT,
                 ENEMY_FIGHTER_HP,
                 BULLET_PLAYER);
    collisions_update(&state);

    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.enemies, Enemy));
    AIV_UNIT_INT_EQ(ENEMY_FIGHTER_SCORE, state.score);
    AIV_UNIT_INT_EQ(ENEMY_FIGHTER_SCORE, state.high_score);

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_collision_bullet_vs_bullet)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;

    bullet_spawn(&state.bullets,
                 (Vector2){150.0f, 150.0f},
                 (Vector2){0.0f, -PLAYER_BULLET_SPEED},
                 PLAYER_BULLET_WIDTH,
                 PLAYER_BULLET_HEIGHT,
                 PLAYER_BULLET_DAMAGE,
                 BULLET_PLAYER);
    bullet_spawn_enemy(&state.bullets,
                       (Vector2){152.0f, 152.0f},
                       (Vector2){0.0f, ENEMY_BULLET_SPEED});

    AIV_UNIT_INT_EQ(2, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));
    collisions_update(&state);
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_collision_enemy_bullet_vs_player_and_life_loss)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;
    state.enemy_spawn_timer = 100.0f;

    // Non-lethal bullet hit reduces HP
    bullet_spawn_enemy(&state.bullets,
                       (Vector2){state.player.pos.x + 10.0f, state.player.pos.y + 10.0f},
                       (Vector2){0.0f, ENEMY_BULLET_SPEED});
    collisions_update(&state);

    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));
    AIV_UNIT_INT_EQ(PLAYER_MAX_HP - ENEMY_BULLET_DAMAGE, state.player.hp);
    AIV_UNIT_INT_EQ(PLAYER_START_LIVES, state.player.lives);

    // Lethal bullet hit deducts 1 life, restores HP, locks controls & invuln for 3s
    state.player.hp = 1;
    bullet_spawn_enemy(&state.bullets,
                       (Vector2){state.player.pos.x + 10.0f, state.player.pos.y + 10.0f},
                       (Vector2){0.0f, ENEMY_BULLET_SPEED});
    collisions_update(&state);

    AIV_UNIT_INT_EQ(PLAYER_START_LIVES - 1, state.player.lives);
    AIV_UNIT_INT_EQ(PLAYER_MAX_HP, state.player.hp);
    AIV_UNIT_TRUE(float_near(state.player.control_lock_timer, PLAYER_RESPAWN_DURATION, 0.01f));
    AIV_UNIT_TRUE(float_near(state.player.invuln_timer, PLAYER_RESPAWN_DURATION, 0.01f));

    // During 3s lock: cannot move, cannot shoot, immune to damage
    float locked_x = state.player.pos.x;
    PlayerInput input = {0};
    input.move_x = 1.0f;
    input.shoot = true;
    game_state_update(&state, &input, 1.0f);

    AIV_UNIT_TRUE(float_near(state.player.pos.x, locked_x, 0.01f));
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));

    bullet_spawn_enemy(&state.bullets,
                       (Vector2){state.player.pos.x + 10.0f, state.player.pos.y + 10.0f},
                       (Vector2){0.0f, ENEMY_BULLET_SPEED});
    collisions_update(&state);
    AIV_UNIT_INT_EQ(PLAYER_MAX_HP, state.player.hp);

    // After remaining 2s elapse: controls restored
    pool_reset(&state.bullets);
    game_state_update(&state, &input, 2.0f);
    game_state_update(&state, &input, 0.25f);
    AIV_UNIT_TRUE(state.player.pos.x > locked_x);
    AIV_UNIT_INT_EQ(1, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));

    // Losing last life triggers SCREEN_GAME_OVER
    state.player.lives = 1;
    state.player.hp = 1;
    state.player.invuln_timer = 0.0f;
    bullet_spawn_enemy(&state.bullets,
                       (Vector2){state.player.pos.x + 10.0f, state.player.pos.y + 10.0f},
                       (Vector2){0.0f, ENEMY_BULLET_SPEED});
    collisions_update(&state);

    AIV_UNIT_INT_EQ(0, state.player.lives);
    AIV_UNIT_TRUE(!state.player.active);
    AIV_UNIT_INT_EQ(SCREEN_GAME_OVER, (int)state.screen);

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_collision_enemy_vs_player)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;

    Enemy *e = enemy_spawn(&state.enemies, ENEMY_FIGHTER, state.player.pos);
    AIV_UNIT_TRUE(e != NULL);

    collisions_update(&state);

    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.enemies, Enemy));
    AIV_UNIT_INT_EQ(PLAYER_MAX_HP - ENEMY_COLLISION_DAMAGE, state.player.hp);
    AIV_UNIT_INT_EQ(ENEMY_FIGHTER_SCORE, state.score);

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_explosion_animation_and_release)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;
    state.enemy_spawn_timer = 100.0f;

    Explosion *exp = explosion_spawn(&state.explosions, (Vector2){100.0f, 120.0f});
    AIV_UNIT_TRUE(exp != NULL);
    AIV_UNIT_INT_EQ(1, (int)POOL_COUNT_ACTIVE(&state.explosions, Explosion));
    AIV_UNIT_TRUE(float_near(exp->pos.x, 100.0f - EXPLOSION_WIDTH * 0.5f, 0.01f));
    AIV_UNIT_TRUE(float_near(exp->pos.y, 120.0f - EXPLOSION_HEIGHT * 0.5f, 0.01f));
    AIV_UNIT_INT_EQ(0, exp->frame);

    PlayerInput input = {0};
    game_state_update(&state, &input, EXPLOSION_FRAME_DURATION);
    AIV_UNIT_INT_EQ(1, exp->frame);

    game_state_update(&state, &input, EXPLOSION_FRAME_DURATION * 4.0f);
    AIV_UNIT_INT_EQ(5, exp->frame);

    // Paused freezes animation
    state.paused = true;
    game_state_update(&state, &input, EXPLOSION_FRAME_DURATION * 2.0f);
    AIV_UNIT_TRUE(exp->active);
    AIV_UNIT_INT_EQ(5, exp->frame);

    // Unpaused completes and releases back to pool
    state.paused = false;
    game_state_update(&state, &input, EXPLOSION_FRAME_DURATION);
    AIV_UNIT_TRUE(!exp->active);
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.explosions, Explosion));

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_collisions_spawn_explosions)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;

    // 1. Enemy killed by player bullet spawns 1 explosion centered on enemy
    Enemy *e = enemy_spawn(&state.enemies, ENEMY_FIGHTER, (Vector2){200.0f, 100.0f});
    AIV_UNIT_TRUE(e != NULL);
    bullet_spawn(&state.bullets,
                 (Vector2){205.0f, 105.0f},
                 (Vector2){0.0f, -PLAYER_BULLET_SPEED},
                 PLAYER_BULLET_WIDTH,
                 PLAYER_BULLET_HEIGHT,
                 ENEMY_FIGHTER_HP,
                 BULLET_PLAYER);
    collisions_update(&state);
    AIV_UNIT_INT_EQ(1, (int)POOL_COUNT_ACTIVE(&state.explosions, Explosion));

    // 2. Bullet vs bullet spawns explosion
    pool_reset(&state.explosions);
    bullet_spawn(&state.bullets,
                 (Vector2){150.0f, 150.0f},
                 (Vector2){0.0f, -PLAYER_BULLET_SPEED},
                 PLAYER_BULLET_WIDTH,
                 PLAYER_BULLET_HEIGHT,
                 1,
                 BULLET_PLAYER);
    bullet_spawn_enemy(&state.bullets,
                       (Vector2){152.0f, 152.0f},
                       (Vector2){0.0f, ENEMY_BULLET_SPEED});
    collisions_update(&state);
    AIV_UNIT_INT_EQ(1, (int)POOL_COUNT_ACTIVE(&state.explosions, Explosion));

    // 3. Player losing a life spawns explosion at pre-respawn position
    pool_reset(&state.explosions);
    state.player.pos = (Vector2){50.0f, 80.0f};
    state.player.hp = 1;
    bullet_spawn_enemy(&state.bullets,
                       (Vector2){60.0f, 90.0f},
                       (Vector2){0.0f, ENEMY_BULLET_SPEED});
    collisions_update(&state);
    AIV_UNIT_INT_EQ(1, (int)POOL_COUNT_ACTIVE(&state.explosions, Explosion));

    const Explosion *p_exp = (const Explosion *)aiv_vector_at(&state.explosions, 0);
    AIV_UNIT_TRUE(float_near(p_exp->pos.x, (50.0f + PLAYER_WIDTH * 0.5f) - EXPLOSION_WIDTH * 0.5f, 0.01f));
    AIV_UNIT_TRUE(float_near(p_exp->pos.y, (80.0f + PLAYER_HEIGHT * 0.5f) - EXPLOSION_HEIGHT * 0.5f, 0.01f));

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_audio_events_emitted_and_cleared)
{
    GameState state;
    game_state_init(&state);

    // 1. Menu select emits UI_SELECT
    PlayerInput input = {0};
    input.move_y = 1.0f;
    game_state_update(&state, &input, 0.016f);
    AIV_UNIT_TRUE((state.audio_events & AUDIO_EVENT_UI_SELECT) != 0);

    // 2. Menu confirm on MENU_PLAY emits UI_CONFIRM even after reset
    state.main_menu_selected = MENU_PLAY;
    input.move_y = 0.0f;
    input.confirm = true;
    game_state_update(&state, &input, 0.016f);
    AIV_UNIT_INT_EQ(SCREEN_PLAYING, (int)state.screen);
    AIV_UNIT_TRUE((state.audio_events & AUDIO_EVENT_UI_CONFIRM) != 0);

    // 3. Player shoot emits PLAYER_SHOOT; idle tick clears events
    state.enemy_spawn_timer = 100.0f;
    input.confirm = false;
    input.shoot = true;
    game_state_update(&state, &input, 0.016f);
    AIV_UNIT_TRUE((state.audio_events & AUDIO_EVENT_PLAYER_SHOOT) != 0);

    input.shoot = false;
    game_state_update(&state, &input, 0.016f);
    AIV_UNIT_INT_EQ((int)AUDIO_EVENT_NONE, (int)state.audio_events);

    // 4. Non-lethal enemy bullet hit emits PLAYER_HURT (not EXPLOSION)
    bullet_spawn_enemy(&state.bullets,
                       (Vector2){state.player.pos.x + 10.0f, state.player.pos.y + 10.0f},
                       (Vector2){0.0f, ENEMY_BULLET_SPEED});
    collisions_update(&state);
    AIV_UNIT_TRUE((state.audio_events & AUDIO_EVENT_PLAYER_HURT) != 0);
    AIV_UNIT_TRUE((state.audio_events & AUDIO_EVENT_EXPLOSION) == 0);

    // 5. Lethal hit / enemy death emits EXPLOSION
    state.audio_events = AUDIO_EVENT_NONE;
    state.player.hp = 1;
    bullet_spawn_enemy(&state.bullets,
                       (Vector2){state.player.pos.x + 10.0f, state.player.pos.y + 10.0f},
                       (Vector2){0.0f, ENEMY_BULLET_SPEED});
    collisions_update(&state);
    AIV_UNIT_TRUE((state.audio_events & AUDIO_EVENT_EXPLOSION) != 0);

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_memory_lifecycle_and_idempotent_destroy)
{
    aiv_vector_t zero_pool;
    AIV_UNIT_TRUE(!pool_init(NULL, sizeof(int), 4));
    AIV_UNIT_TRUE(!pool_init(&zero_pool, 0, 4));
    AIV_UNIT_TRUE(pool_init(&zero_pool, sizeof(Bullet), 0));
    AIV_UNIT_TRUE(zero_pool.items == NULL);
    AIV_UNIT_TRUE(POOL_ACQUIRE(&zero_pool, Bullet) == NULL);
    pool_destroy(&zero_pool);
    pool_destroy(&zero_pool);

    GameState state;
    game_state_init(&state);

    void *buf_bullets = state.bullets.items;
    void *buf_enemies = state.enemies.items;
    void *buf_explosions = state.explosions.items;
    void *buf_powerups = state.powerups.items;
    void *buf_islands = state.islands.items;

    AIV_UNIT_TRUE(POOL_ACQUIRE(&state.bullets, Bullet) != NULL);
    AIV_UNIT_TRUE(POOL_ACQUIRE(&state.enemies, Enemy) != NULL);
    AIV_UNIT_TRUE(POOL_ACQUIRE(&state.explosions, Explosion) != NULL);
    AIV_UNIT_TRUE(POOL_ACQUIRE(&state.powerups, PowerUp) != NULL);

    game_state_reset(&state);

    // Zero reallocations on reset; active counts cleared
    AIV_UNIT_TRUE(state.bullets.items == buf_bullets);
    AIV_UNIT_TRUE(state.enemies.items == buf_enemies);
    AIV_UNIT_TRUE(state.explosions.items == buf_explosions);
    AIV_UNIT_TRUE(state.powerups.items == buf_powerups);
    AIV_UNIT_TRUE(state.islands.items == buf_islands);
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.enemies, Enemy));
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.explosions, Explosion));
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.powerups, PowerUp));

    // Destroy frees every pool and is safe if called twice
    game_state_destroy(&state);
    AIV_UNIT_TRUE(state.bullets.items == NULL && state.bullets.capacity == 0);
    AIV_UNIT_TRUE(state.enemies.items == NULL && state.enemies.capacity == 0);
    AIV_UNIT_TRUE(state.explosions.items == NULL && state.explosions.capacity == 0);
    AIV_UNIT_TRUE(state.powerups.items == NULL && state.powerups.capacity == 0);
    AIV_UNIT_TRUE(state.islands.items == NULL && state.islands.capacity == 0);

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_null_and_negative_dt_defensive_guards)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;

    PlayerInput input = {0};
    input.move_x = 1.0f;
    input.shoot = true;

    float start_x = state.player.pos.x;
    float start_scroll = state.scroll_y;

    game_state_update(&state, &input, -1.0f);
    game_state_update(NULL, &input, 0.016f);
    game_state_update(&state, NULL, 0.016f);
    player_update(NULL, &input, 0.016f);
    player_update(&state.player, &input, -0.5f);
    AIV_UNIT_TRUE(!player_try_shoot(NULL, &input, &state.bullets));
    AIV_UNIT_TRUE(!player_take_damage(NULL, 1, NULL));
    AIV_UNIT_TRUE(!player_take_damage(&state.player, 0, NULL));
    AIV_UNIT_TRUE(!player_take_damage(&state.player, -5, NULL));
    bullets_update(&state.bullets, -0.5f);
    enemies_update(&state.enemies, &state.bullets, &state.player, 1, &state.enemy_spawn_timer, &state.rng_state, -0.5f);
    explosions_update(&state.explosions, -0.5f);
    background_update(&state.islands, &state.island_spawn_timer, &state.scroll_y, &state.rng_state, -0.5f);
    collisions_update(NULL);

    AIV_UNIT_TRUE(float_near(state.player.pos.x, start_x, 0.01f));
    AIV_UNIT_TRUE(float_near(state.scroll_y, start_scroll, 0.01f));
    AIV_UNIT_INT_EQ(PLAYER_MAX_HP, state.player.hp);

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_boss_collision_brief_invuln_without_control_lock)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;

    Enemy *boss = enemy_spawn(&state.enemies, ENEMY_BOSS, state.player.pos);
    AIV_UNIT_TRUE(boss != NULL);
    int initial_boss_hp = boss->hp;

    collisions_update(&state);

    // Boss takes collision damage and survives; player gets brief invuln without control lock
    AIV_UNIT_TRUE(boss->active);
    AIV_UNIT_INT_EQ(initial_boss_hp - PLAYER_COLLISION_DAMAGE, boss->hp);
    AIV_UNIT_INT_EQ(PLAYER_MAX_HP - ENEMY_COLLISION_DAMAGE, state.player.hp);
    AIV_UNIT_TRUE(state.player.invuln_timer > 0.0f);
    AIV_UNIT_TRUE(float_near(state.player.control_lock_timer, 0.0f, 0.001f));

    // Immediate next frame collision is ignored while invuln_timer > 0
    collisions_update(&state);
    AIV_UNIT_INT_EQ(PLAYER_MAX_HP - ENEMY_COLLISION_DAMAGE, state.player.hp);

    game_state_destroy(&state);
}

AIV_UNIT_TEST(test_game_over_restart_clears_pools_and_preserves_highscore)
{
    GameState state;
    game_state_init(&state);
    state.screen = SCREEN_PLAYING;
    state.score = 750;
    state.high_score = 750;

    enemy_spawn(&state.enemies, ENEMY_FIGHTER, (Vector2){10.0f, 10.0f});
    explosion_spawn(&state.explosions, (Vector2){50.0f, 50.0f});

    state.player.lives = 1;
    state.player.hp = 1;
    bullet_spawn_enemy(&state.bullets,
                       (Vector2){state.player.pos.x + 10.0f, state.player.pos.y + 10.0f},
                       (Vector2){0.0f, ENEMY_BULLET_SPEED});
    collisions_update(&state);
    AIV_UNIT_INT_EQ(SCREEN_GAME_OVER, (int)state.screen);

    PlayerInput input = {0};
    input.confirm = true;
    game_state_update(&state, &input, 0.016f);

    AIV_UNIT_INT_EQ(SCREEN_PLAYING, (int)state.screen);
    AIV_UNIT_TRUE((state.audio_events & AUDIO_EVENT_UI_CONFIRM) != 0);
    AIV_UNIT_INT_EQ(0, state.score);
    AIV_UNIT_INT_EQ(750, state.high_score);
    AIV_UNIT_INT_EQ(PLAYER_START_LIVES, state.player.lives);
    AIV_UNIT_INT_EQ(PLAYER_MAX_HP, state.player.hp);
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.bullets, Bullet));
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.enemies, Enemy));
    AIV_UNIT_INT_EQ(0, (int)POOL_COUNT_ACTIVE(&state.explosions, Explosion));

    game_state_destroy(&state);
}

AIV_UNIT_RUNNER(
    test_screen_config,
    test_aiv_vector_basic,
    test_vec_remove_swap_and_clear,
    test_rect_overlaps,
    test_game_state_lifecycle_and_reset,
    test_game_state_screen_transitions,
    test_player_animation_loop,
    test_player_movement_cardinal,
    test_player_movement_diagonal_normalized,
    test_player_movement_clamping,
    test_player_shooting_and_cooldown,
    test_bullet_movement_and_despawn,
    test_pool_reuse_and_exhaustion,
    test_islands_spawn_scroll_and_despawn,
    test_enemy_spawn_types_and_movement,
    test_enemy_shooting_and_spawner,
    test_collision_player_bullet_vs_enemy,
    test_collision_bullet_vs_bullet,
    test_collision_enemy_bullet_vs_player_and_life_loss,
    test_collision_enemy_vs_player,
    test_explosion_animation_and_release,
    test_collisions_spawn_explosions,
    test_audio_events_emitted_and_cleared,
    test_memory_lifecycle_and_idempotent_destroy,
    test_null_and_negative_dt_defensive_guards,
    test_boss_collision_brief_invuln_without_control_lock,
    test_game_over_restart_clears_pools_and_preserves_highscore);

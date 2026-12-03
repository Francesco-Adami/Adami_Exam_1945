#include <stdbool.h>

#include "aiv-unit.h"
#include "aiv_vector.h"
#include "game_config.h"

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

AIV_UNIT_RUNNER(test_screen_config, test_aiv_vector_basic);

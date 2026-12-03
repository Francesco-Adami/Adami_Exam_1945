#ifndef AIV_UNIT_H
#define AIV_UNIT_H

#include <stdio.h>

#define AIV_UNIT_INT_EQ(expect, actual)                                                                   \
    if (expect != actual)                                                                                 \
    {                                                                                                     \
        printf("%s: expected %d but was %d [%s#%d]\n", __FUNCTION__, expect, actual, __FILE__, __LINE__); \
    }

#define AIV_UNIT_TRUE(actual)                                                                              \
    if (actual == false)                                                                                   \
    {                                                                                                      \
        printf("%s: expected %s but was %s [%s#%d]\n", __FUNCTION__, "true", "false", __FILE__, __LINE__); \
    }

#define AIV_UNIT_RUNNER(...)                          \
    int main()                                        \
    {                                                 \
        void (*tests[])() = {__VA_ARGS__};            \
        int count = sizeof(tests) / sizeof(tests[0]); \
        for (int i = 0; i < count; ++i)               \
        {                                             \
            tests[i]();                               \
        }                                             \
        puts("Test run completed!");                  \
        return 0;                                     \
    }

#define AIV_UNIT_TEST(name) void name()

#endif // AIV_UNIT_H
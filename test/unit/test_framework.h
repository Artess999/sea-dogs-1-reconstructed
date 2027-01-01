#ifndef SD1_TEST_FRAMEWORK_H
#define SD1_TEST_FRAMEWORK_H

#include <stdio.h>
#include <string.h>

typedef void (*Sd1TestFn)();

struct Sd1TestCase
{
    const char *name;
    Sd1TestFn fn;
    Sd1TestCase *next;
};

struct Sd1TestRegistrar
{
    Sd1TestRegistrar(const char *name, Sd1TestFn fn);
};

void Sd1RegisterTest(const char *name, Sd1TestFn fn);
void Sd1CheckString(const char *actual, const char *expected, const char *expression);
void Sd1CheckNear(float actual, float expected, float tolerance, const char *expression);

extern const char *g_sd1CurrentTest;
extern int g_sd1CheckCount;
extern int g_sd1FailureCount;

#define SD1_TEST(name) \
    static void name(); \
    static Sd1TestRegistrar name##_registrar(#name, name); \
    static void name()

#define SD1_CHECK(condition) \
    do \
    { \
        ++g_sd1CheckCount; \
        if (!(condition)) \
        { \
            ++g_sd1FailureCount; \
            printf("FAIL %s: %s\n", g_sd1CurrentTest, #condition); \
        } \
    } while (0)

#define SD1_CHECK_INT(actual, expected) \
    do \
    { \
        int sd1Actual = (int)(actual); \
        int sd1Expected = (int)(expected); \
        ++g_sd1CheckCount; \
        if (sd1Actual != sd1Expected) \
        { \
            ++g_sd1FailureCount; \
            printf("FAIL %s: %s == %d, expected %d\n", g_sd1CurrentTest, #actual, sd1Actual, sd1Expected); \
        } \
    } while (0)

#define SD1_CHECK_STR(actual, expected) Sd1CheckString((actual), (expected), #actual)
#define SD1_CHECK_NEAR(actual, expected, tolerance) Sd1CheckNear((actual), (expected), (tolerance), #actual)

#endif

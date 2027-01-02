#include "test_framework.h"

static Sd1TestCase *g_tests = 0;
static Sd1TestCase *g_testsTail = 0;
const char *g_sd1CurrentTest = "";
int g_sd1CheckCount = 0;
int g_sd1FailureCount = 0;

Sd1TestRegistrar::Sd1TestRegistrar(const char *name, Sd1TestFn fn)
{
    Sd1RegisterTest(name, fn);
}

void Sd1RegisterTest(const char *name, Sd1TestFn fn)
{
    Sd1TestCase *test = new Sd1TestCase;
    test->name = name;
    test->fn = fn;
    test->next = 0;
    if (g_testsTail)
        g_testsTail->next = test;
    else
        g_tests = test;
    g_testsTail = test;
}

void Sd1CheckString(const char *actual, const char *expected, const char *expression)
{
    ++g_sd1CheckCount;
    if ((actual == 0) != (expected == 0) || (actual && expected && strcmp(actual, expected) != 0))
    {
        ++g_sd1FailureCount;
        printf("FAIL %s: %s == [%s], expected [%s]\n", g_sd1CurrentTest, expression,
               actual ? actual : "(null)", expected ? expected : "(null)");
    }
}

void Sd1CheckNear(float actual, float expected, float tolerance, const char *expression)
{
    ++g_sd1CheckCount;
    float difference = actual - expected;
    if (difference < 0.0f)
        difference = -difference;
    if (difference > tolerance)
    {
        ++g_sd1FailureCount;
        printf("FAIL %s: %s == %f, expected %f (+/- %f)\n", g_sd1CurrentTest, expression, actual, expected, tolerance);
    }
}

int main()
{
    int testCount = 0;
    int failedTests = 0;
    for (Sd1TestCase *test = g_tests; test; test = test->next)
    {
        ++testCount;
        g_sd1CurrentTest = test->name;
        printf("RUN %s\n", test->name);
        fflush(stdout);
        int beforeFailures = g_sd1FailureCount;
        test->fn();
        if (g_sd1FailureCount != beforeFailures)
        {
            ++failedTests;
            printf("FAILED TEST %s\n", test->name);
        }
        fflush(stdout);
    }
    printf("%d tests, %d checks, %d failures\n", testCount, g_sd1CheckCount, g_sd1FailureCount);
    return g_sd1FailureCount == 0 ? 0 : 1;
}

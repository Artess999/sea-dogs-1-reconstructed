#include "test_framework.h"
#include "token_search.h"
#include "CANNON/CANNON_math.h"

SD1_TEST(token_search_returns_null_for_invalid_input)
{
    SD1_CHECK(FindTokenAfterMarker(0, 0) == 0);
    SD1_CHECK(FindTokenAfterMarker(0, "#") == 0);
    SD1_CHECK(FindTokenAfterMarker("abc", 0) == 0);
    SD1_CHECK(FindTokenAfterMarker("", "#") == 0);
    SD1_CHECK(FindTokenAfterMarker("abc", "") == 0);
}

SD1_TEST(token_search_finds_marker_and_skips_spaces)
{
    const char *source = "prefix#value";
    SD1_CHECK_STR(FindTokenAfterMarker(source, "#"), "value");
    SD1_CHECK_STR(FindTokenAfterMarker("prefix#   value", "#"), "value");
    SD1_CHECK_STR(FindTokenAfterMarker("#value", "#"), "value");
    SD1_CHECK_STR(FindTokenAfterMarker("prefix##value", "#"), "#value");
    SD1_CHECK_STR(FindTokenAfterMarker("abc ab", "ab"), "c ab");
}

SD1_TEST(token_search_returns_null_when_marker_missing)
{
    SD1_CHECK(FindTokenAfterMarker("abcdef", "xy") == 0);
    SD1_CHECK(FindTokenAfterMarker("abcdef", "#") == 0);
    SD1_CHECK(FindTokenAfterMarker("a", "ab") == 0);
}

SD1_TEST(cannon_bearing_cardinal_and_diagonal_directions)
{
    const float tolerance = 0.00001f;
    SD1_CHECK_NEAR(CannonBearingRaw(10.0f, 0.0f, 0.0f, 0.0f), -1.57079633f, tolerance);
    SD1_CHECK_NEAR(CannonBearingRaw(-10.0f, 0.0f, 0.0f, 0.0f), 1.57079633f, tolerance);
    SD1_CHECK_NEAR(CannonBearingRaw(0.0f, 10.0f, 0.0f, 0.0f), 0.0f, tolerance);
    SD1_CHECK_NEAR(CannonBearingRaw(10.0f, 10.0f, 0.0f, 0.0f), -2.35619449f, tolerance);
    SD1_CHECK_NEAR(CannonBearingRaw(-10.0f, 10.0f, 0.0f, 0.0f), 2.35619449f, tolerance);
}

SD1_TEST(cannon_bearing_is_translation_invariant)
{
    const float tolerance = 0.00001f;
    SD1_CHECK_NEAR(CannonBearingRaw(15.0f, 20.0f, 5.0f, 10.0f), CannonBearingRaw(10.0f, 10.0f, 0.0f, 0.0f),
                   tolerance);
    SD1_CHECK_NEAR(CannonBearingRaw(-5.0f, 20.0f, 5.0f, 10.0f), CannonBearingRaw(-10.0f, 10.0f, 0.0f, 0.0f),
                   tolerance);
}

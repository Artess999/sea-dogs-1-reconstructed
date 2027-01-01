#include "test_framework.h"
#include "token_search.h"
#include "message_text.h"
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

SD1_TEST(message_text_copy_clamps_and_terminates)
{
    char buffer[8];

    SD1_CHECK_INT(CopyMessageText(buffer, sizeof(buffer), "abcdef", 3), 3);
    SD1_CHECK_STR(buffer, "abc");

    SD1_CHECK_INT(CopyMessageText(buffer, sizeof(buffer), "abcdefghij", 10), 7);
    SD1_CHECK_STR(buffer, "abcdefg");

    SD1_CHECK_INT(CopyMessageText(buffer, sizeof(buffer), "abcdefghij", -1), 0);
    SD1_CHECK_STR(buffer, "");

    memset(buffer, 'X', sizeof(buffer));
    char guard[16];
    memset(guard, 'G', sizeof(guard));
    char local[9];
    local[8] = 'Z';
    SD1_CHECK_INT(CopyMessageText(local, 8, "abcdefghij", 10), 7);
    SD1_CHECK_STR(local, "abcdefg");
    SD1_CHECK_INT((unsigned char)local[8], (unsigned char)'Z');
    (void)guard;
}

SD1_TEST(message_text_clamp_boundaries)
{
    SD1_CHECK_INT(ClampMessageTextLength(-100, 16), 0);
    SD1_CHECK_INT(ClampMessageTextLength(0, 16), 0);
    SD1_CHECK_INT(ClampMessageTextLength(15, 16), 15);
    SD1_CHECK_INT(ClampMessageTextLength(16, 16), 15);
    SD1_CHECK_INT(ClampMessageTextLength(100, 16), 15);
    SD1_CHECK_INT(ClampMessageTextLength(0, 1), 0);
    SD1_CHECK_INT(ClampMessageTextLength(5, 1), 0);
}

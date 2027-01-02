#include "test_framework.h"
#include "token_search.h"
#include "message_text.h"
#include "quest_record.h"
#include "parse_int_list.h"
#include "texture_capacity.h"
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

SD1_TEST(quest_record_string_reads_valid_nul_terminated_field)
{
    unsigned char record[32];
    memset(record, 0, sizeof(record));
    dword length = 6;
    memcpy(record, &length, sizeof(length));
    memcpy(record + sizeof(length), "Alice", 6);

    const unsigned char *cursor = record;
    const unsigned char *recordEnd = record + sizeof(length) + 6;
    char name[16];
    memset(name, 'X', sizeof(name));
    SD1_CHECK_INT(ReadQuestRecordString(cursor, recordEnd, name, sizeof(name)), 1);
    SD1_CHECK_STR(name, "Alice");
    SD1_CHECK(cursor == recordEnd);
}

SD1_TEST(quest_record_string_terminates_without_stored_nul)
{
    unsigned char record[16];
    dword length = 5;
    memcpy(record, &length, sizeof(length));
    memcpy(record + sizeof(length), "Bobby", 5);

    const unsigned char *cursor = record;
    const unsigned char *recordEnd = record + sizeof(length) + length;
    char name[8];
    memset(name, 'X', sizeof(name));
    SD1_CHECK_INT(ReadQuestRecordString(cursor, recordEnd, name, sizeof(name)), 1);
    SD1_CHECK_STR(name, "Bobby");
    SD1_CHECK_INT((unsigned char)name[5], 0);
    SD1_CHECK(cursor == recordEnd);
}

SD1_TEST(quest_record_string_rejects_oversized_length_without_writing)
{
    unsigned char record[16];
    dword length = 1000;
    memcpy(record, &length, sizeof(length));
    memcpy(record + sizeof(length), "Evil", 4);

    const unsigned char *cursor = record;
    const unsigned char *recordEnd = record + sizeof(record);
    char name[8];
    memset(name, 'X', sizeof(name));
    SD1_CHECK_INT(ReadQuestRecordString(cursor, recordEnd, name, sizeof(name)), 0);
    SD1_CHECK_INT((unsigned char)name[0], (unsigned char)'X');
    SD1_CHECK_INT((unsigned char)name[7], (unsigned char)'X');
}

SD1_TEST(quest_record_string_rejects_truncated_field_without_reading_past_end)
{
    unsigned char record[16];
    dword length = 10;
    memcpy(record, &length, sizeof(length));
    memcpy(record + sizeof(length), "Ab", 2);
    memset(record + sizeof(length) + 2, 'G', sizeof(record) - sizeof(length) - 2);

    const unsigned char *cursor = record;
    const unsigned char *recordEnd = record + sizeof(length) + 2;
    char name[8];
    memset(name, 'X', sizeof(name));
    SD1_CHECK_INT(ReadQuestRecordString(cursor, recordEnd, name, sizeof(name)), 0);
    SD1_CHECK_INT((unsigned char)name[0], (unsigned char)'X');

    cursor = record;
    dword truncated;
    SD1_CHECK_INT(ReadQuestRecordBytes(cursor, record + 2, &truncated, sizeof(truncated)), 0);
    SD1_CHECK(cursor == record);
}

SD1_TEST(quest_record_string_rejects_truncated_field_within_capacity)
{
    unsigned char record[16];
    dword length = 5;
    memcpy(record, &length, sizeof(length));
    memcpy(record + sizeof(length), "Ab", 2);
    memset(record + sizeof(length) + 2, 'G', sizeof(record) - sizeof(length) - 2);

    const unsigned char *cursor = record;
    const unsigned char *recordEnd = record + sizeof(length) + 2;
    char name[8];
    memset(name, 'X', sizeof(name));
    SD1_CHECK_INT(ReadQuestRecordString(cursor, recordEnd, name, sizeof(name)), 0);
    SD1_CHECK_INT((unsigned char)name[0], (unsigned char)'X');
    SD1_CHECK_INT((unsigned char)name[7], (unsigned char)'X');
}

SD1_TEST(parse_four_comma_integers_ignores_extra_values)
{
    int before = 111;
    int values[4] = {-1, -1, -1, -1};
    int after = 222;
    SD1_CHECK_INT(ParseFourCommaIntegers("10,20,30,40,50,60,70,80,90,100", &values[0], &values[1], &values[2],
                                         &values[3]),
                  4);
    SD1_CHECK_INT(values[0], 10);
    SD1_CHECK_INT(values[1], 20);
    SD1_CHECK_INT(values[2], 30);
    SD1_CHECK_INT(values[3], 40);
    SD1_CHECK_INT(before, 111);
    SD1_CHECK_INT(after, 222);

    values[0] = values[1] = values[2] = values[3] = -1;
    SD1_CHECK_INT(ParseFourCommaIntegers("7,8,9,10", &values[0], &values[1], &values[2], &values[3]), 4);
    SD1_CHECK_INT(values[0], 7);
    SD1_CHECK_INT(values[1], 8);
    SD1_CHECK_INT(values[2], 9);
    SD1_CHECK_INT(values[3], 10);
}

SD1_TEST(texture_mip_chain_capacity_sums_levels)
{
    SD1_CHECK_INT(ComputeTextureMipChainCapacity(256, 256, 6), 174720);
    SD1_CHECK_INT(ComputeTextureMipChainCapacity(4, 4, 2), 40);
    SD1_CHECK_INT(ComputeTextureMipChainCapacity(1, 1, 10), 2);
}

SD1_TEST(texture_mip_chain_capacity_rejects_zero_and_overflow)
{
    SD1_CHECK_INT(ComputeTextureMipChainCapacity(0, 256, 6), 0);
    SD1_CHECK_INT(ComputeTextureMipChainCapacity(256, 0, 6), 0);
    SD1_CHECK_INT(ComputeTextureMipChainCapacity(256, 256, 0), 0);
    SD1_CHECK_INT(ComputeTextureMipChainCapacity(65536, 65536, 1), 0);
    SD1_CHECK_INT(ComputeTextureMipChainCapacity(65536, 32768, 1), 0);
    SD1_CHECK_INT(ComputeTextureMipChainCapacity(65536, 32767, 2), 0);
}

#include "test_framework.h"
#include <stddef.h>
#include "SKIP_TIME/SKIP_TIME.h"

SD1_TEST(skip_time_world_layout_is_compact)
{
    SD1_CHECK_INT(sizeof(SKIP_TIME_WORLD_DATA), 0x341EC);
    SD1_CHECK_INT(sizeof(SKIP_TIME), 0x34448);

    SD1_CHECK_INT(offsetof(SKIP_TIME_WORLD_DATA, spriteRect), 0x340A8);
    SD1_CHECK_INT(offsetof(SKIP_TIME_WORLD_DATA, lastTick), 0x340B8);
    SD1_CHECK_INT(offsetof(SKIP_TIME_WORLD_DATA, tickDelta), 0x340D0);
    SD1_CHECK_INT(offsetof(SKIP_TIME_WORLD_DATA, faces), 0x340DC);
    SD1_CHECK_INT(offsetof(SKIP_TIME_WORLD_DATA, alpha), 0x3419C);
    SD1_CHECK_INT(offsetof(SKIP_TIME_WORLD_DATA, fadeTimer), 0x341B4);
    SD1_CHECK_INT(offsetof(SKIP_TIME_WORLD_DATA, unk_35568), 0x341B8);
    SD1_CHECK_INT(offsetof(SKIP_TIME_WORLD_DATA, screenWf), 0x341BC);
    SD1_CHECK_INT(offsetof(SKIP_TIME_WORLD_DATA, width3), 0x341C8);
    SD1_CHECK_INT(offsetof(SKIP_TIME_WORLD_DATA, navigatorId), 0x341D0);
    SD1_CHECK_INT(offsetof(SKIP_TIME_WORLD_DATA, selection), 0x341E8);

    SD1_CHECK_INT(offsetof(SKIP_TIME_WORLD_DATA, spriteRect) + sizeof(RECT),
                  offsetof(SKIP_TIME_WORLD_DATA, lastTick));
    SD1_CHECK_INT(offsetof(SKIP_TIME_WORLD_DATA, fadeTimer) + sizeof(float),
                  offsetof(SKIP_TIME_WORLD_DATA, unk_35568));
    SD1_CHECK_INT(offsetof(SKIP_TIME_WORLD_DATA, viewportTop) + sizeof(float),
                  offsetof(SKIP_TIME_WORLD_DATA, width3));
    SD1_CHECK_INT(offsetof(SKIP_TIME_WORLD_DATA, selection) + sizeof(dword), sizeof(SKIP_TIME_WORLD_DATA));
}

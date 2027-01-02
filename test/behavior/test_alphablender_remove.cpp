#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include "AlphaBlender.h"

static void fillRecordData(ALPHABLENDER_RECORD_DATA *records, int count)
{
    for (int i = 0; i < count; ++i)
    {
        memset(&records[i], 0, sizeof(records[i]));
        for (int vertex = 0; vertex < 3; ++vertex)
        {
            records[i].m_vertex[vertex].x = (float)(i * 10 + vertex);
            records[i].m_vertex[vertex].y = (float)(i * 10 + vertex + 1);
            records[i].m_vertex[vertex].z = (float)(i * 10 + vertex + 2);
        }
    }
}

SD1_TEST(alphablender_remove_reallocates_exact_record_count)
{
    ALPHABLENDER_ITEM item(7);
    ALPHABLENDER_RECORD_DATA data[4];
    fillRecordData(data, 4);
    SD1_CHECK_INT(item.AddFrom(data, 4, 9), 0);
    SD1_CHECK_INT(item.GetCount(), 4);
    SD1_CHECK(_msize(item.m_records) >= (size_t)(sizeof(ALPHABLENDER_RECORD) * 4));

    item.Remove(1);
    SD1_CHECK_INT(item.GetCount(), 3);
    SD1_CHECK_INT(item.m_records[0].m_vertex[0].x == 0.0f, 1);
    SD1_CHECK_INT(item.m_records[1].m_vertex[0].x == 20.0f, 1);
    SD1_CHECK_INT(item.m_records[2].m_vertex[0].x == 30.0f, 1);
    SD1_CHECK(_msize(item.m_records) >= (size_t)(sizeof(ALPHABLENDER_RECORD) * 3));
    SD1_CHECK(_msize(item.m_records) < (size_t)(sizeof(ALPHABLENDER_RECORD) * 3 * 2));

    item.Remove(2);
    item.Remove(0);
    item.Remove(0);
    SD1_CHECK_INT(item.GetCount(), 0);
    SD1_CHECK(item.m_records == 0);

    SD1_CHECK_INT(item.AddFrom(data, 2, 5), 0);
    SD1_CHECK_INT(item.GetCount(), 2);
    SD1_CHECK_INT(item.m_records[1].m_vertex[0].x == 10.0f, 1);
    item.Clear();
    SD1_CHECK_INT(item.GetCount(), 0);
}

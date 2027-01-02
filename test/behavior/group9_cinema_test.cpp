#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "CINEMA.h"

class Group9CinemaApi : public FakeVapi
{
public:
    int m_slots[8];
    int m_count;
    int m_removed[8];
    int m_removeCount;

    Group9CinemaApi()
    {
        memset(m_slots, 0xFF, sizeof(m_slots));
        memset(m_removed, 0xFF, sizeof(m_removed));
        m_slots[0] = 1;
        m_slots[1] = 2;
        m_count = 2;
        m_removeCount = 0;
    }

    virtual void *GetCoreInterface(long) { return this; }
    virtual long GetCameraCount() { return m_count; }
    virtual long GetCameraSlotByIndex(long index)
    {
        if (index < 0 || index >= m_count)
            return -1;
        return m_slots[index];
    }
    virtual long RemoveCamera(dword slot)
    {
        for (int i = 0; i < m_count; ++i)
        {
            if (m_slots[i] == (int)slot)
            {
                for (int j = i; j < m_count - 1; ++j)
                    m_slots[j] = m_slots[j + 1];
                --m_count;
                if (m_removeCount < 8)
                    m_removed[m_removeCount++] = (int)slot;
                return 1;
            }
        }
        return 0;
    }
};

SD1_TEST(group9_cinema_init_removes_all_camera_slots)
{
    Group9CinemaApi api;
    CINEMA *cinema = new CINEMA;
    SD1_CHECK_INT(cinema->Init(&api), 1);
    SD1_CHECK_INT(api.m_count, 0);
    SD1_CHECK_INT(api.m_removeCount, 2);
    if (api.m_removeCount == 2)
    {
        SD1_CHECK_INT(api.m_removed[0], 1);
        SD1_CHECK_INT(api.m_removed[1], 2);
    }
    delete cinema;
}

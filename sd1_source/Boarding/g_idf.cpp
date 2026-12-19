#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Boarding.h"

CBOARDING_IDF::CBOARDING_IDF()
{
    m_recordCount = 0;
    m_hFile = 0;
    m_header2 = 0;
    m_offsets = 0;
    m_keys = 0;
    m_currentRecord = (dword)-1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

CBOARDING_IDF::~CBOARDING_IDF()
{
    Close();
}

BOOL CBOARDING_IDF::Open(const char * filename)
{
    m_hFile = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, NULL,
                          OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (m_hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!ReadHeader())
        return 0;
    if (!LoadIndex())
        return 0;
    strcpy(m_filename, filename);
    m_currentRecord = (dword)-1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
}

BOOL CBOARDING_IDF::ReadHeader()
{
    if (!m_hFile)
        return 0;
    DWORD bytesRead;
    SetFilePointer(m_hFile, 0, NULL, FILE_BEGIN);
    ReadFile(m_hFile, &m_header0, 12, &bytesRead, NULL);
    return 1;
}

void CBOARDING_IDF::Close()
{
    if (m_hFile)
        CloseHandle(m_hFile);
    if (m_offsets)
        free(m_offsets);
    if (m_keys)
        free(m_keys);
    m_offsets = 0;
    m_keys = 0;
    m_hFile = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}

BOOL CBOARDING_IDF::LoadIndex()
{
    if (m_offsets)
        free(m_offsets);
    if (m_keys)
        free(m_keys);

    m_offsets = (dword *)malloc(4 * m_recordCount);
    if (!m_offsets)
        return 0;
    m_keys = (dword *)malloc(4 * m_recordCount);
    if (!m_keys)
        return 0;

    SetFilePointer(m_hFile, 12, NULL, FILE_BEGIN);
    dword pos = 12;
    for (int i = 0; i < m_recordCount; ++i)
    {
        m_offsets[i] = pos;
        LoadRecord(i);
        m_keys[i] = m_fields[0].unk_00;
        pos += 4 + 132 * m_fieldCount;
        SetFilePointer(m_hFile, pos, NULL, FILE_BEGIN);
    }
    return 1;
}

BOOL CBOARDING_IDF::LoadRecord(int index)
{
    if (!m_hFile)
        return 0;
    if (index >= m_recordCount)
        return 0;
    if (!m_offsets)
        return 0;

    if (m_cacheEnabled)
    {
        for (int i = 0; i < m_cacheCount; ++i)
        {
            if ((int)m_cacheIds[i] == index)
            {
                m_fieldCount = m_cache[i].fieldCount;
                memcpy(m_fields, m_cache[i].fields, 132 * m_fieldCount);
                return 1;
            }
        }
    }

    SetFilePointer(m_hFile, m_offsets[index], NULL, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_fieldCount, 4, &bytesRead, NULL))
        return 0;
    if (m_fieldCount > 32)
        m_fieldCount = 32;
    if (!ReadFile(m_hFile, m_fields, 132 * m_fieldCount, &bytesRead, NULL))
        return 0;

    m_currentRecord = (dword)index;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, 132 * m_fieldCount);
        m_cacheIds[m_cacheNext] = (dword)index;
        if (m_cacheCount < 32)
            ++m_cacheCount;
        ++m_cacheNext;
        if (m_cacheNext >= 32)
            m_cacheNext = 0;
    }
    return 1;
}

const char * CBOARDING_IDF::FindField(int record, const char * fieldName)
{
    if (record >= m_recordCount)
        return 0;
    if (record < 0)
        return 0;

    LoadRecord(record);
    for (dword i = 0; i < m_fieldCount; ++i)
    {
        if (_strcmpi(fieldName, m_fields[i].name) == 0)
        {
            m_lastFieldIndex = (int)i;
            return m_fields[i].value;
        }
    }
    return 0;
}

const char * CBOARDING_IDF::NextField(int record, const char * fieldName)
{
    if (record >= m_recordCount)
        return 0;

    LoadRecord(record);
    for (dword i = m_lastFieldIndex + 1; i < m_fieldCount; ++i)
    {
        if (_strcmpi(fieldName, m_fields[i].name) == 0)
        {
            m_lastFieldIndex = (int)i;
            return m_fields[i].value;
        }
    }
    return 0;
}

int CBOARDING_IDF::FindName(const char * name)
{
    if (!m_keys)
        return -1;
    int hash = BoardingStrHash(name);
    for (int i = 0; i < m_recordCount; ++i)
    {
        if ((int)m_keys[i] == hash)
            return i;
    }
    return -1;
}

// ---------------------------------------------------------------------------
// CBOARDING_HOOK
// ---------------------------------------------------------------------------

CBOARDING_HOOK::CBOARDING_HOOK(BRD_ENTITY * entity, BRD_API * api,
                               BRD_SERVICE * service)
{
    m_entity = entity;
    m_api = api;
    m_service = service;
}

CBOARDING_HOOK::~CBOARDING_HOOK()
{
}

void CBOARDING_HOOK::v0(float value)
{
    m_service->s23((dword)m_entity->m_10, value);
    m_entity->m_E4 = 100.0f;
}

void CBOARDING_HOOK::v1(float a, float b, float c)
{
    m_entity->m_140 = a;
    m_entity->m_144 = b;
    m_entity->m_148 = c;
}

void CBOARDING_HOOK::v2(float a, float b, float c)
{
    m_entity->m_14C = a;
    m_entity->m_150 = b;
    m_entity->m_154 = c;
}

void CBOARDING_HOOK::ToggleSwords(int side)
{
    int count = m_service->s20((dword)m_entity->m_10);
    for (int i = 0; i < count; ++i)
    {
        dword a = 0;
        dword b = 0;
        BRD_ATTACH_ITEM * item = (BRD_ATTACH_ITEM *)m_service->s21(
            &a, &b, (dword)m_entity->m_10, i);
        if (item)
        {
            dword tag = item->tag;
            if (side)
            {
                if (tag == 0x31626173)
                    item->flags |= 2;
                if (tag == 0x32626173)
                    item->flags &= ~2u;
            }
            else
            {
                if (tag == 0x31626173)
                    item->flags &= ~2u;
                if (tag == 0x32626173)
                    item->flags |= 2;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// CBOARDING_CAMERA
// ---------------------------------------------------------------------------

CBOARDING_CAMERA::CBOARDING_CAMERA(BRD_ORBIT * target)
{
    m_target = target;
    m_sens = 1.29999995f;
    target->extra = 0.0f;
    m_locked = 0;
}

CBOARDING_CAMERA::~CBOARDING_CAMERA()
{
}

void CBOARDING_CAMERA::SetAngles(float a, float b)
{
    BRD_ORBIT * t = m_target;
    t->angle1 = a;
    t->angle2 = b;
    t->extra = 0.0f;
    float v = t->angle1;
    m_dy = 0.0f;
    m_dx = 0.0f;
    if (v < 0.1f)
        t->angle1 = 0.1f;
    if (t->angle1 > 0.600000024f)
        t->angle1 = 0.600000024f;
    UpdateOrbit();
}

void CBOARDING_CAMERA::AddDelta(float dx, float dy)
{
    if (!m_locked)
    {
        m_dy = m_dy + dy * 0.100000001f;
        m_dx = m_dx + dx * 0.00999999978f;
    }
    else
    {
        m_dy = dy * 0.0599999987f;
        m_dx = dx * 0.0599999987f;
    }
}

void CBOARDING_CAMERA::UpdateOrbit()
{
    if (m_locked)
        return;
    BRD_ORBIT * t = m_target;
    t->x = -(float)sin(t->angle2) * (float)cos(t->angle1) * m_sens;
    t->y = (float)sin(t->angle1) * m_sens + 0.2f;
    t->z = (float)cos(t->angle2) * (float)cos(t->angle1) * m_sens *
           -0.800000012f;
}

void CBOARDING_CAMERA::Update(float delta)
{
    if (m_dy != 0.0f || m_dx != 0.0f)
    {
        BRD_ORBIT * t = m_target;
        t->angle1 = delta * m_dy + t->angle1;
        t->angle2 = delta * m_dx + t->angle2;
        if (!m_locked)
        {
            if (t->angle1 < 0.1f)
                t->angle1 = 0.1f;
            if (t->angle1 > 0.600000024f)
                t->angle1 = 0.600000024f;
            if (t->angle2 > 6.28318548f)
                t->angle2 = t->angle2 - 6.28318548f;
            if (t->angle2 < -6.28318548f)
                t->angle2 = t->angle2 + 6.28318548f;
        }
        UpdateOrbit();
        float v5 = m_dy * 0.5f;
        m_dy = v5;
        float v12 = m_dx * 0.800000012f;
        m_dx = v12;
        if (fabs(v5) < 9.99999975e-05f)
            m_dy = 0.0f;
        if (fabs(v12) < 9.99999975e-05f)
            m_dx = 0.0f;
    }

    if (m_locked)
    {
        m_dy = 0.0f;
        m_dx = 0.0f;
        if (GetAsyncKeyState(1) < 0)
        {
            BRD_ORBIT * t = m_target;
            float v13 = t->angle1;
            float c2 = (float)cos(t->angle2);
            t->x = (float)sin(t->angle2) * (float)cos(v13) * 0.1f + t->x;
            t->y = -(float)sin(v13) * 0.1f + t->y;
            t->z = (float)cos(v13) * c2 * 0.1f + t->z;
        }
        if (GetAsyncKeyState(2) < 0)
        {
            BRD_ORBIT * t = m_target;
            float v14 = t->angle1;
            float c2 = (float)cos(t->angle2);
            t->x = t->x - (float)sin(t->angle2) * (float)cos(v14) * 0.1f;
            t->y = t->y - -(float)sin(v14) * 0.1f;
            t->z = t->z - (float)cos(v14) * c2 * 0.1f;
        }
    }
}

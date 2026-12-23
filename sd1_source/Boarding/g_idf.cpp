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
    unk_000C = 0;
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

BOOL CBOARDING_IDF::Open(const char *filename)
{
    m_hFile = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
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
    return ReadFile(m_hFile, &unk_0004, 12, &bytesRead, NULL);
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
        m_keys[i] = m_fields[0].id;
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

const char *CBOARDING_IDF::FindField(int record, const char *fieldName)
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

const char *CBOARDING_IDF::NextField(int record, const char *fieldName)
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

#pragma optimize("s", on)
int CBOARDING_IDF::FindName(const char *name)
{
    if (!m_keys)
        return -1;
    int hash = BoardingStrHash(name);
    for (int i = 0; i < m_recordCount; ++i)
    {
        if (hash == (int)m_keys[i])
            return i;
    }
    return -1;
}

#pragma optimize("t", on)

// ---------------------------------------------------------------------------
// CBOARDING_HOOK
// ---------------------------------------------------------------------------

CBOARDING_HOOK::CBOARDING_HOOK(BRD_ENTITY *entity, VAPI *api, SERVICE *service)
{
    m_entity = entity;
    m_api = api;
    m_service = service;
}

CBOARDING_HOOK::~CBOARDING_HOOK()
{
}

void CBOARDING_HOOK::SetAnimationPosition(float position)
{
    m_service->ComputeAnimation((dword)m_entity->m_handle, position);
    m_entity->unk_E4 = 100.0f;
}

void CBOARDING_HOOK::SetPosition(float x, float y, float z)
{
    m_entity->m_posX = x;
    m_entity->m_posY = y;
    m_entity->m_posZ = z;
}

void CBOARDING_HOOK::SetRotation(float x, float y, float z)
{
    m_entity->m_rotX = x;
    m_entity->m_rotY = y;
    m_entity->m_rotZ = z;
}

void CBOARDING_HOOK::ToggleSwords(char side)
{
    int count = (int)m_service->GetFrameCount((dword)m_entity->m_handle);
    for (int i = 0; i < count; ++i)
    {
        dword outDataA = 0;
        dword outDataB = 0;
        BRD_ATTACH_ITEM *item =
            (BRD_ATTACH_ITEM *)m_service->GetTrack((dword)&outDataA, (dword)&outDataB, (dword)m_entity->m_handle, i);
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

CBOARDING_CAMERA::CBOARDING_CAMERA(BRD_ORBIT *target)
{
    m_target = target;
    m_sensitivity = 1.29999995f;
    target->unk_14 = 0.0f;
    m_locked = 0;
}

CBOARDING_CAMERA::~CBOARDING_CAMERA()
{
}

void CBOARDING_CAMERA::SetAngles(float elevation, float yaw)
{
    BRD_ORBIT *target = m_target;
    target->elevation = elevation;
    target->yaw = yaw;
    target->unk_14 = 0.0f;
    float elevationValue = target->elevation;
    m_elevationDelta = 0.0f;
    m_yawDelta = 0.0f;
    if (elevationValue < 0.1f)
        target->elevation = 0.1f;
    if (target->elevation > 0.600000024f)
        target->elevation = 0.600000024f;
    UpdateOrbit();
}

void CBOARDING_CAMERA::AddDelta(float dx, float dy)
{
    if (!m_locked)
    {
        m_elevationDelta = m_elevationDelta + dy * 0.100000001f;
        m_yawDelta = m_yawDelta + dx * 0.00999999978f;
    }
    else
    {
        m_elevationDelta = dy * 0.0599999987f;
        m_yawDelta = dx * 0.0599999987f;
    }
}

void CBOARDING_CAMERA::UpdateOrbit()
{
    if (m_locked)
        return;
    BRD_ORBIT *target = m_target;
    target->x = -(float)sin(target->yaw) * (float)cos(target->elevation) * m_sensitivity;
    target->y = (float)sin(target->elevation) * m_sensitivity + 0.2f;
    target->z = (float)cos(target->yaw) * (float)cos(target->elevation) * m_sensitivity * -0.800000012f;
}

void CBOARDING_CAMERA::Update(float delta)
{
    if (m_elevationDelta != 0.0f || m_yawDelta != 0.0f)
    {
        BRD_ORBIT *target = m_target;
        target->elevation = delta * m_elevationDelta + target->elevation;
        target->yaw = delta * m_yawDelta + target->yaw;
        if (!m_locked)
        {
            if (target->elevation < 0.1f)
                target->elevation = 0.1f;
            if (target->elevation > 0.600000024f)
                target->elevation = 0.600000024f;
            if (target->yaw > 6.28318548f)
                target->yaw = target->yaw - 6.28318548f;
            if (target->yaw < -6.28318548f)
                target->yaw = target->yaw + 6.28318548f;
        }
        UpdateOrbit();
        float elevationDelta = m_elevationDelta * 0.5f;
        m_elevationDelta = elevationDelta;
        float yawDelta = m_yawDelta * 0.800000012f;
        m_yawDelta = yawDelta;
        if (fabs(elevationDelta) < 9.99999975e-05f)
            m_elevationDelta = 0.0f;
        if (fabs(yawDelta) < 9.99999975e-05f)
            m_yawDelta = 0.0f;
    }

    if (m_locked)
    {
        m_elevationDelta = 0.0f;
        m_yawDelta = 0.0f;
        if (GetAsyncKeyState(1) < 0)
        {
            BRD_ORBIT *target = m_target;
            float elevationAngle = target->elevation;
            float yawCos = (float)cos(target->yaw);
            target->x = (float)sin(target->yaw) * (float)cos(elevationAngle) * 0.1f + target->x;
            target->y = -(float)sin(elevationAngle) * 0.1f + target->y;
            target->z = (float)cos(elevationAngle) * yawCos * 0.1f + target->z;
        }
        if (GetAsyncKeyState(2) < 0)
        {
            BRD_ORBIT *target = m_target;
            float elevationAngle = target->elevation;
            float yawCos = (float)cos(target->yaw);
            target->x = target->x - (float)sin(target->yaw) * (float)cos(elevationAngle) * 0.1f;
            target->y = target->y - -(float)sin(elevationAngle) * 0.1f;
            target->z = target->z - (float)cos(elevationAngle) * yawCos * 0.1f;
        }
    }
}

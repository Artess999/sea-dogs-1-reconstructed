#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Boarding.h"

IDF::IDF()
{
    m_recordCount = 0;
    m_hFile = 0;
    m_header2 = 0;
    m_offsets = 0;
    m_keys = 0;
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

IDF::~IDF()
{
    Close();
}

BOOL IDF::Open(const char *filename)
{
    m_hFile = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (m_hFile == INVALID_HANDLE_VALUE)
    {
        m_hFile = 0;
        return 0;
    }
    if (!ReadHeader())
    {
        Close();
        return 0;
    }
    if (!LoadIndex())
    {
        Close();
        return 0;
    }
    strncpy(m_filename, filename, sizeof(m_filename) - 1);
    m_filename[sizeof(m_filename) - 1] = 0;
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
}

BOOL IDF::ReadHeader()
{
    if (!m_hFile)
        return 0;
    DWORD bytesRead;
    SetFilePointer(m_hFile, 0, NULL, FILE_BEGIN);
    return ReadFile(m_hFile, &m_header0, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), &bytesRead,
                    NULL);
}

void IDF::Close()
{
    if (m_hFile && m_hFile != INVALID_HANDLE_VALUE)
    {
        CloseHandle(m_hFile);
    }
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

BOOL IDF::LoadIndex()
{
    if (m_offsets)
    {
        free(m_offsets);
        m_offsets = 0;
    }
    if (m_keys)
    {
        free(m_keys);
        m_keys = 0;
    }

    m_offsets = (dword *)malloc(sizeof(dword) * m_recordCount);
    if (!m_offsets)
        return 0;
    m_keys = (dword *)malloc(sizeof(dword) * m_recordCount);
    if (!m_keys)
    {
        free(m_offsets);
        m_offsets = 0;
        return 0;
    }

    SetFilePointer(m_hFile, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), NULL, FILE_BEGIN);
    dword pos = sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2);
    for (int i = 0; i < m_recordCount; ++i)
    {
        m_offsets[i] = pos;
        LoadRecord(i);
        m_keys[i] = m_fields[0].id;
        pos += sizeof(dword) + sizeof(IDF_FIELD) * m_fieldCount;
        SetFilePointer(m_hFile, pos, NULL, FILE_BEGIN);
    }
    return 1;
}

BOOL IDF::LoadRecord(int recordIndex)
{
    if (!m_hFile)
        return 0;
    if (recordIndex >= m_recordCount || recordIndex < 0)
    {
        return 0;
    }
    if (!m_offsets)
        return 0;

    if (m_cacheEnabled)
    {
        for (int i = 0; i < m_cacheCount; ++i)
        {
            if (m_cacheIds[i] == recordIndex)
            {
                m_fieldCount = m_cache[i].fieldCount;
                memcpy(m_fields, m_cache[i].fields, sizeof(IDF_FIELD) * m_fieldCount);
                m_currentRecord = recordIndex;
                return 1;
            }
        }
    }

    SetFilePointer(m_hFile, m_offsets[recordIndex], NULL, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_fieldCount, sizeof(m_fieldCount), &bytesRead, NULL))
        return 0;
    if (m_fieldCount > (int)(IDF_FIELD_COUNT))
        m_fieldCount = (int)(IDF_FIELD_COUNT);
    if (!ReadFile(m_hFile, m_fields, sizeof(IDF_FIELD) * m_fieldCount, &bytesRead, NULL))
        return 0;

    m_currentRecord = recordIndex;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, sizeof(IDF_FIELD) * m_fieldCount);
        m_cacheIds[m_cacheNext] = recordIndex;
        if (m_cacheCount < (int)(IDF_CACHE_ENTRY_COUNT))
            ++m_cacheCount;
        ++m_cacheNext;
        if (m_cacheNext >= (int)(IDF_CACHE_ENTRY_COUNT))
            m_cacheNext = 0;
    }
    return 1;
}

const char *IDF::FindField(int record, const char *fieldName)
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

const char *IDF::NextField(int record, const char *fieldName)
{
    if (record >= m_recordCount || record < 0)
    {
        return 0;
    }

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


int IDF::FindName(const char *name)
{
    if (!m_keys)
        return IDF_INVALID_RECORD;
    int hash = BoardingStrHash(name);
    for (int i = 0; i < m_recordCount; ++i)
    {
        if (hash == (int)m_keys[i])
            return i;
    }
    return IDF_INVALID_RECORD;
}


CBOARDING_HOOK::CBOARDING_HOOK(GAME_ENTITY *entity, VAPI *api, SERVICE *service)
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
    m_entity->m_pos.x = x;
    m_entity->m_pos.y = y;
    m_entity->m_pos.z = z;
}

void CBOARDING_HOOK::SetRotation(float x, float y, float z)
{
    m_entity->m_dir.x = x;
    m_entity->m_dir.y = y;
    m_entity->m_dir.z = z;
}

enum GeometryGroupNameTag
{
    GEOMETRY_GROUP_NAME_SAB1 = 0x31626173,
    GEOMETRY_GROUP_NAME_SAB2 = 0x32626173
};

void CBOARDING_HOOK::ToggleSwords(char side)
{
    dword vertexData;
    dword triangleData;
    int count = (int)m_service->GetFrameCount((dword)m_entity->m_handle);
    for (int i = 0; i < count; ++i)
    {
        GeometryGroup *item = (GeometryGroup *)m_service->GetTrack((dword)&vertexData, (dword)&triangleData,
                                                                   (dword)m_entity->m_handle, i);
        if (item)
        {
            if (side)
            {
                if (item->NameTag() == GEOMETRY_GROUP_NAME_SAB1)
                    item->m_flags |= 2;
                if (item->NameTag() == GEOMETRY_GROUP_NAME_SAB2)
                    item->m_flags &= ~2u;
            }
            else
            {
                if (item->NameTag() == GEOMETRY_GROUP_NAME_SAB1)
                    item->m_flags &= ~2u;
                if (item->NameTag() == GEOMETRY_GROUP_NAME_SAB2)
                    item->m_flags |= 2;
            }
        }
    }
}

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
    m_yawDelta = 0.0f;
    m_target->elevation = elevation;
    m_target->yaw = yaw;
    m_target->unk_14 = 0.0f;
    m_elevationDelta = 0.0f;
    if (m_target->elevation < 0.1f)
        m_target->elevation = 0.1f;
    if (m_target->elevation > 0.600000024f)
        m_target->elevation = 0.600000024f;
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
    m_target->x = -(float)sin(m_target->yaw) * (float)cos(m_target->elevation) * m_sensitivity;
    m_target->y = (float)sin(m_target->elevation) * m_sensitivity + 0.2f;
    m_target->z = (float)cos(m_target->yaw) * (float)cos(m_target->elevation) * m_sensitivity * -0.800000012f;
}

void CBOARDING_CAMERA::Update(float delta)
{
    if (m_elevationDelta != 0.0f || m_yawDelta != 0.0f)
    {
        m_target->elevation = delta * m_elevationDelta + m_target->elevation;
        m_target->yaw = delta * m_yawDelta + m_target->yaw;
        if (!m_locked)
        {
            if (m_target->elevation < 0.1f)
                m_target->elevation = 0.1f;
            if (m_target->elevation > 0.600000024f)
                m_target->elevation = 0.600000024f;
            if (m_target->yaw > 6.28318548f)
                m_target->yaw = m_target->yaw - 6.28318548f;
            if (m_target->yaw < -6.28318548f)
                m_target->yaw = m_target->yaw + 6.28318548f;
        }
        UpdateOrbit();
        float elevationDelta = m_elevationDelta * 0.5f;
        m_elevationDelta = elevationDelta;
        float yawDelta = m_yawDelta * 0.800000012f;
        m_yawDelta = yawDelta;
        if ((float)fabs(elevationDelta) < 9.99999975e-05f)
            m_elevationDelta = 0.0f;
        if ((float)fabs(yawDelta) < 9.99999975e-05f)
            m_yawDelta = 0.0f;
    }

    if (m_locked)
    {
        m_elevationDelta = 0.0f;
        m_yawDelta = 0.0f;
        if (GetAsyncKeyState(VK_LBUTTON) < 0)
        {
            float elevationAngle = m_target->elevation;
            float elevationZ = m_target->elevation;
            float yawCos = (float)cos(m_target->yaw);
            m_target->x = (float)sin(m_target->yaw) * (float)cos(m_target->elevation) * 0.1f + m_target->x;
            m_target->y = (-(float)sin(elevationAngle)) * 0.1f + m_target->y;
            m_target->z = (float)cos(elevationZ) * yawCos * 0.1f + m_target->z;
        }
        if (GetAsyncKeyState(VK_RBUTTON) < 0)
        {
            float elevationAngle = m_target->elevation;
            float elevationZ = m_target->elevation;
            float yawCos = (float)cos(m_target->yaw);
            m_target->x = m_target->x - (float)sin(m_target->yaw) * (float)cos(m_target->elevation) * 0.1f;
            m_target->y = m_target->y - (-(float)sin(elevationAngle)) * 0.1f;
            m_target->z = m_target->z - (float)cos(elevationZ) * yawCos * 0.1f;
        }
    }
}

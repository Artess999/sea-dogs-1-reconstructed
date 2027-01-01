#ifndef _G05_GEOM_VALIDATION_H_
#define _G05_GEOM_VALIDATION_H_

#include "g05_geom_types.h"

#define ENGINE_GEOM_TEXTURE_TABLE_CAPACITY 1024

__inline bool IsValidGeomFileHeader(const ENGINE_GEOM_FILEHDR &header, dword fileSize)
{
    if (header.m_textureCount < 0 || header.m_textureCount > ENGINE_GEOM_TEXTURE_TABLE_CAPACITY)
    {
        return false;
    }
    if (header.m_materialCount <= 0 || (dword)header.m_materialCount > fileSize / sizeof(GeometryGroupMaterial))
    {
        return false;
    }
    if (header.m_lodCount <= 0 || header.m_lodCount > ENGINE_GEOM_LOD_COUNT)
    {
        return false;
    }
    if (header.m_bspOffset < 0)
    {
        return false;
    }
    return true;
}

__inline bool IsValidGeomSubRecordCount(int subRecordCount, dword fileSize)
{
    return subRecordCount >= 0 && (dword)subRecordCount <= fileSize / sizeof(ENGINE_GEOM_SUBRECORD);
}

#endif

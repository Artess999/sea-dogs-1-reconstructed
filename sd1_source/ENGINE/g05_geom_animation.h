#ifndef _G05_GEOM_ANIMATION_H_
#define _G05_GEOM_ANIMATION_H_

#include <math.h>
#include "g05_geom_types.h"

__inline void NormalizeAngles(ENGINE_GEOM_ANIMATION_KEY *animationKey)
{
    float scaled0 = animationKey->m_rot.x * 0.15915493667125702f;
    animationKey->m_rot.x = animationKey->m_rot.x - (float)floor(scaled0) * 6.2831854820251465f;
    float scaled1 = animationKey->m_rot.y * 0.15915493667125702f;
    animationKey->m_rot.y = animationKey->m_rot.y - (float)floor(scaled1) * 6.2831854820251465f;
    float scaled2 = animationKey->m_rot.z * 0.15915493667125702f;
    animationKey->m_rot.z = animationKey->m_rot.z - (float)floor(scaled2) * 6.2831854820251465f;
}

__inline void NormalizeGeometryRecordAnimationKeys(ENGINE_GEOM_RECORD &record)
{
    for (int lodIndex = 0; lodIndex < record.m_lodCount; ++lodIndex)
    {
        ENGINE_GEOM_LOD *lod = record.m_lods[lodIndex];
        if (!lod || (int)lod->m_maxAnimationKeyCount <= 0)
        {
            continue;
        }
        for (int submeshIndex = 0; submeshIndex < (int)lod->m_submeshCount; ++submeshIndex)
        {
            ENGINE_GEOM_SUBMESH *mesh = lod->m_submeshes[submeshIndex];
            if (!mesh)
            {
                continue;
            }
            word *indicesPtr = GeomIndexWordsAfterVertices(mesh, mesh->m_vertexCount);
            ENGINE_GEOM_ANIMATION_KEY *keys = GeomAnimationKeysAfterIndices(indicesPtr, (int)mesh->m_indexCount);
            for (dword keyIndex = 0; keyIndex < mesh->m_animationKeyCount; ++keyIndex)
            {
                NormalizeAngles(&keys[keyIndex]);
            }
        }
    }
}

#endif

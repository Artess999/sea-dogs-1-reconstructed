#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "NAVIGATOR.h"
#include "cvector.h"
#include "face.h"
#include "texture_capacity.h"

struct MAP_FILE_HEADER
{
    int size;
    int width;
    int height;
    int levels;
    float scale;
};
#include "NAVIGATOR_data.h"
#include "ship_entity.h"

static const double NAV_TWO_PI = 6.283185307179586;
static const double NAV_HALF_PI = 1.5707963267948966;
static const double NAV_3HALF_PI = 4.71238898038469;
static const double NAV_PI = 3.141592653589793;

enum
{
    NAVIGATOR_EVENT_BUFFER_BYTES = 2048,
    NAVIGATOR_COMBAT_LIST_CAPACITY = 128
};

static double NavNormalizeAngle(double angle)
{
    if (angle >= 6.283185307179586)
        angle -= TruncToDouble(2 * (__int64)(angle * 0.15915494309189535)) * 3.141592653589793;
    if (angle < 0.0)
        angle =
            TruncToDouble(-2 * (__int64)(angle * 0.15915494309189535)) * 3.141592653589793 + angle + 6.283185307179586;
    return angle;
}

void NAVIGATOR::UpdateCompass()
{
    if (!m_ui.m_filterEnemies)
        return;

    m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_renderService->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_renderService->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);

    D3D_TLVERTEX tri[16];
    for (int i = 0; i < 3; ++i)
    {
        tri[i].color = 0x00FFFFFF;
        tri[i].color2 = 0xFF000000;
        tri[i].rhw = 0.5f;
        tri[i].z = 0.0f;
        tri[i].u = 0.0f;
        tri[i].v = 0.0f;
    }

    float centerX = (float)m_map.m_compassCenterX;
    float centerY = (float)m_map.m_compassCenterY;
    float angle = m_ui.m_compassAngle - 1.0471976f;
    float nextAngle;
    float endX = (float)(cos(angle + 0.034906585f) * 63.0 + centerX);
    float endY = (float)(sin(angle + 0.034906585f) * 63.0 + centerY);
    int shadeStep = 0;
    do
    {
        double nextAngleDouble = angle + 0.034906585f;
        nextAngle = nextAngleDouble;
        float oldX = endX;
        float oldY = endY;
        endX = (float)(cos(nextAngleDouble) * 63.0 + centerX);
        endY = (float)(sin(nextAngle) * 63.0 + centerY);
        int shade = shadeStep / 30;
        int argbColor = ((shade | (shade << 8)) << 8) | shade;
        tri[0].x = centerX;
        tri[1].x = oldX;
        tri[0].y = centerY;
        tri[1].y = oldY;
        tri[0].color = argbColor;
        tri[1].color = argbColor;
        tri[2].color = argbColor;
        tri[2].x = endX;
        tri[2].y = endY;
        m_renderService->DrawProjectedTriangles((dword)tri, (dword)m_map.m_whiteTexture);
        angle = nextAngle;
        shadeStep += 255;
    } while (shadeStep < 7650);

    float compassAngle = m_ui.m_compassAngle + 0.10471976f;
    if (compassAngle >= 6.283185307179586)
        compassAngle -= TruncToDouble(2 * (__int64)(compassAngle * 0.15915494309189535)) * 3.141592653589793;
    if (compassAngle < 0.0f)
        compassAngle = compassAngle
                       + TruncToDouble(-2 * (__int64)(compassAngle * 0.15915494309189535)) * 3.141592653589793
                       + 6.283185307179586;
    int currentId = m_map.m_currentId;
    m_ui.m_compassAngle = (float)compassAngle;
    SHIP *ent = (SHIP *)m_api->GetEntity(currentId);
    if (ent)
    {
        float shipScreenX = ent->m_matrix.m[12];
        float shipScreenZ = ent->m_matrix.m[14];
        float shipAngle = ent->m_value[4];
        int targetIndex = 0;
        if (m_map.m_targetCount > 0)
        {
            do
            {
                NAV_TARGET_RECORD *target = &m_map.m_targets[targetIndex];
                SHIP *ship = (SHIP *)m_api->GetEntity((dword)target->id);
                if (ship)
                {
                    float targetScreenX = ship->m_matrix.m[12];
                    float bearingAngle;
                    if (targetScreenX - shipScreenX == 0.0f)
                    {
                        bearingAngle = 0.0;
                    }
                    else
                    {
                        float ratio = (ship->m_matrix.m[14] - shipScreenZ) / (targetScreenX - shipScreenX);
                        if (targetScreenX > shipScreenX)
                            bearingAngle = 1.5707963267948966 - atan(ratio);
                        else
                            bearingAngle = 4.71238898038469 - atan(ratio);
                    }
                    float worldBearing = bearingAngle - 3.141592653589793;
                    if (worldBearing >= 6.283185307179586)
                        worldBearing -=
                            TruncToDouble(2 * (__int64)(worldBearing * 0.15915494309189535)) * 3.141592653589793;
                    if (worldBearing < 0.0f)
                        worldBearing =
                            worldBearing
                            + TruncToDouble(-2 * (__int64)(worldBearing * 0.15915494309189535)) * 3.141592653589793
                            + 6.283185307179586;
                    float relativeBearing = worldBearing - shipAngle + 1.5707963267948966;
                    if (relativeBearing >= 6.283185307179586)
                        relativeBearing -=
                            TruncToDouble(2 * (__int64)(relativeBearing * 0.15915494309189535)) * 3.141592653589793;
                    if (relativeBearing < 0.0f)
                        relativeBearing =
                            relativeBearing
                            + TruncToDouble(-2 * (__int64)(relativeBearing * 0.15915494309189535)) * 3.141592653589793
                            + 6.283185307179586;
                    if (fabs(relativeBearing - (double)m_ui.m_compassAngle) < 0.05000000074505806
                        && m_map.m_targets[targetIndex].m_alpha < 0.2f)
                    {
                        m_map.m_targets[targetIndex].m_alpha = 1.0f;
                        m_soundService->PlaySoundByName("target2", 0, 0);
                    }
                }
                ++targetIndex;
            } while (targetIndex < m_map.m_targetCount);
        }
    }
    m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
}

int NAVIGATOR::LoadMap()
{
    DWORD bytesRead;
    int shipFilter[2];
    int hitResult[3];
    CVECTOR dir;
    strcpy(m_world.m_mapPath, "RESOURCE\\DGLMAPS\\");
    strcat(m_world.m_mapPath, m_world.m_mapName);
    strcat(m_world.m_mapPath, ".dlm");

    if (!_strcmpi(m_world.m_mapName, "ocean"))
    {
        HANDLE file =
            CreateFileA(m_world.m_mapPath, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
        if (file != INVALID_HANDLE_VALUE)
        {
            ReadFile(file, &m_world.m_mapGrid[0][0], sizeof(m_world.m_mapGrid), &bytesRead, 0);
            CloseHandle(file);
        }
        else
        {
            memset(&m_world.m_mapGrid[0][0], 0, sizeof(m_world.m_mapGrid));
            HANDLE out = CreateFileA(m_world.m_mapPath, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS,
                                     FILE_ATTRIBUTE_NORMAL, 0);
            if (out != INVALID_HANDLE_VALUE)
            {
                WriteFile(out, &m_world.m_mapGrid[0][0], sizeof(m_world.m_mapGrid), &bytesRead, 0);
                CloseHandle(out);
            }
        }
    }
    else
    {
        SHIP *entity = (SHIP *)m_api->GetEntity((dword)m_world.m_islandEntityId);
        if (!entity)
            return 0;

        float radius = entity->m_boundsB.x > entity->m_boundsB.z ? entity->m_boundsB.x : entity->m_boundsB.z;
        m_world.m_worldScale = (radius + radius) * 0.0041666669f;
        HANDLE file =
            CreateFileA(m_world.m_mapPath, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
        if (file != INVALID_HANDLE_VALUE)
        {
            ReadFile(file, &m_world.m_mapGrid[0][0], sizeof(m_world.m_mapGrid), &bytesRead, 0);
            CloseHandle(file);
        }
        else
        {
            float halfScale = m_world.m_worldScale * 0.5;
            shipFilter[0] = entity->m_serviceId;
            shipFilter[1] = -1;
            memset(hitResult, 0, sizeof(hitResult));
            dir.x = halfScale;
            dir.z = halfScale;
            dir.y = entity->m_boundsB.y * 0.07692308f;
            int hitCount;
            for (int y = 0; y < (int)(NAVIGATOR_MAP_GRID_SIZE); ++y)
            {
                float fy = (float)y;
                for (int x = 0; x < (int)(NAVIGATOR_MAP_GRID_SIZE); ++x)
                {
                    m_world.m_mapGrid[y][x] = 0;
                    for (int heightSample = 13; heightSample > -13; --heightSample)
                    {
                        float mapOffset =
                            (m_world.m_worldScale - m_world.m_worldScale * (float)((int)(NAVIGATOR_MAP_GRID_SIZE)))
                            * 0.5;
                        CVECTOR pos;
                        pos.x = (float)x * m_world.m_worldScale + mapOffset;
                        pos.z = fy * m_world.m_worldScale + mapOffset;
                        pos.y = (float)heightSample * dir.y + entity->m_boundsA.y;
                        if (heightSample == -12)
                            pos.y = entity->m_boundsA.y - dir.y * 12.0f + 0.05;
                        if (m_renderService->QueryCollision((dword)&pos, (dword)hitResult, (dword)&dir,
                                                            (dword)&hitCount, 4, (dword)shipFilter))
                        {
                            m_world.m_mapGrid[y][x] = (byte)(heightSample + 17);
                            break;
                        }
                    }
                }
            }
            HANDLE out = CreateFileA(m_world.m_mapPath, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS,
                                     FILE_ATTRIBUTE_NORMAL, 0);
            if (out != INVALID_HANDLE_VALUE)
            {
                WriteFile(out, &m_world.m_mapGrid[0][0], sizeof(m_world.m_mapGrid), &bytesRead, 0);
                CloseHandle(out);
            }
        }
    }
    BuildMapData();
    BuildMapMask();
    return 1;
}

int NAVIGATOR::BuildMapData()
{
    strcpy(m_world.m_mapPath, "RESOURCE\\DGLMAPS\\");
    strcat(m_world.m_mapPath, m_world.m_mapName);
    strcat(m_world.m_mapPath, ".dlt");

    HANDLE exist =
        CreateFileA(m_world.m_mapPath, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (exist != INVALID_HANDLE_VALUE)
    {
        CloseHandle(exist);
        return 1;
    }
    HANDLE file =
        CreateFileA(m_world.m_mapPath, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
        return 0;

    MAP_FILE_HEADER hdr;

    hdr.width = (int)(NAVIGATOR_MAP_GRID_SIZE);
    hdr.height = (int)(NAVIGATOR_MAP_GRID_SIZE);
    hdr.levels = 6;
    hdr.scale = m_world.m_worldScale;

    int sum = 0;
    int part = 0x10000;
    for (int n = 6; n > 0; --n)
    {
        sum += part;
        part /= 4;
    }
    hdr.size = 2 * sum;

    int texId = (int)m_api2d->LoadSprite("land.tga");
    unsigned short *texData = (unsigned short *)m_api2d->LockSprite((dword)texId);
    unsigned short *mem = (unsigned short *)malloc(hdr.size);
    if (!mem)
    {
        if (texData)
        {
            m_api2d->UnlockSprite((dword)texId, texData);
            m_api2d->ReleaseSprite((dword)texId);
        }
        CloseHandle(file);
        return 0;
    }
    int i;
    if (texData)
    {
        for (int row = 0; row < (int)(NAVIGATOR_MAP_GRID_SIZE); ++row)
        {
            for (i = 0; i < (int)(NAVIGATOR_MAP_GRID_SIZE); ++i)
            {
                unsigned short value = m_world.m_mapGrid[(int)(NAVIGATOR_MAP_GRID_SIZE)-1 - row][i];
                unsigned short texel = texData[row * (int)(NAVIGATOR_MAP_GRID_SIZE) + i];
                mem[row * (int)(NAVIGATOR_MAP_GRID_SIZE) + i] = (unsigned short)((
                    (value * (texel & 0x1F) / 31)
                    | (32 * (((value * (texel >> 11) / 31) << 6) | (value * ((texel >> 5) & 0x3F) / 31)))));
                if (!mem[row * (int)(NAVIGATOR_MAP_GRID_SIZE) + i])
                    mem[row * (int)(NAVIGATOR_MAP_GRID_SIZE) + i] = 8;
                if (row <= 3 || row >= 253 || i <= 2 || i >= 253)
                    mem[row * (int)(NAVIGATOR_MAP_GRID_SIZE) + i] = 8;
            }
        }
    }
    else
    {
        for (int row = 0; row < (int)(NAVIGATOR_MAP_GRID_SIZE); ++row)
        {
            for (i = 0; i < (int)(NAVIGATOR_MAP_GRID_SIZE); ++i)
            {
                unsigned short gridColor = m_world.m_mapGrid[(int)(NAVIGATOR_MAP_GRID_SIZE)-1 - row][i];
                unsigned short colorWord = (unsigned short)(gridColor | (32 * (gridColor | (gridColor << 6))));
                mem[row * (int)(NAVIGATOR_MAP_GRID_SIZE) + i] = colorWord;
                if (!colorWord)
                    mem[row * (int)(NAVIGATOR_MAP_GRID_SIZE) + i] = 8;
                if (row == 0 || row == (NAVIGATOR_MAP_GRID_SIZE - 1) || i == 0 || i == (NAVIGATOR_MAP_GRID_SIZE - 1))
                    mem[row * (int)(NAVIGATOR_MAP_GRID_SIZE) + i] = 8;
            }
        }
    }

    ReduceMip(mem);

    int width = hdr.width;
    int height = hdr.height;
    int dstOff = 0;
    int srcOff = 0;
    for (i = 0; i < hdr.levels - 1; ++i)
    {
        dstOff += width * height;
        width /= NAVIGATOR_MIP_DECIMATE_FACTOR;
        height /= NAVIGATOR_MIP_DECIMATE_FACTOR;
        if (height > 0)
        {
            unsigned short *dest = mem + dstOff;
            unsigned short *srcTop = mem + srcOff;
            unsigned short *srcBot = mem + srcOff + width * NAVIGATOR_MIP_DECIMATE_FACTOR;
            for (int row = 0; row < height; ++row)
            {
                if (width > 0)
                {
                    unsigned short *top = srcTop;
                    for (int col = 0; col < width; ++col)
                    {
                        int topLeft = top[0];
                        int topRight = top[1];
                        int bottomLeft = srcBot[col * NAVIGATOR_MIP_DECIMATE_FACTOR];
                        int bottomRight = srcBot[col * NAVIGATOR_MIP_DECIMATE_FACTOR + 1];
                        dest[col] = (unsigned short)(((((topLeft & 0x7E0) + (topRight & 0x7E0) + (bottomLeft & 0x7E0)
                                                        + (bottomRight & 0x7E0))
                                                       >> 2)
                                                      & 0x7E0)
                                                     + ((((topLeft & 0xF800) + (topRight & 0xF800)
                                                          + (bottomLeft & 0xF800) + (bottomRight & 0xF800))
                                                         >> 2)
                                                        & 0xF800)
                                                     + ((((topLeft & 0x1F) + (topRight & 0x1F) + (bottomLeft & 0x1F)
                                                          + (bottomRight & 0x1F))
                                                         >> 2)
                                                        & 0x1F));
                        top += NAVIGATOR_MIP_DECIMATE_FACTOR;
                    }
                }
                srcBot += width * NAVIGATOR_MIP_DECIMATE_FACTOR * NAVIGATOR_MIP_DECIMATE_FACTOR;
                dest += width;
                srcTop += width * NAVIGATOR_MIP_DECIMATE_FACTOR * NAVIGATOR_MIP_DECIMATE_FACTOR;
            }
        }
        srcOff += width * NAVIGATOR_MIP_DECIMATE_FACTOR * NAVIGATOR_MIP_DECIMATE_FACTOR * height;
    }

    DWORD written;
    WriteFile(file, &hdr, sizeof(hdr), &written, 0);
    WriteFile(file, mem, hdr.size, &written, 0);
    CloseHandle(file);
    if (texData)
    {
        m_api2d->UnlockSprite((dword)texId, texData);
        m_api2d->ReleaseSprite((dword)texId);
    }
    free(mem);
    return 1;
}

void NAVIGATOR::SelectAmmo(char *name)
{
    if (!m_ui.m_currentShip)
        return;
    m_ui.m_ammoCounts[NAV_AMMO_CANNONBALLS] = m_ui.m_currentShip->GetItemCount(g_ammoItemNameCannonballs);
    m_ui.m_ammoCounts[NAV_AMMO_GRAPES] = m_ui.m_currentShip->GetItemCount(g_ammoItemNameGrapes);
    m_ui.m_ammoCounts[NAV_AMMO_KNIPPELS] = m_ui.m_currentShip->GetItemCount(g_ammoItemNameKnippels);
    m_ui.m_ammoCounts[NAV_AMMO_BOMBS] = m_ui.m_currentShip->GetItemCount(g_ammoItemNameBombs);

    int index = 0;
    while (index < NAVIGATOR_AMMO_TYPE_COUNT && _strcmpi(name, g_ammoItemNames[index]))
        ++index;
    if (index >= NAVIGATOR_AMMO_TYPE_COUNT)
        return;
    if (m_map.m_selectedAmmo != index && m_ui.m_ammoCounts[index] > 0)
    {
        m_map.m_selectedAmmo = index;
        m_api->Send_Message(MSG_CANNON_SET_AMMO, (dword)m_ui.m_selectedAmmoType, 0, "s", (dword)strlen(name) + 1, name);
        strcpy(m_ui.m_currentShip->m_ship.m_ammoName, g_ammoItemNames[m_map.m_selectedAmmo]);
        IDF idf;
        if (idf.Open("resource\\worlds\\goods.idf"))
        {
            int rec = idf.FindRecord("name", name);
            const char *rangeModifier = rec >= 0 ? idf.FindField(rec, "firerange_modificator") : 0;
            g_fireRangeModifier = rangeModifier ? (float)strtod(rangeModifier, 0) : 1.0f;
            idf.Close();
        }
    }
}

int NAVIGATOR::InitMapTexture(char *)
{
    strcpy(m_world.m_mapPath, "RESOURCE\\DGLMAPS\\");
    strcat(m_world.m_mapPath, m_world.m_mapName);
    strcat(m_world.m_mapPath, ".dlt");

    HANDLE file =
        CreateFileA(m_world.m_mapPath, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
        return 0;

    m_map.m_mapTextureId = INVALID_TEXTURE;
    m_renderService->LoadTexture((dword) "t256x256.tf", (dword)&m_map.m_mapTextureId);
    if (m_map.m_mapTextureId < 0)
    {
        CloseHandle(file);
        return 0;
    }

    int textureWidth;
    int textureHeight;
    int textureMipCount;
    void *textureBuffer = (void *)m_renderService->GetTextureInfo(
        (dword)m_map.m_mapTextureId,
        (dword)&textureWidth,
        (dword)&textureHeight,
        (dword)&textureMipCount);
    if (!textureBuffer)
    {
        CloseHandle(file);
        m_renderService->TextureSlotUnused((dword)m_map.m_mapTextureId);
        return 0;
    }

    DWORD bytesRead;
    MAP_FILE_HEADER header;
    if (!ReadFile(file, &header, sizeof(header), &bytesRead, 0) || bytesRead != sizeof(header) || header.size <= 0
        || header.width <= 0 || header.height <= 0 || header.levels <= 0 || header.scale <= 0.0f
        || (reinterpret_cast<const dword &>(header.scale) & 0x7F800000) == 0x7F800000)
    {
        CloseHandle(file);
        m_renderService->TextureSlotUnused((dword)m_map.m_mapTextureId);
        return 0;
    }
    if (textureWidth <= 0 || textureHeight <= 0 || textureMipCount <= 0)
    {
        CloseHandle(file);
        m_renderService->TextureSlotUnused((dword)m_map.m_mapTextureId);
        return 0;
    }
    dword pixelCapacity =
        ComputeTextureMipChainCapacity((dword)textureWidth, (dword)textureHeight, (dword)textureMipCount);
    if (pixelCapacity == 0 || (dword)header.size > pixelCapacity)
    {
        CloseHandle(file);
        m_renderService->TextureSlotUnused((dword)m_map.m_mapTextureId);
        return 0;
    }
    if (!ReadFile(file, textureBuffer, (DWORD)header.size, &bytesRead, 0) || bytesRead != (DWORD)header.size)
    {
        CloseHandle(file);
        m_renderService->TextureSlotUnused((dword)m_map.m_mapTextureId);
        return 0;
    }
    CloseHandle(file);
    m_map.m_mapFileData = header.size;
    m_map.m_gridWidth = header.width;
    m_map.m_gridHeight = header.height;
    m_map.m_gridStride = header.levels;
    m_map.m_worldToMapScale = header.scale;
    m_map.m_worldToMapScaleY =
        m_map.m_viewBase.right / (m_map.m_worldToMapScale * (float)((int)(NAVIGATOR_MAP_GRID_SIZE)));
    m_renderService->TextureSlotUnused((dword)m_map.m_mapTextureId);
    m_renderService->BindTextureSlot((dword)m_map.m_compassFanTexture, (dword)m_map.m_mapTextureId);
    return 1;
}

int NAVIGATOR::AddTarget(int id)
{
    if (!m_api->GetEntity((dword)id))
        return 0;
    int targetCount = m_map.m_targetCount;
    if (targetCount >= (int)(NAVIGATOR_TARGET_CAPACITY))
        return 0;
    int searchIndex = 0;
    for (; searchIndex < targetCount; ++searchIndex)
    {
        if (m_map.m_targets[searchIndex].id == id)
            return 1;
    }
    m_map.m_targets[targetCount].id = id;
    m_map.m_targets[targetCount].color = -1;
    m_map.m_targets[searchIndex].m_highlightTimer = 0;
    m_map.m_targets[searchIndex].m_visibilityTimer = 0;
    m_map.m_targets[searchIndex].m_highlightEnabled = 0;
    m_map.m_targets[searchIndex].m_highlightApplied = 0;
    m_map.m_targets[searchIndex].m_cooldownTimer = 0;
    ++m_map.m_targetCount;
    return 1;
}

int NAVIGATOR::RemoveTarget(int id)
{
    int targetCount = m_map.m_targetCount;
    if (targetCount <= 0)
        return 0;
    bool linkCleared = false;
    for (int i = 0; i < targetCount && !linkCleared; ++i)
    {
        for (int j = 0; j < (int)(NAVIGATOR_TARGET_LINK_COUNT); ++j)
        {
            if (m_map.m_targets[i].links[j] == id)
            {
                m_map.m_targets[i].links[j] = 0;
                linkCleared = true;
                break;
            }
        }
    }
    targetCount = m_map.m_targetCount;
    for (int found = 0; found < targetCount; ++found)
    {
        if (id == m_map.m_targets[found].id)
        {
            int last = targetCount - 1;
            memcpy(&m_map.m_targets[found], &m_map.m_targets[last], sizeof(NAV_TARGET_RECORD));
            if (found == last)
                m_map.m_targets[found].id = -1;
            --m_map.m_targetCount;
            return 1;
        }
    }
    return 0;
}

int NAVIGATOR::BuildMapMask()
{
    byte *cell = &m_world.m_mapGrid[0][0];
    for (int y = 0; y < (int)(NAVIGATOR_MAP_GRID_SIZE); ++y)
    {
        for (int x = 0; x < (int)(NAVIGATOR_MAP_GRID_SIZE); ++x)
        {
            if (*cell)
                *cell = 0xFE;
            ++cell;
        }
    }
    int result = 0;
    for (int i = 1; i < 254; ++i)
    {
        NAV_POINT point;
        result = m_map.Offscreen(254, &point.x);
        if (!result)
            break;
        const int &startX = point.x - 1;
        m_map.BuildPath(startX, point.y, point);
        m_map.MarkPath(255);
        m_map.AtTarget(i, 255, 254);
        result = m_map.MarkPath(0);
    }
    return result;
}

void NAVIGATOR::UpdateTargets(int delta)
{
    int targetIndex = -1;
    if (!_strcmpi(m_world.m_mapName, "ocean"))
        return;

    for (int index = 0; index < m_map.m_targetCount; ++index)
    {
        if (m_map.m_targets[index].id == m_map.m_currentId)
        {
            targetIndex = index;
        }
        if (!m_ui.m_filterEnemies && m_map.m_targets[index].id != m_map.m_currentId)
        {
            SHIP *ship = (SHIP *)m_api->GetEntity((dword)m_map.m_targets[index].id);
            if (ship && !(ship->m_categoryFlags & 0x48))
            {
                m_map.m_targets[index].m_visibilityTimer += delta;
                if (m_map.m_targets[index].m_visibilityTimer >= 4000)
                {
                    m_map.m_targets[index].m_visibilityTimer = 4000;
                }
                m_map.m_targets[index].m_highlightTimer += delta;
                if (m_map.m_targets[index].m_highlightTimer >= 4000)
                {
                    m_map.m_targets[index].m_highlightTimer = 4000;
                    if (m_map.m_targets[index].m_highlightEnabled)
                    {
                        m_api->SetChainField((dword)m_map.m_targets[index].id, 2, 4096, 1);
                    }
                    m_map.m_targets[index].m_highlightEnabled = 1;
                    m_map.m_targets[index].m_highlightApplied = 1;
                }
            }
        }
    }

    SHIP *cur = (SHIP *)m_api->GetEntity((dword)m_map.m_currentId);
    if (!cur)
        return;

    if (targetIndex >= 0)
    {
        if (m_map.m_targets[targetIndex].m_highlightEnabled || m_ui.m_filterEnemies)
        {
            m_api->SetChainField((dword)m_map.m_targets[targetIndex].id, 2, -4097, 2);
        }
        m_map.m_targets[targetIndex].m_highlightEnabled = 0;
    }
    int i = 0;
    if (m_map.m_targetCount > 0)
    {
        do
        {
            if (targetIndex != i)
            {
                SHIP *ship = (SHIP *)m_api->GetEntity((dword)m_map.m_targets[i].id);
                if (ship)
                {
                    if (ship->m_categoryFlags & 8)
                    {
                        m_map.m_targets[i].m_visibilityTimer = 0;
                    }
                    else
                    {
                        int currentMapX = (int)(cur->m_matrix.m[12] / m_map.m_worldToMapScale);
                        int out[5];
                        out[4] = (int)(cur->m_matrix.m[14] / m_map.m_worldToMapScale);
                        out[1] = (int)(ship->m_matrix.m[12] / m_map.m_worldToMapScale);
                        int shipMapY = (int)(ship->m_matrix.m[14] / m_map.m_worldToMapScale);
                        if (!m_map.CheckPoint(currentMapX, out[4], out[1], shipMapY, 32, 24, out))
                        {
                            if (m_map.m_targets[i].m_highlightEnabled)
                                m_api->SetChainField((dword)m_map.m_targets[i].id, 2, -4097, 2);
                            m_map.m_targets[i].m_highlightEnabled = 0;
                            m_map.m_targets[i].m_highlightApplied = 0;
                            m_map.m_targets[i].m_highlightTimer = 0;
                        }
                        if (out[0])
                            m_map.m_targets[i].m_visibilityTimer = 0;
                    }
                }
            }
            ++i;
        } while (i < m_map.m_targetCount);
    }
    return;
}

int NAVIGATOR::CanTarget(int id)
{
    if (id < 0)
        return 0;
    if (!m_ui.m_currentShip)
        return 0;
    SHIP *ship = (SHIP *)m_api->GetEntity((dword)id);
    if (!ship)
        return 0;
    PLAYER *sd = ((PLAYER *)ship->m_owner);
    if (!sd || IsFriendlyTarget(id))
        return 0;
    dword cat = sd->m_profile.m_isPlayer;
    if (cat != PLAYER_KIND_AI && cat != PLAYER_KIND_NPC && cat != PLAYER_KIND_HUMAN)
        return 0;
    int nation = sd->m_profile.m_nation;
    int ownNation;
    int specialNation =
        (nation == NATION_PIRATE || (ownNation = m_ui.m_currentShip->m_profile.m_nation) == NATION_PIRATE);
    if (!specialNation && nation == ownNation)
        return 0;
    if ((byte)sd->m_state & 2)
    {
        dword *marqueStates = m_ui.m_currentShip->m_pointers.m_pMarqueStates;
        if (specialNation || !marqueStates || marqueStates[nation] == MARQUE_HOSTILE)
            return 1;
    }
    return 0;
}

int NAVIGATOR::IsFriendlyTarget(int id)
{
    if (id < 0)
        return 0;
    if (!m_ui.m_currentShip)
        return 0;
    SHIP *ship = (SHIP *)m_api->GetEntity((dword)id);
    if (!ship)
        return 0;
    PLAYER *sd = ((PLAYER *)ship->m_owner);
    if (!sd)
        return 0;
    if (sd == m_ui.m_currentShip)
        return 1;
    for (int i = 1; i < (int)(PLAYER_CHILD_CAPACITY); ++i)
    {
        if (sd == m_ui.m_currentShip->m_children[i])
            return 1;
        if (!m_ui.m_currentShip->m_children[i])
            return 0;
    }
    return 0;
}

int NAVIGATOR::DrawMap()
{
    D3D_TLVERTEX quad[6];
    NAV_QUAD_RECT quadRect;
    memset(&quadRect, 0, sizeof(quadRect));
    int ids[NAVIGATOR_RENDER_STATE_COUNT] = {23, 27, 18, 17};
    int modes[NAVIGATOR_RENDER_STATE_COUNT] = {8, 1, 6, 6};
    int results[NAVIGATOR_RENDER_STATE_COUNT];
    int saved[NAVIGATOR_RENDER_STATE_COUNT];
    for (int i = 0; i < (int)(NAVIGATOR_RENDER_STATE_COUNT); ++i)
    {
        results[i] = (int)m_renderService->GetRenderState((dword)ids[i], (dword)&saved[i]);
        m_renderService->SetRenderState((dword)ids[i], (dword)modes[i]);
    }
    m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_renderService->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_renderService->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);

    float refScreenX = 0.0f;
    float refScreenZ = 0.0f;
    float refAngle = 0.0f;
    float cosOverZoom;
    float sinOverZoom;
    float extentYMin;
    float extentYMax;
    float scaleXExtent;
    float quadHalfHeight;
    float quadScale;
    float compassCenterX;
    float quadHalfWidth;
    float clipLeft;
    float compassCenterX2;
    float compassCenterY2;
    float heightOffset2;
    float clipRight;
    float compassCenterX3;
    float halfWidthOffset;
    float compassCenterY3;
    float markerDx;
    float markerDz;
    float markerDistanceScale;
    float radius;
    float markerCenterX;
    float markerCenterY;
    float markerCos;
    float markerSin;
    double mapScaleX;
    double mapScaleXNorm;

    if (m_map.m_currentIndex >= 0)
    {
        SHIP *ship = (SHIP *)m_api->GetEntity((dword)m_map.m_targets[m_map.m_currentIndex].id);
        if (ship)
        {
            refScreenX = ship->m_matrix.m[12];
            refScreenZ = ship->m_matrix.m[14];
            refAngle = ship->m_value[4] + 3.141592653589793;
            cosOverZoom = cos(refAngle) / m_ui.m_zoom;
            sinOverZoom = sin(refAngle) / m_ui.m_zoom;

            float clampedScaleY = ship->m_value[5];
            double absScaleY = fabs(clampedScaleY);
            if (absScaleY > 0.7853981633974483)
                clampedScaleY = clampedScaleY * 0.7853981633974483 / absScaleY;
            extentYMin = (float)(0.7853981633974483 - clampedScaleY);
            extentYMax = (float)(clampedScaleY + 0.7853981633974483);

            float clampedScaleX = ship->m_value[3];
            double absScaleX = fabs(clampedScaleX);
            if (absScaleX > 0.7853981633974483)
                clampedScaleX = clampedScaleX * 0.7853981633974483 / absScaleX;
            scaleXExtent = (float)(clampedScaleX + 0.7853981633974483);

            mapScaleX = m_map.m_mapScaleFactor * 0.69006699f;
            quadScale = m_ui.m_uiScale / m_ui.m_zoom * 1.2732395447351628;
            quadHalfHeight = m_map.m_mapScaleFactor * 0.30292219f / m_world.m_worldScale;
            double compassCenterY = (double)m_map.m_compassCenterY;
            mapScaleXNorm = mapScaleX / m_world.m_worldScale;
            double scaledHeight = quadScale * quadHalfHeight;
            quadHalfWidth = quadScale * mapScaleXNorm;
            compassCenterX = (float)m_map.m_compassCenterX;
            quadRect.left = compassCenterX - quadHalfWidth * extentYMin;
            quadRect.right = compassCenterX - (quadScale * extentYMin + quadScale * extentYMin);
            clipLeft = compassCenterX - 64.0f + 7.0f;
            quadHalfHeight = (float)scaledHeight;
            double heightOffset = scaledHeight * extentYMin;
            quadRect.bottom = (float)(compassCenterY - heightOffset);
            quadRect.top = (float)(heightOffset + compassCenterY);
            NAV_QUAD_UV quadUV = {0.0f, 1.0f, 1.0f, 0.0f};
            BuildQuadU(quadRect, quadUV, quad, clipLeft);
            m_renderService->DrawProjectedTriangles((dword)quad, (dword)g_babaTopTexture);
            m_renderService->DrawProjectedTriangles((dword)&quad[3], (dword)g_babaTopTexture);

            compassCenterX2 = (float)m_map.m_compassCenterX;
            quadRect.left = quadHalfWidth * extentYMax + compassCenterX2;
            quadRect.right = quadScale * extentYMax + quadScale * extentYMax + compassCenterX2;
            compassCenterY2 = (float)m_map.m_compassCenterY;
            heightOffset2 = quadHalfHeight * extentYMax;
            quadRect.bottom = compassCenterY2 - heightOffset2;
            quadRect.top = heightOffset2 + compassCenterY2;
            clipRight = compassCenterX2 + 64.0f - 7.0f;
            BuildQuadU2(quadRect, quadUV, quad, clipRight);
            m_renderService->DrawProjectedTriangles((dword)quad, (dword)g_babaTopTexture);
            m_renderService->DrawProjectedTriangles((dword)&quad[3], (dword)g_babaTopTexture);

            compassCenterX3 = (float)m_map.m_compassCenterX;
            halfWidthOffset = quadHalfHeight * scaleXExtent;
            quadRect.left = compassCenterX3 - halfWidthOffset;
            quadRect.right = halfWidthOffset + compassCenterX3;
            compassCenterY3 = (float)m_map.m_compassCenterY;
            quadRect.bottom = quadScale * scaleXExtent * 4.0f + compassCenterY3;
            quadRect.top = quadHalfWidth * scaleXExtent + compassCenterY3;
            BuildQuadRot(quadRect, quadUV, quad, (int)(compassCenterY3 + 64.0f - 7.0f));
            m_renderService->DrawProjectedTriangles((dword)quad, (dword)g_babaBottomTexture);
            m_renderService->DrawProjectedTriangles((dword)&quad[3], (dword)g_babaBottomTexture);
        }
    }

    int targetIndex = 0;
    if (m_map.m_targetCount > 0)
    {
        do
        {
            NAV_TARGET_RECORD *target = &m_map.m_targets[targetIndex];
            if (!m_map.m_trackTargets || target->m_visibilityTimer < 4000)
            {
                SHIP *ship = (SHIP *)m_api->GetEntity((dword)target->id);
                if (!ship)
                {
                    RemoveTarget(target->id);
                    m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
                }
                else
                {
                    float markerY;
                    double markerX = ship->m_matrix.m[12];
                    if (m_map.m_showCompass)
                    {
                        markerDx = -(markerX - refScreenX);
                        markerDz = ship->m_matrix.m[14] - refScreenZ;
                        markerDistanceScale = m_map.m_worldToMapScale * 2.02f;
                        markerX = (markerDz * sinOverZoom + markerDx * cosOverZoom) / markerDistanceScale;
                        markerY = (markerDx * sinOverZoom - markerDz * cosOverZoom) / markerDistanceScale;
                    }
                    else
                    {
                        markerY = ship->m_matrix.m[14];
                    }
                    radius = m_map.m_compassRadius * 0.94f;
                    if (radius * radius >= markerY * markerY + markerX * markerX)
                    {
                        markerCenterX = m_map.m_compassCenterX + markerX;
                        markerCenterY = m_map.m_compassCenterY - markerY;
                        NAV_QUAD_BASE markerRect = {m_map.m_viewVelX, m_map.m_viewVelY, m_map.m_viewVelZ,
                                                    m_map.m_viewVelW};
                        if (target->id != m_map.m_fortId)
                        {
                            markerRect.width *= 7.5f;
                            markerRect.height *= 4.5f;
                        }
                        else
                        {
                            markerRect.width *= 3.0f;
                            markerRect.height *= 3.0f;
                        }
                        markerCos = (float)cos(targetIndex == m_map.m_currentIndex
                                                   ? 0.0
                                                   : (double)refAngle + 3.141592653589793 - ship->m_value[4]);
                        markerSin = (float)sin(targetIndex == m_map.m_currentIndex
                                                   ? 0.0
                                                   : (double)refAngle + 3.141592653589793 - ship->m_value[4]);
                        BuildRotatedQuad(markerRect, markerCenterX, markerCenterY, markerCos, markerSin, quad);
                        SHIP *markerEntity = (SHIP *)m_api->GetEntity((dword)target->id);
                        if (!markerEntity)
                        {
                            target->color = 0;
                        }
                        else
                        {
                            PLAYER *sd = ((PLAYER *)markerEntity->m_owner);
                            if (!sd)
                            {
                                target->color = m_map.m_selectTexture;
                            }
                            else
                            {
                                int cls = (int)sd->m_profile.m_nation;
                                target->color = cls;
                                if (cls >= m_map.m_classCount)
                                    target->color = m_map.m_selectTexture;
                                else
                                    target->color = m_map.m_classTextures[cls];
                            }
                        }
                        m_map.m_targetMarkerTexture = target->color;
                        if (ship->m_categoryFlags & 8)
                            m_map.m_targetMarkerTexture = m_map.m_objectLandTexture;
                        if (m_ui.m_filterEnemies)
                        {
                            int alphaByte = (int)(target->m_alpha * 255.0f);
                            int argbColor = ((alphaByte | (alphaByte << 8)) << 8) | alphaByte;
                            for (int k = 0; k < 5; ++k)
                                quad[k].color = (dword)argbColor;
                        }
                        m_renderService->DrawProjectedTriangles((dword)quad, (dword)m_map.m_targetMarkerTexture);
                        m_renderService->DrawProjectedTriangles((dword)&quad[2], (dword)m_map.m_targetMarkerTexture);
                    }
                }
            }
            ++targetIndex;
        } while (targetIndex < m_map.m_targetCount);
    }

    if (m_map.m_coordinator)
    {
        float coordinatorHeading = m_map.m_coordinator->GetFloat(1);
        double windDeltaAngle = refAngle - coordinatorHeading + 3.141592653589793;
        float cornerSignX[NAVIGATOR_COMPASS_CORNER_COUNT];
        cornerSignX[0] = -1.0f;
        cornerSignX[1] = 1.0f;
        cornerSignX[2] = 1.0f;
        cornerSignX[3] = -1.0f;
        float cornerSignY[NAVIGATOR_COMPASS_CORNER_COUNT];
        cornerSignY[0] = -1.0f;
        cornerSignY[1] = -1.0f;
        cornerSignY[2] = 1.0f;
        cornerSignY[3] = 1.0f;
        float cosWind = (float)cos(windDeltaAngle);
        float sinWind = (float)sin(windDeltaAngle);
        for (int k = 0; k < (int)(NAVIGATOR_COMPASS_CORNER_COUNT); ++k)
        {
            float cornerX = cornerSignX[k] * 0.0635;
            float cornerY = cornerSignY[k] * 0.0635;
            float rotatedY = cornerY * cosWind - cornerX * sinWind;
            m_map.m_compassVerts[k].x =
                (float)((cornerY * sinWind + cornerX * cosWind) * 800.0f + m_map.m_compassCenterX);
            m_map.m_compassVerts[k].y = (float)(rotatedY * 800.0f + m_map.m_compassCenterY);
        }
        memcpy(&m_map.m_compassVerts[4], &m_map.m_compassVerts[0], sizeof(D3D_TLVERTEX));
        m_renderService->DrawProjectedTriangles((dword)&m_map.m_compassVerts[0], (dword)m_map.m_windTexture);
        m_renderService->DrawProjectedTriangles((dword)&m_map.m_compassVerts[2], (dword)m_map.m_windTexture);
    }

    for (int j = 0; j < (int)(NAVIGATOR_RENDER_STATE_COUNT); ++j)
    {
        if (!results[j])
            m_renderService->SetRenderState((dword)ids[j], (dword)saved[j]);
    }
    m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 0;
}

int NAVIGATOR::SendTargetEvent(NAV_EVENT_PACKET *eventPacket, int, int)
{
    struct NAV_EVENT_BUFFER
    {
        MESSAGE m_message;
        dword m_words[(NAVIGATOR_EVENT_BUFFER_BYTES - sizeof(MESSAGE)) / sizeof(dword)];
    };

    int id = (int)m_api->FindEntityByName("plane", 0);
    if (id > 0)
    {
        MESSAGE_HEAD header = eventPacket->m_message.head;
        NAV_EVENT_BUFFER packet;
        dword size = header.id;
        memcpy(&packet, eventPacket, size);
        if (m_ui.m_showFriendlyNames)
        {
            for (int i = 0; i < m_map.m_targetCount; ++i)
            {
                NAV_TARGET_RECORD *target = &m_map.m_targets[i];
                if (IsFriendlyTarget(target->id) && m_ui.m_showFriendlyNames && target->id != m_map.m_currentId)
                {
                    SHIP *ship = (SHIP *)m_api->GetEntity((dword)id);
                    packet.m_message.head.source = (dword)target->id;
                    if (ship)
                        ship->ProcessMessage((LPBYTE)&packet.m_message);
                }
            }
        }
        else if (m_map.m_selectedTargetId >= 0)
        {
            SHIP *ship = (SHIP *)m_api->GetEntity((dword)id);
            packet.m_message.head.source = (dword)m_map.m_selectedTargetId;
            if (ship)
                return (int)ship->ProcessMessage((LPBYTE)&packet.m_message);
        }
    }
    return 0;
}

static bool NavIsBadFloat(const float *value)
{
    return (reinterpret_cast<const dword &>(*value) & 0x7F800000) == 0x7F800000;
}

CVECTOR *NAVIGATOR::FindNearbyPoint(CVECTOR *out, int id, CVECTOR *locate)
{
    CVECTOR origin = *locate;
    int ids[10];
    ids[0] = (int)m_api->FindEntityByName("island", 0);
    ids[1] = (int)m_api->FindEntityByName("fort", 0);
    ids[2] = -1;
    if (ids[0] >= 0)
        m_renderService->UpdateEntityTransform((dword)ids[0]);
    if (ids[1] >= 0)
        m_renderService->UpdateEntityTransform((dword)ids[1]);

    int ringRadius = 1;
    int coordinateRadius = 1;
    if (g_gridStep <= 0.0f)
        throw "GRID_STEP <= 0";
    if (NavIsBadFloat(&g_gridStep))
        throw "GRID_STEP is NAN";
    if (NavIsBadFloat(&locate->x))
        throw "locate->x is NAN";
    if (NavIsBadFloat(&locate->y))
        throw "locate->y is NAN";
    if (NavIsBadFloat(&locate->z))
        throw "locate->z is NAN";

    int iteration = 0;
    float offset;
    CVECTOR pos;
    while (1)
    {
        if (iteration > 0xFFFF)
            throw "65535";
        ++iteration;
        pos = origin;
        dword scanExtents[3];
        CVECTOR ray;
        int scanResult;
        float half = g_gridStep * 0.5f - 0.0099999998f;
        ray.x = half;
        ray.z = half;
        ray.y = 15.0f;
        memset(scanExtents, 0, sizeof(scanExtents));
        if (!m_renderService->QueryCollision((dword)&pos, (dword)scanExtents, (dword)&ray, (dword)&scanResult, 5,
                                             (dword)ids))
        {
            if (CheckTargets(id, &pos))
            {
                *out = pos;
                return out;
            }
        }
        int diameter = 2 * ringRadius;
        if (ringRadius >= 0)
        {
            offset = (float)coordinateRadius;
            do
            {
                pos.x = origin.x - offset * g_gridStep;
                pos.z = origin.z - (diameter - ringRadius) * g_gridStep;
                if (!m_renderService->QueryCollision((dword)&pos, (dword)scanExtents, (dword)&ray, (dword)&scanResult,
                                                     5, (dword)ids))
                {
                    if (CheckTargets(id, &pos))
                    {
                        *out = pos;
                        return out;
                    }
                }
                pos.x = offset * g_gridStep + origin.x;
                if (!m_renderService->QueryCollision((dword)&pos, (dword)scanExtents, (dword)&ray, (dword)&scanResult,
                                                     5, (dword)ids))
                {
                    if (CheckTargets(id, &pos))
                    {
                        *out = pos;
                        return out;
                    }
                }
            } while (--diameter >= 0);
        }
        int sideIndex = 1;
        int sideCount = 2 * ringRadius + 1;
        if (sideCount > 1)
        {
            offset = (float)coordinateRadius;
            do
            {
                pos.x = origin.x - (sideIndex - ringRadius) * g_gridStep;
                pos.z = origin.z - offset * g_gridStep;
                if (!m_renderService->QueryCollision((dword)&pos, (dword)scanExtents, (dword)&ray, (dword)&scanResult,
                                                     5, (dword)ids))
                {
                    if (CheckTargets(id, &pos))
                    {
                        *out = pos;
                        return out;
                    }
                }
                pos.z = offset * g_gridStep + origin.z;
                if (!m_renderService->QueryCollision((dword)&pos, (dword)scanExtents, (dword)&ray, (dword)&scanResult,
                                                     5, (dword)ids))
                {
                    if (CheckTargets(id, &pos))
                    {
                        *out = pos;
                        return out;
                    }
                }
            } while (++sideIndex < sideCount);
        }
        coordinateRadius = ringRadius + 1;
        ringRadius = coordinateRadius;
    }
}

int NAVIGATOR::UpdateGame(NAV_COMBAT_ARGS params)
{
    int listCount = 0;
    srand(GetTickCount());
    if (m_ui.m_currentShip)
    {
        params.m_angle = m_ui.m_currentShip->m_tail.m_sectorAngle;
        CVECTOR pos(0.0f, 0.0f, 0.0f);
        CVECTOR tgtPos(0.0f, 0.0f, 0.0f);
        SHIP *worldEnt = (SHIP *)m_api->GetEntity((dword)m_world.m_islandEntityId);
        if (worldEnt)
        {
            if (m_ui.m_viewMap.m_mode == 2)
            {
                pos.x = m_ui.m_camX;
                pos.z = m_ui.m_camZ;
            }
            else
            {
                float dist = (float)sqrt((double)worldEnt->m_boundsB.x * worldEnt->m_boundsB.x
                                         + (double)worldEnt->m_boundsB.z * worldEnt->m_boundsB.z)
                             + 10.0f;
                pos.x = (float)(cos((double)params.m_angle) * dist);
                pos.z = (float)(sin((double)params.m_angle) * dist);
            }
        }
        pos.x = TruncToFloat(pos.x / g_gridStep) * g_gridStep;
        pos.z = TruncToFloat(pos.z / g_gridStep) * g_gridStep;

        SHIP *cur = (SHIP *)m_api->GetEntity((dword)m_map.m_currentId);
        if (cur)
        {
            float evInit = 0.1f;
            if (m_ui.m_viewMap.m_mode == 2)
                evInit = 0.0f;
            m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)m_map.m_currentId, 0, "f", evInit);
            SHIP *updatedCur = (SHIP *)m_api->GetEntity((dword)m_map.m_currentId);
            if (updatedCur)
                g_gridStep = updatedCur->m_boundsB.z * 4.3000002f;
            if (g_gridStep <= 0.0f)
                g_gridStep = 3.0f;

            {
                CVECTOR out;
                pos = *FindNearbyPoint(&out, m_map.m_currentId, &pos);
            }
            g_gridStep = 3.0f;
            cur->m_value[0] = pos.x;
            cur->m_value[1] = 0.0f;
            cur->m_value[2] = pos.z;

            float shipHeading = 0.0f;
            if (m_ui.m_viewMap.m_mode == 1)
            {
                float camX = m_ui.m_camX;
                float dx = pos.x - camX;
                float angle;
                if (dx == 0.0f)
                    angle = 0.0f;
                else
                {
                    float ratio = (pos.z - m_ui.m_camZ) / dx;
                    if (pos.x > camX)
                        angle = 1.5707963267948966 - (float)atan(ratio);
                    else
                        angle = 4.71238898038469 - (float)atan(ratio);
                }
                float normalized = angle - 3.141592653589793;
                if (normalized >= 6.283185307179586)
                    normalized -= TruncToDouble(2 * (__int64)(normalized * 0.15915494309189535)) * 3.141592653589793;
                if (normalized < 0.0f)
                    normalized = TruncToDouble(-2 * (__int64)(normalized * 0.15915494309189535)) * 3.141592653589793
                                 + normalized + 6.283185307179586;
                shipHeading = (float)normalized;
            }
            if (m_ui.m_viewMap.m_mode == 2)
            {
                float camX = m_ui.m_camX;
                float dx = pos.x - camX;
                float angle;
                if (dx == 0.0f)
                    angle = 0.0f;
                else
                {
                    float ratio = (pos.z - m_ui.m_camZ) / dx;
                    if (pos.x > camX)
                        angle = 1.5707963267948966 - (float)atan(ratio);
                    else
                        angle = 4.71238898038469 - (float)atan(ratio);
                }
                float normalized = angle - 3.141592653589793;
                if (normalized >= 6.283185307179586)
                    normalized -= TruncToDouble(2 * (__int64)(normalized * 0.15915494309189535)) * 3.141592653589793;
                if (normalized < 0.0f)
                    normalized = TruncToDouble(-2 * (__int64)(normalized * 0.15915494309189535)) * 3.141592653589793
                                 + normalized + 6.283185307179586;
                shipHeading = (float)(normalized + 3.141592653589793);
            }
            cur->m_value[4] = shipHeading;
            m_renderService->UpdateEntityTransform((dword)m_map.m_currentId);

            int shipClassId = (int)m_api->FindResourceHandle("ship", 0);
            int friendlyCount = 0;
            for (int t = 0; t < m_map.m_targetCount; ++t)
            {
                NAV_TARGET_RECORD *target = &m_map.m_targets[t];
                if (target->id != m_map.m_currentId && IsFriendlyTarget(target->id))
                    ++friendlyCount;
            }
            int remaining = m_map.m_targetCount - friendlyCount - 1;
            float defaultAngleOffset = (float)(rand() % 20 - 10) - 18.0f;
            if (m_map.m_skyEvent.m_state == MAP_MESSAGE_ATTACKED_BY_SHIPS
                || m_map.m_skyEvent.m_state == MAP_MESSAGE_ATTACKED_BY_PIRATES)
            {
                int rankNum = m_ui.m_currentShip->m_profile.m_rankNum;
                float enemyDistanceOffset = -g_minDistanceToEnemy - (float)(rand() % 6);
                defaultAngleOffset = enemyDistanceOffset - (float)m_ui.m_currentShip->GetSkill(0) * 0.25f
                                     - (float)((13 - rankNum) / 4) - (float)remaining * 0.33333334f;
            }
            float angleJitter = (((float)(rand() % 10) - 5.0f) / 10.0f + 0.1f) * 3.141592653589793;
            if (fabs(angleJitter) < 0.1700000017881393f)
                angleJitter = (float)(rand() % 2 + 1) * 0.17f;

            double angleBase = (double)shipHeading + 3.141592653589793;
            float cosBase = (float)cos(angleBase);
            float sinBase = (float)sin(angleBase);
            if (m_map.m_coordinator)
            {
                m_map.m_coordinator->SetFloat(
                    1,
                    (float)(rand() % 40 - 20) * 0.050000001f * 3.141592653589793 + shipHeading);
            }

            int pendingId = -1;
            int spawnOffsetCount = 0;
            int friendlyOffsetCount = friendlyCount;
            int listA[NAVIGATOR_COMBAT_LIST_CAPACITY];
            int listB[NAVIGATOR_COMBAT_LIST_CAPACITY];

            for (int ti = 0; ti < m_map.m_targetCount; ++ti)
            {
                if (m_map.m_targets[ti].id == m_map.m_currentId)
                    continue;
                SHIP *te = (SHIP *)m_api->GetEntity((dword)m_map.m_targets[ti].id);
                if (!te || te->m_serviceId != shipClassId)
                {
                    continue;
                }
                PLAYER *ts = (PLAYER *)te->m_owner;
                if (!ts)
                    continue;

                float baseX = pos.x;
                float baseY = pos.y;
                float baseZ = pos.z;
                tgtPos.x = baseX;
                tgtPos.y = baseY;
                tgtPos.z = baseZ;
                float evArg = 0.1f;

                if (!IsFriendlyTarget(m_map.m_targets[ti].id))
                {
                    float angleOffset = defaultAngleOffset;
                    if (!ts->m_profile.m_isPlayer)
                        angleOffset = (float)(-(rand() % 15)) - g_minDistanceToEnemy;
                    float angleDelta = angleJitter - (shipHeading + 1.5707963267948966);
                    double offsetX = cos(angleDelta) * angleOffset;
                    baseX = baseX + offsetX;
                    double offsetZ = sin(angleDelta) * angleOffset;
                    baseZ = baseZ + offsetZ;
                    te->m_value[4] = (float)angleBase;
                    if (ts->m_ship.m_shipClass == SHIP_CLASS_BOAT)
                    {
                        baseX = (float)(rand() % 5) + m_ui.m_camX - 2.0f;
                        baseZ = (float)(rand() % 5) + m_ui.m_camZ - 2.0f;
                        te->m_value[4] = (float)(rand() % 7 - 3) + shipHeading + 3.141592653589793;
                    }
                    if (m_map.m_skyEvent.m_state == MAP_MESSAGE_WAR)
                    {
                        int randomX = rand();
                        baseX = (float)(randomX % 10 - 5) + (float)(randomX % 10 - 5) + baseX + offsetX;
                        int randomZ = rand();
                        baseZ = (float)(randomZ % 10 - 5) + (float)(randomZ % 10 - 5) + baseZ + offsetZ;
                        int randomAngle = rand();
                        te->m_value[4] = (float)(randomAngle % 7 - 3) + shipHeading + 3.141592653589793;
                    }
                    tgtPos.x = baseX;
                    tgtPos.y = baseY;
                    tgtPos.z = baseZ;
                    float spacing = (float)spawnOffsetCount * g_distanceBetweenShips;
                    float offsetAlongBase = spacing * cosBase;
                    tgtPos.x = spacing * sinBase + baseX;
                    tgtPos.z = offsetAlongBase + baseZ;
                    if (m_ui.m_cameraActive || g_townNationData[0] == NATION_PIRATE
                        || g_townNationData[0] != (int)ts->m_profile.m_nation
                        || ts->m_ship.m_shipClass == SHIP_CLASS_BOAT || m_ui.m_fantomCount <= 0)
                    {
                        if (pendingId >= 0 && listCount < NAVIGATOR_COMBAT_LIST_CAPACITY)
                        {
                            listB[listCount] = pendingId;
                            listA[listCount] = m_map.m_targets[ti].id;
                            ++listCount;
                        }
                        else if (ts->m_ship.m_shipClass != SHIP_CLASS_BOAT)
                        {
                            pendingId = m_map.m_targets[ti].id;
                        }
                    }
                    else
                    {
                        tgtPos.x = m_ui.m_camX;
                        tgtPos.z = m_ui.m_camZ;
                        int randomAngle2 = rand() % 7;
                        m_map.m_selectedTargetId = m_map.m_targets[ti].id;
                        te->m_value[4] = (float)(randomAngle2 - 3) + shipHeading + 3.141592653589793;
                        NAV_EVENT_PACKET *eventPacket = (NAV_EVENT_PACKET *)m_api->Send_Event_For_Reply(
                            MSG_PLANE_SHIP_ORDER, (dword)m_map.m_targets[ti].id, (dword)m_id, "ll", SHIP_ORDER_FOLLOW,
                            (dword)m_map.m_fortId);
                        SendTargetEvent(eventPacket, 4, 0);
                        evArg = 0.0f;
                        --m_ui.m_fantomCount;
                    }
                    if (ts->m_ship.m_shipClass != SHIP_CLASS_BOAT)
                        --spawnOffsetCount;
                }
                else
                {
                    float angle = -(double)shipHeading - 1.5707963267948966;
                    float off = (double)friendlyOffsetCount-- * g_distanceBetweenShips;
                    tgtPos.x = (float)(cos(angle) * off + tgtPos.x);
                    tgtPos.z = (float)(sin(angle) * off + tgtPos.z);
                    if (m_ui.m_viewMap.m_mode == 2)
                        evArg = 0.0f;
                    te->m_value[4] = shipHeading;
                }

                m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)m_map.m_targets[ti].id, 0, "f", evArg);
                SHIP *updatedTargetEntity = (SHIP *)m_api->GetEntity((dword)m_map.m_targets[ti].id);
                if (updatedTargetEntity)
                    g_gridStep = updatedTargetEntity->m_boundsB.z * 4.0f;
                if (g_gridStep <= 0.0f)
                    g_gridStep = 3.0f;
                CVECTOR outTarget;
                tgtPos = *FindNearbyPoint(&outTarget, m_map.m_targets[ti].id, &tgtPos);
                g_gridStep = 3.0f;
                te->m_value[0] = tgtPos.x;
                te->m_value[1] = 0.0f;
                te->m_value[2] = tgtPos.z;
                m_renderService->UpdateEntityTransform((dword)m_map.m_targets[ti].id);
            }

            for (int li = 0; li < listCount; ++li)
            {
                int linkedTargetId = listB[li];
                int targetId = listA[li];
                m_map.m_selectedTargetId = targetId;
                NAV_EVENT_PACKET *eventPacket2 = (NAV_EVENT_PACKET *)m_api->Send_Event_For_Reply(
                    MSG_PLANE_SHIP_ORDER, (dword)targetId, (dword)m_id, "ll", SHIP_ORDER_FOLLOW, (dword)linkedTargetId);
                if (m_map.m_skyEvent.m_state != MAP_MESSAGE_WAR)
                    SendTargetEvent(eventPacket2, 2, 0);
            }

            if (m_ui.m_currentShip && m_map.m_skyEvent.m_flags)
            {
                int shipEntityId = m_ui.m_currentShip->m_profile.m_nodeHandle;
                if (shipEntityId >= 0)
                    m_api->Send_Message(MSG_SHIP_SET_DATE, (dword)shipEntityId, 0, "l", m_map.m_skyEvent.m_name);
                for (int j = 0; j < (int)(PLAYER_CHILD_CAPACITY); ++j)
                {
                    PLAYER *player = m_ui.m_currentShip->m_children[j];
                    if (player && player->m_profile.m_nodeHandle >= 0)
                        m_api->Send_Message(MSG_SHIP_SET_DATE, player->m_profile.m_nodeHandle, 0, "l",
                                            m_map.m_skyEvent.m_name);
                }
            }

            if (m_map.m_skyEvent.m_state == MAP_MESSAGE_TORNADO && m_map.m_coordinator && m_ui.m_currentShip)
            {
                int skillRoll = 2 * m_ui.m_currentShip->GetSkill(0);
                float baseSkill = (float)skillRoll;
                skillRoll = rand() % 15;
                float spawnDistance = (float)skillRoll + baseSkill + 18.0f;
                int randomRoll = rand();
                int randomBias = randomRoll % 20 - 10;
                float spawnAngle = (float)randomBias * 0.1f - shipHeading + 1.5707963267948966;
                CVECTOR spawnPos;
                spawnPos.x = (float)(cos(spawnAngle) * spawnDistance + pos.x);
                spawnPos.y = 0.0f;
                spawnPos.z = (float)(sin(spawnAngle) * spawnDistance + pos.z);
                m_map.m_coordinator->SetVec3(3, &spawnPos);
                m_map.m_coordinator->SetInt(11, m_map.m_coordinator->GetInt(11) | 4);
            }
            m_map.m_selectedTargetId = -1;
        }
    }
    return 1;
}

int NAVIGATOR::CheckTargets(int ignoreId, CVECTOR *pos)
{
    int index = 0;
    if (m_map.m_targetCount > 0)
    {
        do
        {
            SHIP *ship = (SHIP *)m_api->GetEntity((dword)m_map.m_targets[index].id);
            if (ship)
            {
                m_map.m_targets[index].m_worldX = ship->m_value[0];
                m_map.m_targets[index].m_worldZ = ship->m_value[2];
                m_map.m_targets[index].m_radius = ship->m_boundsB.z + ship->m_boundsB.z;
                if (m_map.m_targets[index].m_radius <= 0.0f)
                    m_map.m_targets[index].m_radius = 1.5f;
            }
            ++index;
        } while (index < m_map.m_targetCount);
    }
    int targetCount = m_map.m_targetCount;
    float px = pos->x;
    float pz = pos->z;
    float scale = g_gridStep * 0.5f;
    for (int i = 0; i < targetCount; ++i)
    {
        if (m_map.m_targets[i].id != ignoreId && m_map.m_targets[i].id != m_map.m_fortId)
        {
            float dz = pz - m_map.m_targets[i].m_worldZ;
            float dx = px - m_map.m_targets[i].m_worldX;
            float targetRadius = scale + m_map.m_targets[i].m_radius;
            if (dx * dx + dz * dz < targetRadius * targetRadius * 1.1f)
                return 0;
        }
    }
    return 1;
}

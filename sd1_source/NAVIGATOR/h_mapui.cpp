#include <windows.h>
#include "face.h"
#include "cvector.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"

static const double NAV_TWO_PI = 6.283185307179586;
static const double NAV_HALF_PI = 1.5707963267948966;
static const double NAV_3HALF_PI = 4.71238898038469;
static const double NAV_PI = 3.141592653589793;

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
    SHIP_API *ent = (SHIP_API *)m_api->GetEntity(currentId);
    if (ent)
    {
        float shipScreenX = ent->m_matrix[12];
        float shipScreenZ = ent->m_matrix[14];
        float shipAngle = ent->m_value[4];
        int targetIndex = 0;
        if (m_map.m_targetCount > 0)
        {
            do
            {
                NAV_TARGET_RECORD *t = &m_map.m_targets[targetIndex];
                SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)t->id);
                if (e)
                {
                    float targetScreenX = e->m_matrix[12];
                    float bearingAngle;
                    if (targetScreenX - shipScreenX == 0.0f)
                    {
                        bearingAngle = 0.0;
                    }
                    else
                    {
                        float ratio = (e->m_matrix[14] - shipScreenZ) / (targetScreenX - shipScreenX);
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
                        m_soundService->PlaySoundByName(g_target2SoundName, 0, 0);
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
    strcpy(m_world.m_mapPath, g_dglMapsDirPath);
    strcat(m_world.m_mapPath, m_world.m_mapName);
    strcat(m_world.m_mapPath, ".dlm");

    if (!_strcmpi(m_world.m_mapName, g_oceanMapNameLoad))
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
        SHIP_API *entity = (SHIP_API *)m_api->GetEntity((dword)m_world.m_islandEntityId);
        if (!entity)
            return 0;

        float radius = entity->m_boxX > entity->m_boxZ ? entity->m_boxX : entity->m_boxZ;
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
            dir.y = entity->m_boxY * 0.07692308f;
            int hitCount;
            for (int y = 0; y < 256; ++y)
            {
                float fy = (float)y;
                for (int x = 0; x < 256; ++x)
                {
                    m_world.m_mapGrid[y][x] = 0;
                    for (int heightSample = 13; heightSample > -13; --heightSample)
                    {
                        float mapOffset = (m_world.m_worldScale - m_world.m_worldScale * 256.0f) * 0.5;
                        CVECTOR pos;
                        pos.x = (float)x * m_world.m_worldScale + mapOffset;
                        pos.z = fy * m_world.m_worldScale + mapOffset;
                        pos.y = (float)heightSample * dir.y + entity->m_meshOffsetY;
                        if (heightSample == -12)
                            pos.y = entity->m_meshOffsetY - dir.y * 12.0f + 0.05;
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
    strcpy(m_world.m_mapPath, g_dglMapsDataDirPath);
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

    struct MAP_FILE_HEADER
    {
        int size;
        int width;
        int height;
        int levels;
        float scale;
    } hdr;

    hdr.width = 256;
    hdr.height = 256;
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

    int texId = (int)m_api2d->LoadSprite(g_landTexturePath);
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
    if (texData)
    {
        for (int row = 0; row < 256; ++row)
        {
            for (int x = 0; x < 256; ++x)
            {
                mem[row * 256 + x] = (unsigned short)((
                    (m_world.m_mapGrid[255 - row][x] * (texData[row * 256 + x] & 0x1F) / 31)
                    | (32
                       * (((m_world.m_mapGrid[255 - row][x] * (texData[row * 256 + x] >> 11) / 31) << 6)
                          | (m_world.m_mapGrid[255 - row][x] * ((texData[row * 256 + x] >> 5) & 0x3F) / 31)))));
                if (!mem[row * 256 + x])
                    mem[row * 256 + x] = 8;
                if (row <= 3 || row >= 253 || x <= 2 || x >= 253)
                    mem[row * 256 + x] = 8;
            }
        }
    }
    else
    {
        for (int row = 0; row < 256; ++row)
        {
            for (int x = 0; x < 256; ++x)
            {
                unsigned short c = m_world.m_mapGrid[255 - row][x];
                unsigned short v = (unsigned short)(c | (32 * (c | (c << 6))));
                mem[row * 256 + x] = v;
                if (!v)
                    mem[row * 256 + x] = 8;
                if (row == 0 || row == 255 || x == 0 || x == 255)
                    mem[row * 256 + x] = 8;
            }
        }
    }

    ReduceMip(mem);

    int w = 256;
    int h = 256;
    int srcOff = 0;
    int dstOff = 0;
    for (int j = 0; j < hdr.levels - 1; ++j)
    {
        dstOff += w * h;
        w /= 2;
        h /= 2;
        if (h > 0)
        {
            unsigned short *dest = mem + dstOff;
            unsigned short *srcTop = mem + srcOff;
            unsigned short *srcBot = mem + srcOff + 2 * w;
            for (int row = 0; row < h; ++row)
            {
                if (w > 0)
                {
                    unsigned short *top = srcTop;
                    unsigned short *bot = srcBot;
                    unsigned short *out = dest;
                    for (int col = 0; col < w; ++col)
                    {
                        unsigned short a = top[0];
                        unsigned short b = top[1];
                        unsigned short c = bot[0];
                        unsigned short d = bot[1];
                        *out = (unsigned short)(((((a & 0x7E0) + (b & 0x7E0) + (c & 0x7E0) + (d & 0x7E0)) >> 2) & 0x7E0)
                                                + ((((a & 0xF800) + (b & 0xF800) + (c & 0xF800) + (d & 0xF800)) >> 2)
                                                   & 0xF800)
                                                + ((((a & 0x1F) + (b & 0x1F) + (c & 0x1F) + (d & 0x1F)) >> 2) & 0x1F));
                        top += 2;
                        bot += 2;
                        ++out;
                    }
                }
                dest += w;
                srcTop += 4 * w;
                srcBot += 4 * w;
            }
        }
        srcOff += 4 * w * h;
    }

    DWORD written;
    WriteFile(file, &hdr, 0x14, &written, 0);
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
    while (index < 4 && _strcmpi(name, g_ammoItemNames[index]))
        ++index;
    if (index >= 4)
        return;
    if (m_map.m_selectedAmmo != index && m_ui.m_ammoCounts[index] > 0)
    {
        m_map.m_selectedAmmo = index;
        m_api->Send_Message(2028, (dword)m_ui.m_selectedAmmoType, 0, g_selectedAmmoEventFormat, (dword)strlen(name) + 1,
                            name);
        strcpy(m_ui.m_currentShip->m_ammoName, g_ammoItemNames[m_map.m_selectedAmmo]);
        NAVIGATOR_IDF idf;
        idf.Open(g_goodsIdfPath);
        int rec = idf.FindRecord(g_fieldName, name);
        g_fireRangeModifier = (float)strtod(idf.GetField(rec, g_fieldFireRangeModifier), 0);
        idf.Close();
    }
}

int NAVIGATOR::InitMapTexture(char *)
{
    strcpy(m_world.m_mapPath, g_dglMapsTextureDirPath);
    strcat(m_world.m_mapPath, m_world.m_mapName);
    strcat(m_world.m_mapPath, ".dlt");

    HANDLE file =
        CreateFileA(m_world.m_mapPath, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
        return 0;

    m_renderService->LoadTexture((dword)g_mapTextureFile, (dword)&m_map.m_mapTextureId);
    if (m_map.m_mapTextureId < 0)
        return 0;

    int textureWidth;
    int textureHeight;
    void *lpBuffer;
    void *buf = (void *)m_renderService->GetTextureInfo((dword)m_map.m_mapTextureId, (dword)&textureWidth,
                                                        (dword)&textureHeight, (dword)&lpBuffer);
    if (!buf)
        return 0;

    DWORD bytesRead;
    ReadFile(file, &m_map.m_mapFileData, 0x14, &bytesRead, 0);
    ReadFile(file, buf, m_map.m_mapFileData, &bytesRead, 0);
    CloseHandle(file);
    m_map.m_worldToMapScaleY = m_map.m_viewBaseX1 / (m_map.m_worldToMapScale * 256.0f);
    m_renderService->TextureSlotUnused((dword)m_map.m_mapTextureId);
    m_renderService->BindTextureSlot((dword)m_map.m_compassFanTexture, (dword)m_map.m_mapTextureId);
    return 1;
}

int NAVIGATOR::AddTarget(int id)
{
    if (!m_api->GetEntity((dword)id))
        return 0;
    int targetCount = m_map.m_targetCount;
    if (targetCount >= 256)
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
    int count = m_map.m_targetCount;
    if (count <= 0)
        return 0;
    for (int i = 0; i < count; ++i)
    {
        for (int j = 0; j < 16; ++j)
        {
            if (m_map.m_targets[i].links[j] == id)
            {
                m_map.m_targets[i].links[j] = 0;
                goto links_done;
            }
        }
    }
links_done:
    count = m_map.m_targetCount;
    for (int found = 0; found < count; ++found)
    {
        if (id == m_map.m_targets[found].id)
        {
            int last = count - 1;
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
    for (int y = 0; y < 256; ++y)
    {
        for (int x = 0; x < 256; ++x)
        {
            if (*cell)
                *cell = 0xFE;
            ++cell;
        }
    }
    int result = 0;
    for (int i = 1; i < 254; ++i)
    {
        NAV_POINT pt;
        result = m_map.Offscreen(254, &pt.x);
        if (!result)
            break;
        const int &startX = pt.x - 1;
        m_map.BuildPath(startX, pt.y, pt);
        m_map.MarkPath(255);
        m_map.AtTarget(i, 255, 254);
        result = m_map.MarkPath(0);
    }
    return result;
}

void NAVIGATOR::UpdateTargets(int delta)
{
    if (!_strcmpi(m_world.m_mapName, g_oceanMapNameSkipTargets))
        return;

    int idx;
    if (!m_ui.m_filterEnemies)
    {
        idx = 0;
        if (m_map.m_targetCount > 0)
        {
            do
            {
                if (m_map.m_targets[idx].id != m_map.m_currentId)
                {
                    SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)m_map.m_targets[idx].id);
                    if (e && !(e->unk_40 & 0x48))
                    {
                        m_map.m_targets[idx].m_visibilityTimer += delta;
                        if (m_map.m_targets[idx].m_visibilityTimer >= 4000)
                            m_map.m_targets[idx].m_visibilityTimer = 4000;
                        m_map.m_targets[idx].m_highlightTimer += delta;
                        if (m_map.m_targets[idx].m_highlightTimer >= 4000)
                        {
                            m_map.m_targets[idx].m_highlightTimer = 4000;
                            if (m_map.m_targets[idx].m_highlightEnabled)
                                m_api->SetChainField((dword)m_map.m_targets[idx].id, 2, 4096, 1);
                            m_map.m_targets[idx].m_highlightEnabled = 1;
                            m_map.m_targets[idx].m_highlightApplied = 1;
                        }
                    }
                }
                ++idx;
            } while (idx < m_map.m_targetCount);
        }
    }

    SHIP_API *cur = (SHIP_API *)m_api->GetEntity((dword)m_map.m_currentId);
    if (!cur)
        return;

    if (m_map.m_targets[idx].m_highlightEnabled || m_ui.m_filterEnemies)
        m_api->SetChainField((dword)m_map.m_targets[idx].id, 2, -4097, 2);
    m_map.m_targets[idx].m_highlightEnabled = 0;
    int i = 0;
    if (m_map.m_targetCount > 0)
    {
        do
        {
            if (i != idx)
            {
                SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)m_map.m_targets[i].id);
                if (e)
                {
                    if (e->unk_40 & 8)
                    {
                        m_map.m_targets[i].m_visibilityTimer = 0;
                    }
                    else
                    {
                        int x0 = (int)(cur->m_matrix[12] / m_map.m_worldToMapScale);
                        int y0 = (int)(cur->m_matrix[14] / m_map.m_worldToMapScale);
                        int x1 = (int)(e->m_matrix[12] / m_map.m_worldToMapScale);
                        int y1 = (int)(e->m_matrix[14] / m_map.m_worldToMapScale);
                        int out[4];
                        out[1] = x1;
                        if (!m_map.CheckPoint(x0, y0, x1, y1, 32, 24, out))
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
    SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)id);
    if (!e)
        return 0;
    NAVIGATOR_SHIP_DATA *sd = ((NAVIGATOR_SHIP_DATA *)e->m_player);
    if (!sd || IsFriendlyTarget(id))
        return 0;
    dword cat = sd->m_shipCategory;
    if (cat != 2 && cat != 0 && cat != 1)
        return 0;
    int nation = sd->m_nation;
    int ownNation;
    int specialNation = (nation == 1 || (ownNation = m_ui.m_currentShip->m_nation) == 1);
    if (!specialNation && nation == ownNation)
        return 0;
    if (sd->m_boardingFlags & 2)
    {
        dword *abordageResults = m_ui.m_currentShip->m_abordageResults;
        if (specialNation || !abordageResults || abordageResults[nation] == 2)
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
    SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)id);
    if (!e)
        return 0;
    NAVIGATOR_SHIP_DATA *sd = ((NAVIGATOR_SHIP_DATA *)e->m_player);
    if (!sd)
        return 0;
    if (sd == m_ui.m_currentShip)
        return 1;
    for (int i = 1; i < 8; ++i)
    {
        if (sd == m_ui.m_currentShip->m_abordageShips[i])
            return 1;
        if (!m_ui.m_currentShip->m_abordageShips[i])
            return 0;
    }
    return 0;
}

int NAVIGATOR::DrawMap()
{
    D3D_TLVERTEX quad[6];
    NAV_QUAD_RECT quadRect = {0.0f, 0.0f, 0.0f, 0.0f};
    int ids[4] = {23, 27, 18, 17};
    int modes[4] = {8, 1, 6, 6};
    int results[4];
    int saved[4];
    for (int i = 0; i < 4; ++i)
    {
        results[i] = (int)m_renderService->GetRenderState((dword)ids[i], (dword)&saved[i]);
        m_renderService->SetRenderState((dword)ids[i], (dword)modes[i]);
    }
    m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_renderService->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_renderService->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);

    float refAngle = 0.0f;
    float refScreenX = 0.0f;
    float refScreenZ = 0.0f;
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
        SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)m_map.m_targets[m_map.m_currentIndex].id);
        if (e)
        {
            refAngle = e->m_value[4] + 3.141592653589793;
            refScreenX = e->m_matrix[12];
            refScreenZ = e->m_matrix[14];
            cosOverZoom = cos(refAngle) / m_ui.m_zoom;
            sinOverZoom = sin(refAngle) / m_ui.m_zoom;

            double clampedScaleY = e->m_value[5];
            double absScaleY = fabs(clampedScaleY);
            if (absScaleY > 0.7853981633974483)
                clampedScaleY = clampedScaleY * 0.7853981633974483 / absScaleY;
            extentYMin = (float)(0.7853981633974483 - clampedScaleY);
            extentYMax = (float)(clampedScaleY + 0.7853981633974483);

            double clampedScaleX = e->m_value[3];
            double absScaleX = fabs(clampedScaleX);
            if (absScaleX > 0.7853981633974483)
                clampedScaleX = clampedScaleX * 0.7853981633974483 / absScaleX;
            scaleXExtent = (float)(clampedScaleX + 0.7853981633974483);

            mapScaleX = m_map.m_mapScaleFactor * 0.69006699f;
            mapScaleXNorm = mapScaleX / m_world.m_worldScale;
            quadHalfHeight = m_map.m_mapScaleFactor * 0.30292219f / m_world.m_worldScale;
            quadScale = m_ui.m_uiScale / m_ui.m_zoom * 1.273239544735163;
            compassCenterX = (float)m_map.m_compassCenterX;
            quadHalfWidth = quadScale * mapScaleXNorm;
            quadRect.left = compassCenterX - quadHalfWidth * extentYMin;
            quadRect.right = compassCenterX - (quadScale * extentYMin + quadScale * extentYMin);
            double compassCenterY = (double)m_map.m_compassCenterY;
            double scaledHeight = quadScale * quadHalfHeight;
            quadHalfHeight = (float)scaledHeight;
            double heightOffset = scaledHeight * extentYMin;
            quadRect.bottom = (float)(compassCenterY - heightOffset);
            quadRect.top = (float)(heightOffset + compassCenterY);
            clipLeft = compassCenterX - 64.0f + 7.0f;
            NAV_QUAD_UV quadUV = {0.0f, 1.0f, 1.0f, 0.0f};
            BuildQuadU(quadRect, quadUV, quad, clipLeft);
            m_renderService->DrawProjectedTriangles((dword)quad, (dword)(dword)g_babaTopTexture);
            m_renderService->DrawProjectedTriangles((dword)&quad[3], (dword)(dword)g_babaTopTexture);

            compassCenterX2 = (float)m_map.m_compassCenterX;
            quadRect.left = quadHalfWidth * extentYMax + compassCenterX2;
            quadRect.right = quadScale * extentYMax + quadScale * extentYMax + compassCenterX2;
            compassCenterY2 = (float)m_map.m_compassCenterY;
            heightOffset2 = quadHalfHeight * extentYMax;
            quadRect.bottom = compassCenterY2 - heightOffset2;
            quadRect.top = heightOffset2 + compassCenterY2;
            clipRight = compassCenterX2 + 64.0f - 7.0f;
            BuildQuadU2(quadRect, quadUV, quad, clipRight);
            m_renderService->DrawProjectedTriangles((dword)quad, (dword)(dword)g_babaTopTexture);
            m_renderService->DrawProjectedTriangles((dword)&quad[3], (dword)(dword)g_babaTopTexture);

            compassCenterX3 = (float)m_map.m_compassCenterX;
            halfWidthOffset = quadHalfHeight * scaleXExtent;
            quadRect.left = compassCenterX3 - halfWidthOffset;
            quadRect.right = halfWidthOffset + compassCenterX3;
            compassCenterY3 = (float)m_map.m_compassCenterY;
            quadRect.bottom = quadScale * scaleXExtent * 4.0f + compassCenterY3;
            quadRect.top = quadHalfWidth * scaleXExtent + compassCenterY3;
            BuildQuadRot(quadRect, quadUV, quad, (int)(compassCenterY3 + 64.0f - 7.0f));
            m_renderService->DrawProjectedTriangles((dword)quad, (dword)(dword)g_babaBottomTexture);
            m_renderService->DrawProjectedTriangles((dword)&quad[3], (dword)(dword)g_babaBottomTexture);
        }
    }

    if (m_map.m_targetCount > 0)
    {
        int idx = 0;
        do
        {
            NAV_TARGET_RECORD *t = &m_map.m_targets[idx];
            if (!m_map.m_trackTargets || t->m_visibilityTimer < 4000)
            {
                SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)t->id);
                if (!e)
                {
                    RemoveTarget(t->id);
                    m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
                }
                else
                {
                    float markerY;
                    double markerX = e->m_matrix[12];
                    if (m_map.m_showCompass)
                    {
                        markerDx = -(markerX - refScreenX);
                        markerDz = e->m_matrix[14] - refScreenZ;
                        markerDistanceScale = m_map.m_worldToMapScale * 2.02f;
                        markerX = (markerDz * sinOverZoom + markerDx * cosOverZoom) / markerDistanceScale;
                        markerY = (markerDx * sinOverZoom - markerDz * cosOverZoom) / markerDistanceScale;
                    }
                    else
                    {
                        markerY = e->m_matrix[14];
                    }
                    radius = m_map.m_compassRadius * 0.94f;
                    if (radius * radius >= markerY * markerY + markerX * markerX)
                    {
                        NAV_QUAD_BASE markerRect = {m_map.m_viewVelX, m_map.m_viewVelY, m_map.m_viewVelZ,
                                                    m_map.m_viewVelW};
                        markerCenterX = m_map.m_compassCenterX + markerX;
                        markerCenterY = m_map.m_compassCenterY - markerY;
                        if (t->id == m_map.m_fortId)
                        {
                            markerRect.width *= 3.0f;
                            markerRect.height *= 3.0f;
                        }
                        else
                        {
                            markerRect.width *= 7.5f;
                            markerRect.height *= 4.5f;
                        }
                        markerCos = (float)cos(
                            idx == m_map.m_currentIndex ? 0.0 : (double)refAngle + 3.141592653589793 - e->m_value[4]);
                        markerSin = (float)sin(
                            idx == m_map.m_currentIndex ? 0.0 : (double)refAngle + 3.141592653589793 - e->m_value[4]);
                        BuildRotatedQuad(markerRect, markerCenterX, markerCenterY, markerCos, markerSin, quad);
                        SHIP_API *markerEntity = (SHIP_API *)m_api->GetEntity((dword)t->id);
                        if (markerEntity)
                        {
                            NAVIGATOR_SHIP_DATA *sd = ((NAVIGATOR_SHIP_DATA *)markerEntity->m_player);
                            if (sd)
                            {
                                int cls = (int)sd->m_nation;
                                t->color = cls;
                                if (cls < m_map.m_classCount)
                                    t->color = m_map.m_classTextures[cls];
                                else
                                    t->color = m_map.m_selectTexture;
                            }
                            else
                            {
                                t->color = m_map.m_selectTexture;
                            }
                        }
                        else
                        {
                            t->color = 0;
                        }
                        m_map.m_targetMarkerTexture = t->color;
                        if (e->unk_40 & 8)
                            m_map.m_targetMarkerTexture = m_map.m_objectLandTexture;
                        if (m_ui.m_filterEnemies)
                        {
                            int alphaByte = (int)(t->m_alpha * 255.0f);
                            int argbColor = ((alphaByte | (alphaByte << 8)) << 8) | alphaByte;
                            for (int k = 0; k < 5; ++k)
                                quad[k].color = (dword)argbColor;
                        }
                        m_renderService->DrawProjectedTriangles((dword)quad, (dword)(dword)m_map.m_targetMarkerTexture);
                        m_renderService->DrawProjectedTriangles((dword)&quad[2],
                                                                (dword)(dword)m_map.m_targetMarkerTexture);
                    }
                }
            }
            ++idx;
        } while (idx < m_map.m_targetCount);
    }

    if (m_map.m_coordinator)
    {
        float coordinatorHeading = m_map.m_coordinator->GetFloat(1);
        double windDeltaAngle = refAngle - coordinatorHeading + 3.141592653589793;
        float cornerSignX[4];
        cornerSignX[0] = -1.0f;
        cornerSignX[1] = 1.0f;
        cornerSignX[2] = 1.0f;
        cornerSignX[3] = -1.0f;
        float cornerSignY[4];
        cornerSignY[0] = -1.0f;
        cornerSignY[1] = -1.0f;
        cornerSignY[2] = 1.0f;
        cornerSignY[3] = 1.0f;
        float cosWind = (float)cos(windDeltaAngle);
        float sinWind = (float)sin(windDeltaAngle);
        for (int k = 0; k < 4; ++k)
        {
            float cornerX = cornerSignX[k] * 0.0635;
            float cornerY = cornerSignY[k] * 0.0635;
            float rotatedY = cornerY * cosWind - cornerX * sinWind;
            m_map.m_compassVerts[k].x =
                (float)((cornerY * sinWind + cornerX * cosWind) * 800.0f + m_map.m_compassCenterX);
            m_map.m_compassVerts[k].y = (float)(rotatedY * 800.0f + m_map.m_compassCenterY);
        }
        memcpy(&m_map.m_compassVerts[4], &m_map.m_compassVerts[0], sizeof(D3D_TLVERTEX));
        m_renderService->DrawProjectedTriangles((dword)&m_map.m_compassVerts[0], (dword)(dword)m_map.m_windTexture);
        m_renderService->DrawProjectedTriangles((dword)&m_map.m_compassVerts[2], (dword)(dword)m_map.m_windTexture);
    }

    for (int j = 0; j < 4; ++j)
    {
        if (!results[j])
            m_renderService->SetRenderState((dword)ids[j], (dword)saved[j]);
    }
    m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 0;
}

int NAVIGATOR::SendTargetEvent(NAV_EVENT_PACKET *data, int, int)
{
    struct NAV_EVENT_BUFFER
    {
        MESSAGE m_message;
        dword m_words[(0x800 - sizeof(MESSAGE)) / sizeof(dword)];
    };

    int id = (int)m_api->FindEntityByName(g_planeEntityNameSendTarget, 0);
    if (id > 0)
    {
        MESSAGE_HEAD header = data->m_message.head;
        NAV_EVENT_BUFFER packet;
        dword size = header.id;
        memcpy(&packet, data, size);
        if (m_ui.m_showFriendlyNames)
        {
            for (int i = 0; i < m_map.m_targetCount; ++i)
            {
                NAV_TARGET_RECORD *t = &m_map.m_targets[i];
                if (IsFriendlyTarget(t->id) && m_ui.m_showFriendlyNames && t->id != m_map.m_currentId)
                {
                    SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)id);
                    packet.m_message.head.source = (dword)t->id;
                    if (e)
                        e->ProcessMessage((LPBYTE)&packet.m_message);
                }
            }
        }
        else if (m_map.m_selectedTargetId >= 0)
        {
            SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)id);
            packet.m_message.head.source = (dword)m_map.m_selectedTargetId;
            if (e)
                return (int)e->ProcessMessage((LPBYTE)&packet.m_message);
        }
    }
}

static bool NavIsBadFloat(const float *value)
{
    return ((*reinterpret_cast<const dword *>(value)) & 0x7F800000) == 0x7F800000;
}

CVECTOR *NAVIGATOR::FindNearbyPoint(CVECTOR *out, int id, CVECTOR *locate)
{
    CVECTOR origin = *locate;
    int ids[3];
    ids[0] = (int)m_api->FindEntityByName(g_islandEntityNameNearby, 0);
    ids[1] = (int)m_api->FindEntityByName(g_fortEntityNameNearby, 0);
    ids[2] = -1;
    if (ids[0] >= 0)
        m_renderService->UpdateEntityTransform((dword)ids[0]);
    if (ids[1] >= 0)
        m_renderService->UpdateEntityTransform((dword)ids[1]);

    int ringRadius = 1;
    int coordinateRadius = 1;
    if (g_gridStep <= 0.0f)
        throw g_errorGridStepNonPositive;
    if (NavIsBadFloat(&g_gridStep))
        throw g_errorGridStepNan;
    if (NavIsBadFloat(&locate->x))
        throw g_errorLocateXNan;
    if (NavIsBadFloat(&locate->y))
        throw g_errorLocateYNan;
    if (NavIsBadFloat(&locate->z))
        throw g_errorLocateZNan;

    int iteration = 0;
    float offset;
    CVECTOR pos;
    while (iteration <= 0xFFFF)
    {
        int nextIteration = iteration + 1;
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
                goto found;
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
                        goto found;
                }
                pos.x = offset * g_gridStep + origin.x;
                if (!m_renderService->QueryCollision((dword)&pos, (dword)scanExtents, (dword)&ray, (dword)&scanResult,
                                                     5, (dword)ids))
                {
                    if (CheckTargets(id, &pos))
                        goto found;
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
                        goto found;
                }
                pos.z = offset * g_gridStep + origin.z;
                if (!m_renderService->QueryCollision((dword)&pos, (dword)scanExtents, (dword)&ray, (dword)&scanResult,
                                                     5, (dword)ids))
                {
                    if (CheckTargets(id, &pos))
                        goto found;
                }
            } while (++sideIndex < sideCount);
        }
        iteration = nextIteration;
        coordinateRadius = ++ringRadius;
    }
    throw g_errorIterationOverflow;
found:
    *out = pos;
    return out;
}

#pragma warning(push)
#pragma warning(disable : 4716)
int NAVIGATOR::UpdateGame(float angleParam, int, int)
{
    int listCount = 0;
    srand(GetTickCount());
    if (m_ui.m_currentShip)
    {
        angleParam = m_ui.m_currentShip->m_angle;
        CVECTOR pos;
        memset(&pos, 0, sizeof(pos));
        CVECTOR tgtPos;
        memset(&tgtPos, 0, sizeof(tgtPos));
        SHIP_API *worldEnt = (SHIP_API *)m_api->GetEntity((dword)m_world.m_islandEntityId);
        if (worldEnt)
        {
            if (m_ui.m_viewMap.m_mode == 2)
            {
                pos.x = m_ui.m_camX;
                pos.z = m_ui.m_camZ;
            }
            else
            {
                float dist = (float)sqrt((double)worldEnt->m_boxX * worldEnt->m_boxX
                                         + (double)worldEnt->m_boxZ * worldEnt->m_boxZ)
                             + 10.0f;
                pos.x = (float)(cos((double)angleParam) * dist);
                pos.z = (float)(sin((double)angleParam) * dist);
            }
        }
        pos.x = (float)(int)(pos.x / g_gridStep) * g_gridStep;
        pos.z = (float)(int)(pos.z / g_gridStep) * g_gridStep;

        SHIP_API *cur = (SHIP_API *)m_api->GetEntity((dword)m_map.m_currentId);
        if (cur)
        {
            float evInit = 0.1f;
            if (m_ui.m_viewMap.m_mode == 2)
                evInit = 0.0f;
            m_api->Send_Message(14, (dword)m_map.m_currentId, 0, g_eventFormatShipFloat, evInit);
            SHIP_API *updatedCur = (SHIP_API *)m_api->GetEntity((dword)m_map.m_currentId);
            if (updatedCur)
                g_gridStep = updatedCur->m_boxZ * 4.3000002f;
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
                    normalized -= (double)(int)(2 * (__int64)(normalized * 0.15915494309189535)) * 3.141592653589793;
                if (normalized < 0.0f)
                    normalized = (double)(int)(-2 * (__int64)(normalized * 0.15915494309189535)) * 3.141592653589793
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
                    normalized -= (double)(int)(2 * (__int64)(normalized * 0.15915494309189535)) * 3.141592653589793;
                if (normalized < 0.0f)
                    normalized = (double)(int)(-2 * (__int64)(normalized * 0.15915494309189535)) * 3.141592653589793
                                 + normalized + 6.283185307179586;
                shipHeading = (float)(normalized + 3.141592653589793);
            }
            cur->m_value[4] = shipHeading;
            m_renderService->UpdateEntityTransform((dword)m_map.m_currentId);

            int shipClassId = (int)m_api->FindResourceHandle(g_shipEntityName, 0);
            int friendlyCount = 0;
            for (int t = 0; t < m_map.m_targetCount; ++t)
            {
                NAV_TARGET_RECORD *target = &m_map.m_targets[t];
                if (target->id != m_map.m_currentId && IsFriendlyTarget(target->id))
                    ++friendlyCount;
            }
            int remaining = m_map.m_targetCount - friendlyCount - 1;
            float defaultAngleOffset = (float)(rand() % 20 - 10) - 18.0f;
            if (m_map.m_skyEvent.m_state == 3 || m_map.m_skyEvent.m_state == 4)
            {
                int rankNum = m_ui.m_currentShip->m_rankNum;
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
            m_map.m_coordinator->SetFloat(1,
                                          (float)(rand() % 40 - 20) * 0.050000001f * 3.141592653589793 + shipHeading);

            int pendingId = -1;
            int spawnOffsetCount = 0;
            int friendlyOffsetCount = friendlyCount;
            int listA[128];
            int listB[128];

            for (int ti = 0; ti < m_map.m_targetCount; ++ti)
            {
                if (m_map.m_targets[ti].id == m_map.m_currentId)
                    continue;
                SHIP_API *te = (SHIP_API *)m_api->GetEntity((dword)m_map.m_targets[ti].id);
                if (te->m_serviceId != shipClassId)
                    continue;
                NAVIGATOR_SHIP_DATA *ts = (NAVIGATOR_SHIP_DATA *)te->m_player;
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
                    if (!ts->m_shipCategory)
                        angleOffset = (float)(-(rand() % 15)) - g_minDistanceToEnemy;
                    float angleDelta = angleJitter - (shipHeading + 1.5707963267948966);
                    double offsetX = cos(angleDelta) * angleOffset;
                    baseX = baseX + offsetX;
                    double offsetZ = sin(angleDelta) * angleOffset;
                    baseZ = baseZ + offsetZ;
                    te->m_value[4] = (float)angleBase;
                    if (ts->m_shipClass == 7)
                    {
                        baseX = (float)(rand() % 5) + m_ui.m_camX - 2.0f;
                        baseZ = (float)(rand() % 5) + m_ui.m_camZ - 2.0f;
                        te->m_value[4] = (float)(rand() % 7 - 3) + shipHeading + 3.141592653589793;
                    }
                    if (m_map.m_skyEvent.m_state == 9)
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
                    if (m_ui.m_cameraActive || g_townNationData[0] == 1 || g_townNationData[0] != (int)ts->m_nation
                        || ts->m_shipClass == 7 || m_ui.m_fantomCount <= 0)
                    {
                        if (pendingId >= 0)
                        {
                            listB[listCount] = pendingId;
                            listA[listCount] = m_map.m_targets[ti].id;
                            ++listCount;
                        }
                        else if (ts->m_shipClass != 7)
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
                            2007, (dword)m_map.m_targets[ti].id, (dword)m_id, g_targetFortEventFormat, 2,
                            (dword)m_map.m_fortId);
                        SendTargetEvent(eventPacket, 4, 0);
                        evArg = 0.0f;
                        --m_ui.m_fantomCount;
                    }
                    if (ts->m_shipClass != 7)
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

                m_api->Send_Message(14, (dword)m_map.m_targets[ti].id, 0, g_eventFormatTargetFloat, evArg);
                SHIP_API *updatedTargetEntity = (SHIP_API *)m_api->GetEntity((dword)m_map.m_targets[ti].id);
                if (updatedTargetEntity)
                    g_gridStep = updatedTargetEntity->m_boxZ * 4.0f;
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
                    2007, (dword)targetId, (dword)m_id, g_targetLinkEventFormat, 2, (dword)linkedTargetId);
                if (m_map.m_skyEvent.m_state != 9)
                    SendTargetEvent(eventPacket2, 2, 0);
            }

            if (m_ui.m_currentShip && m_map.m_skyEvent.m_flags)
            {
                int shipEntityId = m_ui.m_currentShip->m_entityId;
                if (shipEntityId >= 0)
                    m_api->Send_Message(1640, (dword)shipEntityId, 0, g_eventFormatShipSkyEvent,
                                        m_map.m_skyEvent.m_name);
                for (int j = 0; j < 8; ++j)
                {
                    NAVIGATOR_SHIP_DATA *p = m_ui.m_currentShip->m_abordageShips[j];
                    if (p && p->m_entityId >= 0)
                        m_api->Send_Message(1640, p->m_entityId, 0, g_eventFormatAbordageSkyEvent,
                                            m_map.m_skyEvent.m_name);
                }
            }

            if (m_map.m_skyEvent.m_state == 10 && m_map.m_coordinator)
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
}

#pragma warning(pop)

int NAVIGATOR::CheckTargets(int ignoreId, CVECTOR *pos)
{
    int index = 0;
    if (m_map.m_targetCount > 0)
    {
        do
        {
            SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)m_map.m_targets[index].id);
            if (e)
            {
                m_map.m_targets[index].m_worldX = e->m_value[0];
                m_map.m_targets[index].m_worldZ = e->m_value[2];
                m_map.m_targets[index].m_radius = e->m_boxZ + e->m_boxZ;
                if (m_map.m_targets[index].m_radius <= 0.0f)
                    m_map.m_targets[index].m_radius = 1.5f;
            }
            ++index;
        } while (index < m_map.m_targetCount);
    }
    int count = m_map.m_targetCount;
    float px = pos->x;
    float pz = pos->z;
    float scale = g_gridStep * 0.5f;
    for (int i = 0; i < count; ++i)
    {
        if (m_map.m_targets[i].id != ignoreId && m_map.m_targets[i].id != m_map.m_fortId)
        {
            float dz = pz - m_map.m_targets[i].m_worldZ;
            float dx = px - m_map.m_targets[i].m_worldX;
            float r = scale + m_map.m_targets[i].m_radius;
            if (dx * dx + dz * dz < r * r * 1.1f)
                return 0;
        }
    }
    return 1;
}

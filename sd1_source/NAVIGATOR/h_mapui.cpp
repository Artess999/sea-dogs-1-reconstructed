#include <windows.h>
#include "face.h"
#include "vec3.h"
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
    if (angle >= NAV_TWO_PI)
        angle -= TruncToDouble(2 * (__int64)(angle * 0.15915494309189535)) * NAV_PI;
    if (angle < 0.0)
        angle = TruncToDouble(-2 * (__int64)(angle * 0.15915494309189535)) * NAV_PI + angle + NAV_TWO_PI;
    return angle;
}

void NAVIGATOR::UpdateCompass()
{
    if (!m_ui.m_filterEnemies)
        return;

    m_renderService->SetRenderState(27, 1);
    m_renderService->SetRenderState(19, 2);
    m_renderService->SetRenderState(20, 2);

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
        tri[1].x = endX;
        tri[1].y = endY;
        int shade = shadeStep / 30;
        int argbColor = ((shade | (shade << 8)) << 8) | shade;
        tri[0].x = centerX;
        tri[0].y = centerY;
        tri[0].color = argbColor;
        tri[1].color = argbColor;
        tri[2].color = argbColor;
        endX = (float)(cos(nextAngleDouble) * 63.0 + centerX);
        endY = (float)(sin(nextAngle) * 63.0 + centerY);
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
                        float atanAngle = atan2((e->m_matrix[14] - shipScreenZ) / (targetScreenX - shipScreenX), 1.0);
                        if (targetScreenX > shipScreenX)
                            bearingAngle = 1.5707963267948966 - atanAngle;
                        else
                            bearingAngle = 4.71238898038469 - atanAngle;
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
    m_renderService->SetRenderState(27, 0);
}

int NAVIGATOR::ReduceMip(unsigned short *pixels)
{
    int result = 0;
    int row, col;
    for (int i = 0; i < 65024; i += 256)
    {
        int column = 0;
        for (int j = 0; j < 254; ++j)
        {
            unsigned short *blockTopLeft = pixels + 2 * (column + i);
            unsigned short *blockRowPtr = blockTopLeft;
            int block[4];
            for (row = 0; row < 2; ++row)
            {
                unsigned short *pixelPtr = blockRowPtr;
                for (col = 0; col < 2; ++col)
                {
                    block[row * 2 + col] = *pixelPtr++;
                }
                blockRowPtr += 256;
            }
            int b = 0;
            int g = 0;
            int r = 0;
            for (row = 0; row < 2; ++row)
            {
                for (col = 0; col < 2; ++col)
                {
                    int pixel = block[row * 2 + col];
                    b += (pixel >> 11) & 0x1F;
                    g += (pixel >> 5) & 0x3F;
                    r += pixel & 0x1F;
                }
            }
            *blockTopLeft = (unsigned short)((r / 4) | (32 * ((g / 4) | ((b / 4) << 6))));
            column = j + 1;
        }
        result = i + 256;
    }
    return result;
}

int NAVIGATOR::LoadMap()
{
    DWORD bytesRead;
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
            int shipFilter[2];
            shipFilter[0] = entity->m_serviceId;
            shipFilter[1] = -1;
            int hitResult[3];
            memset(hitResult, 0, sizeof(hitResult));
            VEC3 dir;
            dir.x = halfScale;
            dir.z = halfScale;
            dir.y = entity->m_boxY * 0.07692308f;
            int hitCount;
            int y = 0;
            byte *row = &m_world.m_mapGrid[0][0];
            for (; y < 256; ++y, row += 256)
            {
                float fy = (float)y;
                for (int x = 0; x < 256; ++x)
                {
                    row[x] = 0;
                    for (int heightSample = 13; heightSample > -13; --heightSample)
                    {
                        float mapOffset = (m_world.m_worldScale - m_world.m_worldScale * 256.0f) * 0.5;
                        VEC3 pos;
                        pos.x = (float)x * m_world.m_worldScale + mapOffset;
                        pos.z = fy * m_world.m_worldScale + mapOffset;
                        pos.y = (float)heightSample * dir.y + entity->m_meshOffsetY;
                        if (heightSample == -12)
                            pos.y = entity->m_meshOffsetY - dir.y * 12.0f + 0.05;
                        if (m_renderService->QueryCollision((dword)&pos, (dword)hitResult, (dword)&dir,
                                                            (dword)&hitCount, 4, (dword)shipFilter))
                        {
                            row[x] = (byte)(heightSample + 17);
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
    strcat(m_world.m_mapPath, g_suffixDlt);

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
    void *texData = m_api2d->LockSprite((dword)texId);
    void *mem = malloc(hdr.size);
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
    unsigned short *base = (unsigned short *)mem;
    if (!texData)
    {
        int idx = 0;
        for (int row = 0; row < 256; ++row)
        {
            for (int x = 0; x < 256; ++x)
            {
                unsigned short c = m_world.m_mapGrid[255 - row][x];
                unsigned short v = (unsigned short)(c | (32 * (c | (c << 6))));
                if (!v)
                    v = 8;
                if (row == 0 || row == 255 || x == 0 || x == 255)
                    v = 8;
                base[idx++] = v;
            }
        }
    }
    else
    {
        unsigned short *tex = (unsigned short *)texData;
        int idx = 0;
        for (int row = 0; row < 256; ++row)
        {
            for (int x = 0; x < 256; ++x)
            {
                unsigned short pixel = tex[idx];
                int c = m_world.m_mapGrid[255 - row][x];
                int v = (c * (pixel & 0x1F) / 31)
                        | (32 * (((c * (pixel >> 11) / 31) << 6) | (c * ((pixel >> 5) & 0x3F) / 31)));
                if (!v)
                    v = 8;
                if (row <= 3 || row >= 253 || x <= 2 || x >= 253)
                    v = 8;
                base[idx++] = (unsigned short)v;
            }
        }
    }

    ReduceMip(base);

    int w = 256;
    int h = 256;
    int srcOff = 0;
    int dstOff = 0;
    int j = 0;
    while (j < hdr.levels - 1)
    {
        dstOff += w * h;
        w /= 2;
        h /= 2;
        if (h > 0)
        {
            unsigned short *dest = base + dstOff;
            unsigned short *srcTop = base + srcOff;
            unsigned short *srcBot = base + srcOff + 2 * w;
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
        ++j;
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
        strcpy(m_ui.m_currentShip->m_name, g_ammoItemNames[m_map.m_selectedAmmo]);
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
        int pt[2];
        result = m_map.Offscreen(254, pt);
        if (!result)
            break;
        const int &startX = pt[0] - 1;
        m_map.BuildPath(startX, pt[1], pt[0], pt[1]);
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
    int ids[4];
    ids[0] = 23;
    ids[1] = 27;
    ids[2] = 18;
    ids[3] = 17;
    int modes[4];
    modes[0] = 8;
    modes[1] = 1;
    modes[2] = 6;
    modes[3] = 6;
    int results[4];
    int saved[4];
    for (int i = 0; i < 4; ++i)
    {
        results[i] = (int)m_renderService->GetRenderState((dword)ids[i], (dword)&saved[i]);
        m_renderService->SetRenderState((dword)ids[i], (dword)modes[i]);
    }
    m_renderService->SetRenderState(27, 1);
    m_renderService->SetRenderState(19, 2);
    m_renderService->SetRenderState(20, 2);

    D3D_TLVERTEX quad[6];
    double cosOverZoom = 0.0;
    double sinOverZoom = 0.0;
    float quadHalfHeight = 0.0f;
    float quadScale = 0.0f;
    float quadHalfWidth = 0.0f;
    float scaleXExtent = 0.0f;
    float extentYMax = 0.0f;
    float extentYMin = 0.0f;
    float compassCenterX = 0.0f;
    double refAngle = 0.0;
    float refScreenX = 0.0f;
    float refScreenZ = 0.0f;

    if (m_map.m_currentIndex >= 0)
    {
        SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)m_map.m_targets[m_map.m_currentIndex].id);
        if (e)
        {
            double entityAngle = (double)e->m_value[4] + 3.141592653589793;
            refScreenX = e->m_matrix[12];
            refScreenZ = e->m_matrix[14];
            refAngle = entityAngle;
            cosOverZoom = cos(entityAngle) / m_ui.m_zoom;
            sinOverZoom = sin(entityAngle) / m_ui.m_zoom;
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
            double mapScaleX = (double)m_map.m_mapScaleFactor * 0.69006699;
            double mapScaleXNorm = mapScaleX / m_world.m_worldScale;
            quadHalfHeight = (float)((double)m_map.m_mapScaleFactor * 0.30292219 / m_world.m_worldScale);
            quadScale = (float)((double)m_ui.m_uiScale / m_ui.m_zoom * 1.273239544735163);
            compassCenterX = (float)m_map.m_compassCenterX;
            quadHalfWidth = (float)(quadScale * mapScaleXNorm);
            float quadLeft = compassCenterX - quadHalfWidth * extentYMin;
            float quadRight = compassCenterX - (quadScale * extentYMin + quadScale * extentYMin);
            double compassCenterY = (double)m_map.m_compassCenterY;
            double scaledHeight = quadScale * quadHalfHeight;
            quadHalfHeight = (float)scaledHeight;
            double heightOffset = scaledHeight * extentYMin;
            float quadBottom = (float)(compassCenterY - heightOffset);
            float quadTop = (float)(heightOffset + compassCenterY);
            float clipLeft = compassCenterX - 64.0f + 7.0f;
            BuildQuadU(quadLeft, quadRight, quadTop, quadBottom, 0.0f, 1.0f, 1.0f, 0.0f, quad, clipLeft);
            m_renderService->DrawProjectedTriangles((dword)quad, (dword)(dword)g_babaTopTexture);
            m_renderService->DrawProjectedTriangles((dword)&quad[3], (dword)(dword)g_babaTopTexture);

            double compassCenterX2 = (double)m_map.m_compassCenterX;
            quadLeft = (float)(quadHalfWidth * extentYMax + compassCenterX2);
            quadRight = (float)(quadScale * extentYMax + quadScale * extentYMax + compassCenterX2);
            double compassCenterY2 = (double)m_map.m_compassCenterY;
            double heightOffset2 = quadHalfHeight * extentYMax;
            quadBottom = (float)(compassCenterY2 - heightOffset2);
            quadTop = (float)(heightOffset2 + compassCenterY2);
            float clipRight = (float)(compassCenterX2 + 64.0 - 7.0);
            BuildQuadU2(quadLeft, quadRight, quadTop, quadBottom, 0.0f, 1.0f, 1.0f, 0.0f, quad, clipRight);
            m_renderService->DrawProjectedTriangles((dword)quad, (dword)(dword)g_babaTopTexture);
            m_renderService->DrawProjectedTriangles((dword)&quad[3], (dword)(dword)g_babaTopTexture);

            double compassCenterX3 = (double)m_map.m_compassCenterX;
            double halfWidthOffset = quadHalfHeight * scaleXExtent;
            quadLeft = (float)(compassCenterX3 - halfWidthOffset);
            quadRight = (float)(halfWidthOffset + compassCenterX3);
            double compassCenterY3 = (double)m_map.m_compassCenterY;
            quadBottom = (float)(quadScale * scaleXExtent * 4.0 + compassCenterY3);
            quadTop = (float)(quadHalfWidth * scaleXExtent + compassCenterY3);
            BuildQuadRot(quadLeft, quadRight, quadTop, quadBottom, 0.0f, 1.0f, 1.0f, 0.0f, quad,
                         (int)(compassCenterY3 + 64.0 - 7.0));
            m_renderService->DrawProjectedTriangles((dword)quad, (dword)(dword)g_babaBottomTexture);
            m_renderService->DrawProjectedTriangles((dword)&quad[3], (dword)(dword)g_babaBottomTexture);
        }
    }

    if (m_map.m_targetCount > 0)
    {
        int idx = 0;
        NAV_TARGET_RECORD *t = m_map.m_targets;
        do
        {
            if (!m_map.m_trackTargets || t->m_visibilityTimer < 4000)
            {
                SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)t->id);
                if (!e)
                {
                    RemoveTarget(t->id);
                    m_renderService->SetRenderState(27, 0);
                }
                else
                {
                    double markerX = e->m_matrix[12];
                    double markerY;
                    if (m_map.m_showCompass)
                    {
                        double markerDx = -(markerX - refScreenX);
                        double markerDz = (double)e->m_matrix[14] - refScreenZ;
                        double markerDistanceScale = (double)m_map.m_worldToMapScale * 2.02;
                        markerX = (markerDz * sinOverZoom + markerDx * cosOverZoom) / markerDistanceScale;
                        markerY = (markerDx * sinOverZoom - markerDz * cosOverZoom) / markerDistanceScale;
                    }
                    else
                    {
                        markerY = e->m_matrix[14];
                    }
                    double radius = (double)m_map.m_compassRadius * 0.94;
                    if (markerY * markerY + markerX * markerX <= radius * radius)
                    {
                        float markerOriginX = m_map.m_viewVelX;
                        float markerBaseSize = m_map.m_viewVelY;
                        float markerOriginY = m_map.m_viewVelW;
                        float markerSizeZ = m_map.m_viewVelZ;
                        float markerCenterX = (float)((double)m_map.m_compassCenterX + markerX);
                        float markerSizeY = markerBaseSize;
                        double compassCenterYVal = (double)m_map.m_compassCenterY;
                        double markerCenterY = compassCenterYVal - markerY;
                        if (t->id == m_map.m_fortId)
                        {
                            markerSizeY = markerBaseSize * 3.0f;
                            markerSizeZ = markerSizeZ * 3.0f;
                        }
                        else
                        {
                            markerSizeY = markerBaseSize * 7.5f;
                            markerSizeZ = markerSizeZ * 4.5f;
                        }
                        double markerAngle;
                        if (idx == m_map.m_currentIndex)
                            markerAngle = 0.0;
                        else
                            markerAngle = refAngle + 3.141592653589793 - e->m_value[4];
                        float markerCos = (float)cos(markerAngle);
                        float markerSin = (float)sin(markerAngle);
                        BuildRotatedQuad(markerOriginX, markerSizeY, markerSizeZ, markerOriginY, markerCenterX,
                                         (float)markerCenterY, markerCos, markerSin, quad);
                        SHIP_API *markerEntity = (SHIP_API *)m_api->GetEntity((dword)t->id);
                        int color;
                        if (markerEntity)
                        {
                            NAVIGATOR_SHIP_DATA *sd = ((NAVIGATOR_SHIP_DATA *)markerEntity->m_player);
                            if (sd)
                            {
                                int cls = (int)sd->m_nation;
                                color = cls;
                                if (cls < m_map.m_classCount)
                                    color = m_map.m_classTextures[cls];
                                else
                                    color = m_map.m_selectTexture;
                            }
                            else
                            {
                                color = m_map.m_selectTexture;
                            }
                        }
                        else
                        {
                            color = 0;
                        }
                        t->color = color;
                        int tex = color;
                        if (e->unk_40 & 8)
                            tex = m_map.m_objectLandTexture;
                        m_map.m_targetMarkerTexture = tex;
                        if (m_ui.m_filterEnemies)
                        {
                            int alphaByte = (int)(t->m_alpha * 255.0);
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
            ++t;
        } while (idx < m_map.m_targetCount);
    }

    if (m_map.m_coordinator)
    {
        double coordinatorHeading = m_map.m_coordinator->GetFloat(1);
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
        double windDeltaAngle = refAngle - coordinatorHeading + 3.141592653589793;
        double cosWind = cos(windDeltaAngle);
        double sinWind = sin(windDeltaAngle);
        for (int k = 0; k < 4; ++k)
        {
            double cornerX = cornerSignX[k] * 0.0635;
            double cornerY = cornerSignY[k] * 0.0635;
            double rotatedY = cornerY * cosWind - cornerX * sinWind;
            m_map.m_compassVerts[k].x =
                (float)((cornerY * sinWind + cornerX * cosWind) * 800.0 + (double)m_map.m_compassCenterX);
            m_map.m_compassVerts[k].y = (float)(rotatedY * 800.0 + (double)m_map.m_compassCenterY);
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
    m_renderService->SetRenderState(27, 0);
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

static bool NavIsBadFloat(float value)
{
    return !(value >= -3.402823466e38f && value <= 3.402823466e38f);
}

VEC3 *NAVIGATOR::FindNearbyPoint(VEC3 *out, int id, VEC3 *locate)
{
    float lx = locate->x;
    float ly = locate->y;
    float lz = locate->z;
    int islandId = (int)m_api->FindEntityByName(g_islandEntityNameNearby, 0);
    int fortId = (int)m_api->FindEntityByName(g_fortEntityNameNearby, 0);
    int ids[3];
    ids[0] = islandId;
    ids[1] = fortId;
    ids[2] = -1;
    if (islandId >= 0)
        m_renderService->UpdateEntityTransform((dword)islandId);
    if (fortId >= 0)
        m_renderService->UpdateEntityTransform((dword)fortId);

    if (g_gridStep <= 0.0f)
        throw g_errorGridStepNonPositive;
    if (NavIsBadFloat(g_gridStep))
        throw g_errorGridStepNan;
    if (NavIsBadFloat(lx))
        throw g_errorLocateXNan;
    if (NavIsBadFloat(ly))
        throw g_errorLocateYNan;
    if (NavIsBadFloat(lz))
        throw g_errorLocateZNan;

    int ringRadius = 1;
    int coordinateRadius = 1;
    int iteration = 0;
    VEC3 pos;
    dword scanExtents[3];
    VEC3 ray;
    int scanResult = 0;
    float half = g_gridStep * 0.5f - 0.0099999998f;
    ray.x = half;
    ray.z = half;
    ray.y = 15.0f;
    for (;;)
    {
        if (iteration > 0xFFFF)
            throw g_errorIterationOverflow;
        int nextIteration = iteration + 1;
        pos.x = lx;
        pos.y = ly;
        pos.z = lz;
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
            float offset = (float)coordinateRadius;
            do
            {
                pos.x = (float)(lx - offset * g_gridStep);
                pos.z = (float)(lz - (double)(diameter - ringRadius) * g_gridStep);
                if (!m_renderService->QueryCollision((dword)&pos, (dword)scanExtents, (dword)&ray, (dword)&scanResult,
                                                     5, (dword)ids))
                {
                    if (CheckTargets(id, &pos))
                        goto found;
                }
                pos.x = (float)(offset * g_gridStep + lx);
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
            float offset = (float)coordinateRadius;
            do
            {
                pos.x = (float)(lx - (double)(sideIndex - ringRadius) * g_gridStep);
                pos.z = (float)(lz - offset * g_gridStep);
                if (!m_renderService->QueryCollision((dword)&pos, (dword)scanExtents, (dword)&ray, (dword)&scanResult,
                                                     5, (dword)ids))
                {
                    if (CheckTargets(id, &pos))
                        goto found;
                }
                pos.z = (float)(offset * g_gridStep + lz);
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
found:
    out->x = pos.x;
    out->y = pos.y;
    out->z = pos.z;
    return out;
}

int NAVIGATOR::UpdateGame(float angleParam, int, int)
{
    srand(GetTickCount());
    NAVIGATOR_SHIP_DATA *ship = m_ui.m_currentShip;
    if (!ship)
        return 0;

    VEC3 pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    float posZ = 0.0f;
    SHIP_API *worldEnt = (SHIP_API *)m_api->GetEntity((dword)m_world.m_islandEntityId);
    if (worldEnt)
    {
        if (m_ui.m_viewMap.m_mode == 2)
        {
            pos.x = m_ui.m_camX;
            posZ = m_ui.m_camZ;
        }
        else
        {
            double dist =
                sqrt((double)worldEnt->m_boxX * worldEnt->m_boxX + (double)worldEnt->m_boxZ * worldEnt->m_boxZ) + 10.0;
            pos.x = (float)(cos((double)angleParam) * dist);
            posZ = (float)(sin((double)angleParam) * dist);
        }
    }
    else
    {
        posZ = pos.z;
    }
    pos.x = TruncToFloat(pos.x / g_gridStep) * g_gridStep;
    pos.z = TruncToFloat(posZ / g_gridStep) * g_gridStep;

    SHIP_API *cur = (SHIP_API *)m_api->GetEntity((dword)m_map.m_currentId);
    if (!cur)
        return 0;

    double evInit = (m_ui.m_viewMap.m_mode == 2) ? 0.0 : 0.1;
    m_api->Send_Message(14, (dword)m_map.m_currentId, 0, g_eventFormatShipFloat, evInit);
    cur = (SHIP_API *)m_api->GetEntity((dword)m_map.m_currentId);
    if (cur)
        g_gridStep = cur->m_boxZ * 4.3000002f;
    if (g_gridStep <= 0.0f)
        g_gridStep = 3.0f;

    VEC3 out;
    FindNearbyPoint(&out, m_map.m_currentId, &pos);
    pos = out;
    g_gridStep = 3.0f;
    cur->m_value[0] = pos.x;
    cur->m_value[1] = 0.0f;
    cur->m_value[2] = pos.z;

    float shipHeading = 0.0f;
    int mode = m_ui.m_viewMap.m_mode;
    if (mode == 1 || mode == 2)
    {
        float dx = pos.x - m_ui.m_camX;
        double angle;
        if (dx == 0.0f)
            angle = 0.0;
        else
        {
            angle = atan2(((double)pos.z - m_ui.m_camZ) / dx, 1.0);
            if (dx < 0.0f)
                angle = 4.71238898038469 - angle;
            else
                angle = 1.5707963267948966 - angle;
        }
        double norm = NavNormalizeAngle(angle - NAV_PI);
        if (mode == 1)
            shipHeading = (float)norm;
        else
            shipHeading = (float)(norm + NAV_PI);
    }
    cur->m_value[4] = shipHeading;
    m_renderService->UpdateEntityTransform((dword)m_map.m_currentId);

    int shipClassId = (int)m_api->FindResourceHandle(g_shipEntityName, 0);
    int friendlyCount = 0;
    if (m_map.m_targetCount > 0)
    {
        for (int t = 0; t < m_map.m_targetCount; ++t)
        {
            if (m_map.m_targets[t].id != m_map.m_currentId && IsFriendlyTarget(m_map.m_targets[t].id))
                ++friendlyCount;
        }
    }
    int remaining = m_map.m_targetCount - friendlyCount - 1;
    int baseRandom = rand() % 20;
    float defaultAngleOffset = (float)((double)(baseRandom - 10) - 18.0);
    if (m_map.m_skyEvent.m_state == 3 || m_map.m_skyEvent.m_state == 4)
    {
        int shipType = ship->m_shipType;
        float enemyDistanceOffset = -g_minDistanceToEnemy - (float)(rand() % 6);
        defaultAngleOffset = enemyDistanceOffset - (float)ship->GetSkill(0) * 0.25f - (float)((13 - shipType) / 4)
                             - (float)remaining * 0.33333334f;
    }
    float angleJitter = (((float)(rand() % 10) - 5.0f) * 0.1f + 0.1f) * 3.141592653589793f;
    if (fabs(angleJitter) < 0.1700000017881393f)
        angleJitter = (float)(rand() % 2 + 1) * 0.17f;

    float camX = m_ui.m_camX;
    double angleBase = (double)camX + NAV_PI;
    float cosBase = (float)cos(angleBase);
    float sinBase = (float)sin(angleBase);
    float coordinatorValue = (float)((double)(rand() % 40 - 20) * 0.050000001 * NAV_PI + camX);
    m_map.m_coordinator->SetFloat(1, coordinatorValue);

    int pendingId = -1;
    int listCount = friendlyCount;
    int spawnOffsetCount = 0;
    int friendlyOffsetCount = 0;
    int listA[256];
    int listB[256];
    memset(listA, 0, sizeof(listA));
    memset(listB, 0, sizeof(listB));

    for (int ti = 0; ti < m_map.m_targetCount; ++ti)
    {
        int targetId = m_map.m_targets[ti].id;
        if (targetId == m_map.m_currentId)
            continue;
        SHIP_API *te = (SHIP_API *)m_api->GetEntity((dword)targetId);
        if (!te || te->m_serviceId != shipClassId)
            continue;
        NAVIGATOR_SHIP_DATA *ts = ((NAVIGATOR_SHIP_DATA *)te->m_player);
        if (!ts)
            continue;

        float tx = pos.x;
        float ty = 0.0f;
        float tz = pos.z;
        float baseX = pos.x;
        float baseZ = pos.z;
        float evArg = 0.1f;

        if (IsFriendlyTarget(targetId))
        {
            double angle = -(double)shipHeading - 1.5707963267948966;
            double off = (double)friendlyOffsetCount-- * g_distanceBetweenShips;
            tx = (float)(cos(angle) * off + tx);
            tz = (float)(sin(angle) * off + tz);
            if (mode == 2)
                evArg = 0.0f;
            te->m_value[4] = shipHeading;
        }
        else
        {
            float angleOffset;
            if (!ts->m_shipCategory)
                angleOffset = -(float)(rand() % 15) - g_minDistanceToEnemy;
            else
                angleOffset = 0.0f;
            bool isType7 = (ts->m_behaviorType == 7);
            double angleDelta = (double)cosBase - ((double)shipHeading + 1.5707963267948966);
            float offsetX = (float)(cos(angleDelta) * angleOffset);
            float offsetZ = (float)(sin(angleDelta) * angleOffset);
            baseX = baseX + offsetX;
            baseZ = baseZ + offsetZ;
            te->m_value[4] = defaultAngleOffset;
            if (isType7)
            {
                baseX = (float)(rand() % 5) + m_ui.m_camX - 2.0f;
                baseZ = (float)(rand() % 5) + m_ui.m_camZ - 2.0f;
                te->m_value[4] = (float)(rand() % 7 - 3) + shipHeading + (float)NAV_PI;
            }
            if (m_map.m_skyEvent.m_state == 9)
            {
                int randomX = rand();
                baseX += (float)(randomX % 10 - 5) + (float)(randomX % 10 - 5) + offsetX;
                int randomZ = rand();
                baseZ += (float)(randomZ % 10 - 5) + (float)(randomZ % 10 - 5) + offsetZ;
                int randomAngle = rand();
                te->m_value[4] = (float)(randomAngle % 7 - 3) + shipHeading + (float)NAV_PI;
            }
            tx = baseX;
            tz = baseZ;
            float spacing = (float)((double)spawnOffsetCount * g_distanceBetweenShips);
            float offsetAlongBase = spacing * cosBase;
            tx = spacing * sinBase + baseX;
            tz = offsetAlongBase + baseZ;
            if (m_ui.m_cameraActive || g_townNationData[0] == 1 || g_townNationData[0] != (int)ts->m_nation || isType7
                || m_ui.m_fantomCount <= 0)
            {
                if (pendingId < 0)
                {
                    if (!isType7)
                        pendingId = targetId;
                }
                else
                {
                    listB[listCount] = pendingId;
                    listA[listCount] = targetId;
                    ++listCount;
                }
            }
            else
            {
                tx = m_ui.m_camX;
                tz = m_ui.m_camZ;
                int randomAngle2 = rand() % 7;
                m_map.m_selectedTargetId = targetId;
                te->m_value[4] = (float)(randomAngle2 - 3) + shipHeading + (float)NAV_PI;
                NAV_EVENT_PACKET *eventPacket = (NAV_EVENT_PACKET *)m_api->Send_Event_For_Reply(
                    2007, (dword)targetId, (dword)m_id, g_targetFortEventFormat, 2, (dword)m_map.m_fortId);
                SendTargetEvent(eventPacket, 4, 0);
                evArg = 0.0f;
                --m_ui.m_fantomCount;
            }
            if (ts->m_behaviorType != 7)
                --spawnOffsetCount;
        }

        m_api->Send_Message(14, (dword)targetId, 0, g_eventFormatTargetFloat, (double)evArg);
        SHIP_API *updatedTargetEntity = (SHIP_API *)m_api->GetEntity((dword)targetId);
        if (updatedTargetEntity)
            g_gridStep = updatedTargetEntity->m_boxZ * 4.0f;
        if (g_gridStep <= 0.0f)
            g_gridStep = 3.0f;
        VEC3 tgtPos;
        tgtPos.x = tx;
        tgtPos.y = ty;
        tgtPos.z = tz;
        VEC3 outTarget;
        FindNearbyPoint(&outTarget, targetId, &tgtPos);
        g_gridStep = 3.0f;
        te->m_value[0] = outTarget.x;
        te->m_value[1] = 0.0f;
        te->m_value[2] = outTarget.z;
        m_renderService->UpdateEntityTransform((dword)targetId);
    }

    for (int li = 0; li < listCount; ++li)
    {
        int targetId = listA[li];
        int linkedTargetId = listB[li];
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
            m_api->Send_Message(1640, (dword)shipEntityId, 0, g_eventFormatShipSkyEvent, m_map.m_skyEvent.m_name);
        for (int j = 0; j < 8; ++j)
        {
            NAVIGATOR_SHIP_DATA *p = ship->m_abordageShips[j];
            if (p && p->m_entityId >= 0)
                m_api->Send_Message(1640, p->m_entityId, 0, g_eventFormatAbordageSkyEvent, m_map.m_skyEvent.m_name);
        }
    }

    if (m_map.m_skyEvent.m_state == 10 && m_map.m_coordinator)
    {
        int skillRoll = 2 * ship->GetSkill(0);
        float baseSkill = (float)skillRoll;
        skillRoll = rand() % 15;
        float spawnDistance = (float)((double)skillRoll + baseSkill + 18.0);
        int randomRoll = rand();
        int randomBias = randomRoll % 20 - 10;
        double spawnAngle = (double)randomBias * 0.1 - shipHeading + 1.5707963267948966;
        VEC3 spawnPos;
        spawnPos.x = (float)(cos(spawnAngle) * spawnDistance + pos.x);
        spawnPos.y = 0.0f;
        spawnPos.z = (float)(sin(spawnAngle) * spawnDistance + pos.z);
        m_map.m_coordinator->SetVec3(3, &spawnPos);
        dword coordinatorFlags = m_map.m_coordinator->GetInt(11);
        coordinatorFlags |= 4;
        m_map.m_coordinator->SetInt(11, coordinatorFlags);
    }
    m_map.m_selectedTargetId = -1;
    return 0;
}

int NAVIGATOR::CheckTargets(int ignoreId, VEC3 *pos)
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

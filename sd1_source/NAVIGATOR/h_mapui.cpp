#include <windows.h>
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

static double NavNormalizeAngle(double a)
{
    if (a >= NAV_TWO_PI)
        a -= (double)(int)(2 * (__int64)(a * 0.15915494309189535)) * NAV_PI;
    if (a < 0.0)
        a = (double)(int)(-2 * (__int64)(a * 0.15915494309189535)) * NAV_PI + a + NAV_TWO_PI;
    return a;
}

void NAVIGATOR::UpdateCompass()
{
    if (!m_ui.m_filterEnemies)
        return;

    m_service2->s27(27, 1);
    m_service2->s27(19, 2);
    m_service2->s27(20, 2);

    NAV_VERTEX tri[16];
    for (int i = 0; i < 3; ++i)
    {
        tri[i].color = 0x00FFFFFF;
        tri[i].color2 = 0xFF000000;
        tri[i].rhw = 0.5f;
        tri[i].z = 0.0f;
        tri[i].u = 0.0f;
        tri[i].v = 0.0f;
    }

    float v28 = (float)m_map.m_compassCenterX;
    float v30 = (float)m_map.m_compassCenterY;
    float v6 = m_ui.m_compassAngle - 1.0471976f;
    float v27;
    float v24 = (float)(cos(v6 + 0.034906585f) * 63.0 + v28);
    float v25 = (float)(sin(v6 + 0.034906585f) * 63.0 + v30);
    int v5 = 0;
    do
    {
        double v7 = v6 + 0.034906585f;
        v27 = v7;
        tri[1].x = v24;
        tri[1].y = v25;
        int c = v5 / 30;
        int color = ((c | (c << 8)) << 8) | c;
        tri[0].x = v28;
        tri[0].y = v30;
        tri[0].color = color;
        tri[1].color = color;
        tri[2].color = color;
        v24 = (float)(cos(v7) * 63.0 + v28);
        v25 = (float)(sin(v27) * 63.0 + v30);
        tri[2].x = v24;
        tri[2].y = v25;
        m_service2->s12(tri, m_map.m_whiteTexture);
        v6 = v27;
        v5 += 255;
    }
    while (v5 < 7650);

    float v9 = m_ui.m_compassAngle + 0.10471976f;
    if (v9 >= 6.283185307179586)
        v9 -= (double)(int)(2 * (__int64)(v9 * 0.15915494309189535)) * 3.141592653589793;
    if (v9 < 0.0f)
        v9 = v9 + (double)(int)(-2 * (__int64)(v9 * 0.15915494309189535)) * 3.141592653589793 + 6.283185307179586;
    int currentId = m_map.m_currentId;
    m_ui.m_compassAngle = (float)v9;
    NAV_ENTITY_OBJ * ent = (NAV_ENTITY_OBJ *)m_api->v40(currentId);
    if (ent)
    {
        float v26 = ent->m_screenX;
        float v31 = ent->m_screenZ;
        float v29 = ent->m_angle;
        int v13 = 0;
        if (m_map.m_targetCount > 0)
        {
            do
            {
                NAV_TARGET_RECORD * t = &m_map.m_targets[v13];
                NAV_ENTITY_OBJ * e = (NAV_ENTITY_OBJ *)m_api->v40((dword)t->id);
                if (e)
                {
                    float v16 = e->m_screenX;
                    float v17;
                    if (v16 - v26 == 0.0f)
                    {
                        v17 = 0.0;
                    }
                    else
                    {
                        float v19 = atan2((e->m_screenZ - v31) / (v16 - v26), 1.0);
                        if (v16 > v26)
                            v17 = 1.5707963267948966 - v19;
                        else
                            v17 = 4.71238898038469 - v19;
                    }
                    float v22 = v17 - 3.141592653589793;
                    if (v22 >= 6.283185307179586)
                        v22 -= (double)(int)(2 * (__int64)(v22 * 0.15915494309189535)) * 3.141592653589793;
                    if (v22 < 0.0f)
                        v22 = v22 + (double)(int)(-2 * (__int64)(v22 * 0.15915494309189535)) * 3.141592653589793 + 6.283185307179586;
                    float v23 = v22 - v29 + 1.5707963267948966;
                    if (v23 >= 6.283185307179586)
                        v23 -= (double)(int)(2 * (__int64)(v23 * 0.15915494309189535)) * 3.141592653589793;
                    if (v23 < 0.0f)
                        v23 = v23 + (double)(int)(-2 * (__int64)(v23 * 0.15915494309189535)) * 3.141592653589793 + 6.283185307179586;
                    if (fabs(v23 - (double)m_ui.m_compassAngle) < 0.05000000074505806 &&
                        m_map.m_targets[v13].m_70 < 0.2f)
                    {
                        m_map.m_targets[v13].m_70 = 1.0f;
                        m_service3->s01(aTarget2, 0, 0);
                    }
                }
                ++v13;
            }
            while (v13 < m_map.m_targetCount);
        }
    }
    m_service2->s27(27, 0);
}

int NAVIGATOR::ReduceMip(unsigned short * pixels)
{
    int result = 0;
    int row, col;
    for (int i = 0; i < 65024; i += 256)
    {
        int v1 = 0;
        for (int j = 0; j < 254; ++j)
        {
            unsigned short * v18 = pixels + 2 * (v1 + i);
            unsigned short * v4 = v18;
            int block[4];
            for (row = 0; row < 2; ++row)
            {
                unsigned short * v5 = v4;
                for (col = 0; col < 2; ++col)
                {
                    block[row * 2 + col] = *v5++;
                }
                v4 += 256;
            }
            int b = 0;
            int g = 0;
            int r = 0;
            for (row = 0; row < 2; ++row)
            {
                for (col = 0; col < 2; ++col)
                {
                    int c = block[row * 2 + col];
                    b += (c >> 11) & 0x1F;
                    g += (c >> 5) & 0x3F;
                    r += c & 0x1F;
                }
            }
            *v18 = (unsigned short)((r / 4) | (32 * ((g / 4) | ((b / 4) << 6))));
            v1 = j + 1;
        }
        result = i + 256;
    }
    return result;
}

int NAVIGATOR::LoadMap()
{
    DWORD bytesRead;
    strcpy(m_world.m_mapPath, aResourceDglmap);
    strcat(m_world.m_mapPath, m_world.m_mapName);
    strcat(m_world.m_mapPath, ".dlm");

    if (!_strcmpi(m_world.m_mapName, String2))
    {
        HANDLE file = CreateFileA(m_world.m_mapPath, GENERIC_READ,
                                  FILE_SHARE_READ, 0, OPEN_EXISTING,
                                  FILE_ATTRIBUTE_NORMAL, 0);
        if (file != INVALID_HANDLE_VALUE)
        {
            ReadFile(file, &m_world.m_mapGrid[0][0], sizeof(m_world.m_mapGrid), &bytesRead, 0);
            CloseHandle(file);
        }
        else
        {
            memset(&m_world.m_mapGrid[0][0], 0, sizeof(m_world.m_mapGrid));
            HANDLE out = CreateFileA(m_world.m_mapPath, GENERIC_WRITE,
                                     FILE_SHARE_READ, 0, CREATE_ALWAYS,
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
        NAV_ENTITY_OBJ * e = (NAV_ENTITY_OBJ *)m_api->v40((dword)m_world.m_islandEntityId);
        if (!e)
            return 0;

        float v9 = e->m_widthRadius > e->m_radius ? e->m_widthRadius : e->m_radius;
        m_world.m_worldScale = (v9 + v9) * 0.0041666669f;
        HANDLE file = CreateFileA(m_world.m_mapPath, GENERIC_READ,
                                  FILE_SHARE_READ, 0, OPEN_EXISTING,
                                  FILE_ATTRIBUTE_NORMAL, 0);
        if (file != INVALID_HANDLE_VALUE)
        {
            ReadFile(file, &m_world.m_mapGrid[0][0], sizeof(m_world.m_mapGrid), &bytesRead, 0);
            CloseHandle(file);
        }
        else
        {
            float v12 = m_world.m_worldScale * 0.5;
            int v25[2];
            v25[0] = e->m_shipClassId;
            v25[1] = -1;
            int v32[3];
            memset(v32, 0, sizeof(v32));
            NAV_VEC3 dir;
            dir.x = v12;
            dir.z = v12;
            dir.y = e->m_turnRate * 0.07692308f;
            int v24;
            int y = 0;
            byte * row = &m_world.m_mapGrid[0][0];
            for (; y < 256; ++y, row += 256)
            {
                float fy = (float)y;
                for (int x = 0; x < 256; ++x)
                {
                    row[x] = 0;
                    for (int v15 = 13; v15 > -13; --v15)
                    {
                        float v16 = (m_world.m_worldScale - m_world.m_worldScale * 256.0f) * 0.5;
                        NAV_VEC3 pos;
                        pos.x = (float)x * m_world.m_worldScale + v16;
                        pos.z = fy * m_world.m_worldScale + v16;
                        pos.y = (float)v15 * dir.y + e->m_waterLevel;
                        if (v15 == -12)
                            pos.y = e->m_waterLevel - dir.y * 12.0f + 0.05;
                        if (m_service2->s31(&pos, v32, &dir, &v24, 4, v25))
                        {
                            row[x] = (byte)(v15 + 17);
                            break;
                        }
                    }
                }
            }
            HANDLE out = CreateFileA(m_world.m_mapPath, GENERIC_WRITE,
                                     FILE_SHARE_READ, 0, CREATE_ALWAYS,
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
    strcpy(m_world.m_mapPath, aResourceDglmap_0);
    strcat(m_world.m_mapPath, m_world.m_mapName);
    strcat(m_world.m_mapPath, g_str_10015A3C);

    HANDLE exist = CreateFileA(m_world.m_mapPath, GENERIC_READ,
                               FILE_SHARE_READ, 0, OPEN_EXISTING,
                               FILE_ATTRIBUTE_NORMAL, 0);
    if (exist != INVALID_HANDLE_VALUE)
    {
        CloseHandle(exist);
        return 1;
    }
    HANDLE file = CreateFileA(m_world.m_mapPath, GENERIC_WRITE,
                              FILE_SHARE_READ, 0, CREATE_ALWAYS,
                              FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
        return 0;

    struct MAP_FILE_HEADER
    {
        int   size;
        int   width;
        int   height;
        int   levels;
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

    int texId = (int)m_168->s03(aLandTga);
    void * texData = m_168->s11((dword)texId);
    void * mem = malloc(hdr.size);
    if (!mem)
    {
        if (texData)
        {
            m_168->s09((dword)texId, (dword)texData);
            m_168->s08((dword)texId);
        }
        CloseHandle(file);
        return 0;
    }
    unsigned short * base = (unsigned short *)mem;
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
        unsigned short * tex = (unsigned short *)texData;
        int idx = 0;
        for (int row = 0; row < 256; ++row)
        {
            for (int x = 0; x < 256; ++x)
            {
                unsigned short pixel = tex[idx];
                int c = m_world.m_mapGrid[255 - row][x];
                int v = (c * (pixel & 0x1F) / 31) |
                        (32 * (((c * (pixel >> 11) / 31) << 6) |
                               (c * ((pixel >> 5) & 0x3F) / 31)));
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
            unsigned short * dest = base + dstOff;
            unsigned short * srcTop = base + srcOff;
            unsigned short * srcBot = base + srcOff + 2 * w;
            for (int row = 0; row < h; ++row)
            {
                if (w > 0)
                {
                    unsigned short * top = srcTop;
                    unsigned short * bot = srcBot;
                    unsigned short * out = dest;
                    for (int col = 0; col < w; ++col)
                    {
                        unsigned short a = top[0];
                        unsigned short b = top[1];
                        unsigned short c = bot[0];
                        unsigned short d = bot[1];
                        *out = (unsigned short)(
                            ((((a & 0x7E0) + (b & 0x7E0) + (c & 0x7E0) + (d & 0x7E0)) >> 2) & 0x7E0) +
                            ((((a & 0xF800) + (b & 0xF800) + (c & 0xF800) + (d & 0xF800)) >> 2) & 0xF800) +
                            ((((a & 0x1F) + (b & 0x1F) + (c & 0x1F) + (d & 0x1F)) >> 2) & 0x1F));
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
        m_168->s09((dword)texId, (dword)texData);
        m_168->s08((dword)texId);
    }
    free(mem);
    return 1;
}

void NAVIGATOR::SelectAmmo(char * name)
{
    if (!m_ui.m_currentShip)
        return;
    m_ui.m_ammoCounts[NAV_AMMO_CANNONBALLS] = m_ui.m_currentShip->GetItemCount(aCannonballs);
    m_ui.m_ammoCounts[NAV_AMMO_GRAPES] = m_ui.m_currentShip->GetItemCount(aGrapes);
    m_ui.m_ammoCounts[NAV_AMMO_KNIPPELS] = m_ui.m_currentShip->GetItemCount(aKnippels);
    m_ui.m_ammoCounts[NAV_AMMO_BOMBS] = m_ui.m_currentShip->GetItemCount(aBombs);

    int index = 0;
    while (index < 4 && _strcmpi(name, aCannonballs_0[index]))
        ++index;
    if (index >= 4)
        return;
    if (m_map.m_selectedAmmo != index && m_ui.m_ammoCounts[index] > 0)
    {
        m_map.m_selectedAmmo = index;
        m_api->v46(2028, (dword)m_ui.m_selectedAmmoType, 0,
                   aS_7, (dword)strlen(name) + 1, name);
        strcpy(m_ui.m_currentShip->m_name, aCannonballs_0[m_map.m_selectedAmmo]);
        NAVIGATOR_IDF idf;
        idf.Open(aResourceWorlds_10);
        int rec = idf.FindRecord(String1, name);
        flt_10015094 = (float)strtod(
            idf.GetField(rec, aFirerangeModif), 0);
        idf.Close();
    }
}

int NAVIGATOR::InitMapTexture(char *)
{
    strcpy(m_world.m_mapPath, aResourceDglmap_1);
    strcat(m_world.m_mapPath, m_world.m_mapName);
    strcat(m_world.m_mapPath, ".dlt");

    HANDLE file = CreateFileA(m_world.m_mapPath, GENERIC_READ,
                              FILE_SHARE_READ, 0, OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
        return 0;

    m_service2->s01(aT256x256Tf, &m_map.m_mapTextureId);
    if (m_map.m_mapTextureId < 0)
        return 0;

    int v19;
    int v18;
    void * lpBuffer;
    void * buf = m_service2->s03((dword)m_map.m_mapTextureId, &v19, &v18, &lpBuffer);
    if (!buf)
        return 0;

    DWORD bytesRead;
    ReadFile(file, &m_map.m_mapFileData, 0x14, &bytesRead, 0);
    ReadFile(file, buf, m_map.m_mapFileData, &bytesRead, 0);
    CloseHandle(file);
    m_map.m_worldToMapScaleY = m_map.m_viewBaseX1 / (m_map.m_worldToMapScale * 256.0f);
    m_service2->s04((dword)m_map.m_mapTextureId);
    m_service2->s05((dword)m_map.m_compassFanTexture, (dword)m_map.m_mapTextureId);
    return 1;
}

int NAVIGATOR::AddTarget(int id)
{
    if (!m_api->v40((dword)id))
        return 0;
    int v4 = m_map.m_targetCount;
    if (v4 >= 256)
        return 0;
    int v5 = 0;
    for (; v5 < v4; ++v5)
    {
        if (m_map.m_targets[v5].id == id)
            return 1;
    }
    m_map.m_targets[v4].id = id;
    m_map.m_targets[v4].color = -1;
    m_map.m_targets[v5].timer8 = 0;
    m_map.m_targets[v5].timerC = 0;
    m_map.m_targets[v5].flag64 = 0;
    m_map.m_targets[v5].flag68 = 0;
    m_map.m_targets[v5].timer10 = 0;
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
            memcpy(&m_map.m_targets[found], &m_map.m_targets[last],
                   sizeof(NAV_TARGET_RECORD));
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
    byte * cell = &m_world.m_mapGrid[0][0];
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
        const int & startX = pt[0] - 1;
        m_map.BuildPath(startX, pt[1], pt[0], pt[1]);
        m_map.MarkPath(255);
        m_map.AtTarget(i, 255, 254);
        result = m_map.MarkPath(0);
    }
    return result;
}

void NAVIGATOR::UpdateTargets(int delta)
{
    if (!_strcmpi(m_world.m_mapName, aOcean_6))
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
                    NAV_ENTITY_OBJ * e = (NAV_ENTITY_OBJ *)m_api->v40((dword)m_map.m_targets[idx].id);
                    if (e && !(e->m_flags & 0x48))
                    {
                        m_map.m_targets[idx].timerC += delta;
                        if (m_map.m_targets[idx].timerC >= 4000)
                            m_map.m_targets[idx].timerC = 4000;
                        m_map.m_targets[idx].timer8 += delta;
                        if (m_map.m_targets[idx].timer8 >= 4000)
                        {
                            m_map.m_targets[idx].timer8 = 4000;
                            if (m_map.m_targets[idx].flag64)
                                m_api->v84((dword)m_map.m_targets[idx].id, 2, 4096, 1);
                            m_map.m_targets[idx].flag64 = 1;
                            m_map.m_targets[idx].flag68 = 1;
                        }
                    }
                }
                ++idx;
            }
            while (idx < m_map.m_targetCount);
        }
    }

    NAV_ENTITY_OBJ * cur = (NAV_ENTITY_OBJ *)m_api->v40((dword)m_map.m_currentId);
    if (!cur)
        return;

    if (m_map.m_targets[idx].flag64 || m_ui.m_filterEnemies)
        m_api->v84((dword)m_map.m_targets[idx].id, 2, -4097, 2);
    m_map.m_targets[idx].flag64 = 0;
    int i = 0;
    if (m_map.m_targetCount > 0)
    {
        do
        {
            if (i != idx)
            {
                NAV_ENTITY_OBJ * e = (NAV_ENTITY_OBJ *)m_api->v40((dword)m_map.m_targets[i].id);
                if (e)
                {
                    if (e->m_flags & 8)
                    {
                        m_map.m_targets[i].timerC = 0;
                    }
                    else
                    {
                        int x0 = (int)(cur->m_screenX / m_map.m_worldToMapScale);
                        int y0 = (int)(cur->m_screenZ / m_map.m_worldToMapScale);
                        int x1 = (int)(e->m_screenX / m_map.m_worldToMapScale);
                        int y1 = (int)(e->m_screenZ / m_map.m_worldToMapScale);
                        int out[4];
                        out[1] = x1;
                        if (!m_map.CheckPoint(x0, y0, x1, y1, 32, 24, out))
                        {
                            if (m_map.m_targets[i].flag64)
                                m_api->v84((dword)m_map.m_targets[i].id, 2, -4097, 2);
                            m_map.m_targets[i].flag64 = 0;
                            m_map.m_targets[i].flag68 = 0;
                            m_map.m_targets[i].timer8 = 0;
                        }
                        if (out[0])
                            m_map.m_targets[i].timerC = 0;
                    }
                }
            }
            ++i;
        }
        while (i < m_map.m_targetCount);
    }
    return;
}

int NAVIGATOR::CanTarget(int id)
{
    if (id < 0)
        return 0;
    if (!m_ui.m_currentShip)
        return 0;
    NAV_ENTITY_OBJ * e = (NAV_ENTITY_OBJ *)m_api->v40((dword)id);
    if (!e)
        return 0;
    NAVIGATOR_SHIP_DATA * sd = e->m_shipData;
    if (!sd || IsFriendlyTarget(id))
        return 0;
    dword cat = sd->m_shipCategory;
    if (cat != 2 && cat != 0 && cat != 1)
        return 0;
    int v5 = sd->m_nation;
    int v6;
    int v7 = (v5 == 1 || (v6 = m_ui.m_currentShip->m_nation) == 1);
    if (!v7 && v5 == v6)
        return 0;
    if (sd->m_boardingFlags & 2)
    {
        dword * v8 = m_ui.m_currentShip->m_abordageResults;
        if (v7 || !v8 || v8[v5] == 2)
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
    NAV_ENTITY_OBJ * e = (NAV_ENTITY_OBJ *)m_api->v40((dword)id);
    if (!e)
        return 0;
    NAVIGATOR_SHIP_DATA * sd = e->m_shipData;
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
        results[i] = (int)m_service2->s28((dword)ids[i], &saved[i]);
        m_service2->s27((dword)ids[i], (dword)modes[i]);
    }
    m_service2->s27(27, 1);
    m_service2->s27(19, 2);
    m_service2->s27(20, 2);

    NAV_VERTEX quad[6];
    float cx = 0.0f;
    float cy = 0.0f;
    double angle = 0.0;
    double v69 = 0.0;
    double v74 = 0.0;
    float v64 = 0.0f;
    float v65 = 0.0f;
    float v66 = 0.0f;
    float v67 = 0.0f;
    float v75 = 0.0f;
    float v76 = 0.0f;
    float v77 = 0.0f;
    double v68 = 0.0;
    float v78 = 0.0f;
    float v79 = 0.0f;

    if (m_map.m_currentIndex >= 0)
    {
        NAV_ENTITY_OBJ * e = (NAV_ENTITY_OBJ *)m_api->v40((dword)m_map.m_targets[m_map.m_currentIndex].id);
        if (e)
        {
            double v8 = (double)e->m_angle + 3.141592653589793;
            v78 = e->m_screenX;
            v79 = e->m_screenZ;
            v68 = v8;
            v69 = cos(v8) / m_ui.m_zoom;
            v74 = sin(v8) / m_ui.m_zoom;
            double v10 = e->m_scaleY;
            double v11 = fabs(v10);
            if (v11 > 0.7853981633974483)
                v10 = v10 * 0.7853981633974483 / v11;
            v76 = (float)(0.7853981633974483 - v10);
            v75 = (float)(v10 + 0.7853981633974483);
            double v12 = e->m_scaleX;
            double v13 = fabs(v12);
            if (v13 > 0.7853981633974483)
                v12 = v12 * 0.7853981633974483 / v13;
            v67 = (float)(v12 + 0.7853981633974483);
            double v14 = (double)m_map.m_mapScaleFactor * 0.69006699;
            double v15 = v14 / m_world.m_worldScale;
            v64 = (float)((double)m_map.m_mapScaleFactor * 0.30292219 / m_world.m_worldScale);
            v65 = (float)((double)m_ui.m_uiScale / m_ui.m_zoom * 1.273239544735163);
            v77 = (float)m_map.m_compassCenterX;
            v66 = (float)(v65 * v15);
            float v60 = v77 - v66 * v76;
            float v61 = v77 - (v65 * v76 + v65 * v76);
            double v16 = (double)m_map.m_compassCenterY;
            double v17 = v65 * v64;
            v64 = (float)v17;
            double v18 = v17 * v76;
            float v63 = (float)(v16 - v18);
            float v62 = (float)(v18 + v16);
            float v58 = v77 - 64.0f + 7.0f;
            BuildQuadU(v60, v61, v62, v63, 0.0f, 1.0f, 1.0f, 0.0f, quad, v58);
            m_service2->s12(quad, (dword)g_babaTopTexture);
            m_service2->s12(&quad[3], (dword)g_babaTopTexture);

            double v19 = (double)m_map.m_compassCenterX;
            v60 = (float)(v66 * v75 + v19);
            v61 = (float)(v65 * v75 + v65 * v75 + v19);
            double v20 = (double)m_map.m_compassCenterY;
            double v21 = v64 * v75;
            v63 = (float)(v20 - v21);
            v62 = (float)(v21 + v20);
            float v59 = (float)(v19 + 64.0 - 7.0);
            BuildQuadU2(v60, v61, v62, v63, 0.0f, 1.0f, 1.0f, 0.0f, quad, v59);
            m_service2->s12(quad, (dword)g_babaTopTexture);
            m_service2->s12(&quad[3], (dword)g_babaTopTexture);

            double v22 = (double)m_map.m_compassCenterX;
            double v23 = v64 * v67;
            v60 = (float)(v22 - v23);
            v61 = (float)(v23 + v22);
            double v24 = (double)m_map.m_compassCenterY;
            v63 = (float)(v65 * v67 * 4.0 + v24);
            v62 = (float)(v66 * v67 + v24);
            BuildQuadRot(v60, v61, v62, v63, 0.0f, 1.0f, 1.0f, 0.0f, quad,
                         (int)(v24 + 64.0 - 7.0));
            m_service2->s12(quad, (dword)g_babaBottomTexture);
            m_service2->s12(&quad[3], (dword)g_babaBottomTexture);
        }
    }

    if (m_map.m_targetCount > 0)
    {
        int idx = 0;
        NAV_TARGET_RECORD * t = m_map.m_targets;
        do
        {
            if (!m_map.m_trackTargets || t->timerC < 4000)
            {
                NAV_ENTITY_OBJ * e = (NAV_ENTITY_OBJ *)m_api->v40((dword)t->id);
                if (!e)
                {
                    RemoveTarget(t->id);
                    m_service2->s27(27, 0);
                }
                else
                {
                    double v28 = e->m_screenX;
                    double v65t;
                    if (m_map.m_showCompass)
                    {
                        double v67t = -(v28 - v78);
                        double v66t = (double)e->m_screenZ - v79;
                        double v64t = (double)m_map.m_worldToMapScale * 2.02;
                        v28 = (v66t * v74 + v67t * v69) / v64t;
                        v65t = (v67t * v74 - v66t * v69) / v64t;
                    }
                    else
                    {
                        v65t = e->m_screenZ;
                    }
                    double radius = (double)m_map.m_compassRadius * 0.94;
                    if (v65t * v65t + v28 * v28 <= radius * radius)
                    {
                        float v29 = m_map.m_viewVelX;
                        float v30 = m_map.m_viewVelY;
                        float v32 = m_map.m_viewVelW;
                        float v62t = m_map.m_viewVelZ;
                        float v64t2 = (float)((double)m_map.m_compassCenterX + v28);
                        float v61t = v30;
                        double v31 = (double)m_map.m_compassCenterY;
                        double v66t2 = v31 - v65t;
                        if (t->id == m_map.m_fortId)
                        {
                            v61t = v30 * 3.0f;
                            v62t = v62t * 3.0f;
                        }
                        else
                        {
                            v61t = v30 * 7.5f;
                            v62t = v62t * 4.5f;
                        }
                        double v37;
                        if (idx == m_map.m_currentIndex)
                            v37 = 0.0;
                        else
                            v37 = v68 + 3.141592653589793 - e->m_angle;
                        float v67c = (float)cos(v37);
                        float v57 = (float)sin(v37);
                        BuildRotatedQuad(v29, v61t, v62t, v32, v64t2,
                                         (float)v66t2, v67c, v57, quad);
                        NAV_ENTITY_OBJ * e2 = (NAV_ENTITY_OBJ *)m_api->v40((dword)t->id);
                        int color;
                        if (e2)
                        {
                            NAVIGATOR_SHIP_DATA * sd = e2->m_shipData;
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
                        if (e->m_flags & 8)
                            tex = m_map.m_objectLandTexture;
                        m_map.m_targetMarkerTexture = tex;
                        if (m_ui.m_filterEnemies)
                        {
                            int cc = (int)(t->m_70 * 255.0);
                            int v45 = ((cc | (cc << 8)) << 8) | cc;
                            for (int k = 0; k < 5; ++k)
                                quad[k].color = (dword)v45;
                        }
                        m_service2->s12(quad, (dword)m_map.m_targetMarkerTexture);
                        m_service2->s12(&quad[2], (dword)m_map.m_targetMarkerTexture);
                    }
                }
            }
            ++idx;
            ++t;
        }
        while (idx < m_map.m_targetCount);
    }

    if (m_map.m_coordinator)
    {
        double v48 = m_map.m_coordinator->GetValue(1);
        float r[4];
        r[0] = -1.0f; r[1] = 1.0f; r[2] = 1.0f; r[3] = -1.0f;
        float s[4];
        s[0] = -1.0f; s[1] = -1.0f; s[2] = 1.0f; s[3] = 1.0f;
        double v49 = v68 - v48 + 3.141592653589793;
        double c49 = cos(v49);
        double s49 = sin(v49);
        for (int k = 0; k < 4; ++k)
        {
            double v53 = r[k] * 0.0635;
            double v54 = s[k] * 0.0635;
            double y = v54 * c49 - v53 * s49;
            m_map.m_compassVerts[k].x =
                (float)((v54 * s49 + v53 * c49) * 800.0 + (double)m_map.m_compassCenterX);
            m_map.m_compassVerts[k].y =
                (float)(y * 800.0 + (double)m_map.m_compassCenterY);
        }
        memcpy(&m_map.m_compassVerts[4], &m_map.m_compassVerts[0],
               sizeof(NAV_VERTEX));
        m_service2->s12(&m_map.m_compassVerts[0], (dword)m_map.m_windTexture);
        m_service2->s12(&m_map.m_compassVerts[2], (dword)m_map.m_windTexture);
    }

    for (int j = 0; j < 4; ++j)
    {
        if (!results[j])
            m_service2->s27((dword)ids[j], (dword)saved[j]);
    }
    return (int)m_service2->s27(27, 0);
}

int NAVIGATOR::SendTargetEvent(NAV_EVENT_PACKET * data, int, int)
{
    struct NAV_EVENT_BUFFER
    {
        MESSAGE m_message;
        dword   m_words[(0x800 - sizeof(MESSAGE)) / sizeof(dword)];
    };
    int id = (int)m_api->v42(aPlane_0, 0);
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
                NAV_TARGET_RECORD * t = &m_map.m_targets[i];
                if (IsFriendlyTarget(t->id) && m_ui.m_showFriendlyNames &&
                    t->id != m_map.m_currentId)
                {
                    NAV_ENTITY_OBJ * e = (NAV_ENTITY_OBJ *)m_api->v40((dword)id);
                    packet.m_message.head.source = (dword)t->id;
                    if (e)
                        e->ProcessMessage(&packet.m_message);
                }
            }
        }
        else if (m_map.m_selectedTargetId >= 0)
        {
            NAV_ENTITY_OBJ * e = (NAV_ENTITY_OBJ *)m_api->v40((dword)id);
            packet.m_message.head.source = (dword)m_map.m_selectedTargetId;
            if (e)
                return (int)e->ProcessMessage(&packet.m_message);
        }
    }
}

static bool NavIsBadFloat(float v)
{
    return !(v >= -3.402823466e38f && v <= 3.402823466e38f);
}

NAV_VEC3 * NAVIGATOR::FindNearbyPoint(NAV_VEC3 * out, int id, NAV_VEC3 * locate)
{
    float lx = locate->x;
    float ly = locate->y;
    float lz = locate->z;
    int islandId = (int)m_api->v42(aIsland_0, 0);
    int fortId = (int)m_api->v42(aFort_0, 0);
    int ids[3];
    ids[0] = islandId;
    ids[1] = fortId;
    ids[2] = -1;
    if (islandId >= 0)
        m_service2->s37((dword)islandId);
    if (fortId >= 0)
        m_service2->s37((dword)fortId);

    if (flt_10015088 <= 0.0f)
        throw aGridStep0;
    if (NavIsBadFloat(flt_10015088))
        throw aGridStepIsNan;
    if (NavIsBadFloat(lx))
        throw aLocateXIsNan;
    if (NavIsBadFloat(ly))
        throw aLocateYIsNan;
    if (NavIsBadFloat(lz))
        throw aLocateZIsNan;

    int v11 = 1;
    int v23 = 1;
    int v12 = 0;
    NAV_VEC3 pos;
    dword v33[3];
    NAV_VEC3 ray;
    int v22 = 0;
    float half = flt_10015088 * 0.5f - 0.0099999998f;
    ray.x = half;
    ray.z = half;
    ray.y = 15.0f;
    for (;;)
    {
        if (v12 > 0xFFFF)
            throw a65535;
        int v25 = v12 + 1;
        pos.x = lx;
        pos.y = ly;
        pos.z = lz;
        memset(v33, 0, sizeof(v33));
        if (!m_service2->s31(&pos, v33, &ray, &v22, 5, ids))
        {
            if (CheckTargets(id, &pos))
                goto found;
        }
        int v14 = 2 * v11;
        if (v11 >= 0)
        {
            float a4 = (float)v23;
            do
            {
                pos.x = (float)(lx - a4 * flt_10015088);
                pos.z = (float)(lz - (double)(v14 - v11) * flt_10015088);
                if (!m_service2->s31(&pos, v33, &ray, &v22, 5, ids))
                {
                    if (CheckTargets(id, &pos))
                        goto found;
                }
                pos.x = (float)(a4 * flt_10015088 + lx);
                if (!m_service2->s31(&pos, v33, &ray, &v22, 5, ids))
                {
                    if (CheckTargets(id, &pos))
                        goto found;
                }
            }
            while (--v14 >= 0);
        }
        int v17 = 1;
        int v18 = 2 * v11 + 1;
        if (v18 > 1)
        {
            float a4 = (float)v23;
            do
            {
                pos.x = (float)(lx - (double)(v17 - v11) * flt_10015088);
                pos.z = (float)(lz - a4 * flt_10015088);
                if (!m_service2->s31(&pos, v33, &ray, &v22, 5, ids))
                {
                    if (CheckTargets(id, &pos))
                        goto found;
                }
                pos.z = (float)(a4 * flt_10015088 + lz);
                if (!m_service2->s31(&pos, v33, &ray, &v22, 5, ids))
                {
                    if (CheckTargets(id, &pos))
                        goto found;
                }
            }
            while (++v17 < v18);
        }
        v12 = v25;
        v23 = ++v11;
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
    NAVIGATOR_SHIP_DATA * ship = m_ui.m_currentShip;
    if (!ship)
        return 0;

    float shipAngle0 = ship->m_speed;
    NAV_VEC3 pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    float v12 = 0.0f;
    NAV_ENTITY_OBJ * worldEnt = (NAV_ENTITY_OBJ *)m_api->v40((dword)m_world.m_islandEntityId);
    if (worldEnt)
    {
        if (m_ui.m_viewMap.m_mode == 2)
        {
            pos.x = m_ui.m_camX;
            v12 = m_ui.m_camZ;
        }
        else
        {
            double dist = sqrt((double)worldEnt->m_widthRadius * worldEnt->m_widthRadius +
                               (double)worldEnt->m_radius * worldEnt->m_radius) + 10.0;
            pos.x = (float)(cos((double)angleParam) * dist);
            v12 = (float)(sin((double)angleParam) * dist);
        }
    }
    else
    {
        v12 = pos.z;
    }
    pos.x = (float)(int)(pos.x / flt_10015088) * flt_10015088;
    pos.z = (float)(int)(v12 / flt_10015088) * flt_10015088;

    NAV_ENTITY_OBJ * cur = (NAV_ENTITY_OBJ *)m_api->v40((dword)m_map.m_currentId);
    if (!cur)
        return 0;

    double evInit = (m_ui.m_viewMap.m_mode == 2) ? 0.0 : 0.1;
    m_api->v46(14, (dword)m_map.m_currentId, 0, g_str_10015BE8, evInit);
    cur = (NAV_ENTITY_OBJ *)m_api->v40((dword)m_map.m_currentId);
    if (cur)
        flt_10015088 = cur->m_radius * 4.3000002f;
    if (flt_10015088 <= 0.0f)
        flt_10015088 = 3.0f;

    NAV_VEC3 out;
    FindNearbyPoint(&out, m_map.m_currentId, &pos);
    pos = out;
    flt_10015088 = 3.0f;
    cur->m_worldX = pos.x;
    cur->m_worldY = 0.0f;
    cur->m_worldZ = pos.z;

    float angle100 = 0.0f;
    int mode = m_ui.m_viewMap.m_mode;
    if (mode == 1 || mode == 2)
    {
        float dx = pos.x - m_ui.m_camX;
        double a;
        if (dx == 0.0f)
            a = 0.0;
        else
        {
            a = atan2(((double)pos.z - m_ui.m_camZ) / dx, 1.0);
            if (dx < 0.0f)
                a = 4.71238898038469 - a;
            else
                a = 1.5707963267948966 - a;
        }
        double norm = NavNormalizeAngle(a - NAV_PI);
        if (mode == 1)
            angle100 = (float)norm;
        else
            angle100 = (float)(norm + NAV_PI);
    }
    cur->m_angle = angle100;
    m_service2->s37((dword)m_map.m_currentId);

    int shipClassId = (int)m_api->v05(aShip, 0);
    int friendlyCount = 0;
    if (m_map.m_targetCount > 0)
    {
        for (int t = 0; t < m_map.m_targetCount; ++t)
        {
            if (m_map.m_targets[t].id != m_map.m_currentId &&
                IsFriendlyTarget(m_map.m_targets[t].id))
                ++friendlyCount;
        }
    }
    int remaining = m_map.m_targetCount - friendlyCount - 1;
    int r39 = rand() % 20;
    float defaultAngleOffset = (float)((double)(r39 - 10) - 18.0);
    if (m_map.m_skyEvent.m_state == 3 || m_map.m_skyEvent.m_state == 4)
    {
        int v41 = ship->m_shipType;
        float tmp = -flt_1001508c - (float)(rand() % 6);
        defaultAngleOffset = tmp -
            (float)ship->GetSkill(0) * 0.25f -
            (float)((13 - v41) / 4) -
            (float)remaining * 0.33333334f;
    }
    float angleJitter = (((float)(rand() % 10) - 5.0f) * 0.1f + 0.1f) *
                        3.141592653589793f;
    if (fabs(angleJitter) < 0.1700000017881393f)
        angleJitter = (float)(rand() % 2 + 1) * 0.17f;

    float camX = m_ui.m_camX;
    double angleBase = (double)camX + NAV_PI;
    float cosBase = (float)cos(angleBase);
    float sinBase = (float)sin(angleBase);
    float v96 = (float)((double)(rand() % 40 - 20) * 0.050000001 * NAV_PI + camX);
    m_map.m_coordinator->c12(1, v96);

    int pendingId = -1;
    int listCount = friendlyCount;
    int countV116 = 0;
    int v117 = 0;
    int listA[256];
    int listB[256];
    memset(listA, 0, sizeof(listA));
    memset(listB, 0, sizeof(listB));

    for (int ti = 0; ti < m_map.m_targetCount; ++ti)
    {
        int targetId = m_map.m_targets[ti].id;
        if (targetId == m_map.m_currentId)
            continue;
        NAV_ENTITY_OBJ * te = (NAV_ENTITY_OBJ *)m_api->v40((dword)targetId);
        if (!te || te->m_shipClassId != shipClassId)
            continue;
        NAVIGATOR_SHIP_DATA * ts = te->m_shipData;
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
            double a = -(double)angle100 - 1.5707963267948966;
            double off = (double)v117-- * flt_10015090;
            tx = (float)(cos(a) * off + tx);
            tz = (float)(sin(a) * off + tz);
            if (mode == 2)
                evArg = 0.0f;
            te->m_angle = angle100;
        }
        else
        {
            float v49;
            if (!ts->m_shipCategory)
                v49 = -(float)(rand() % 15) - flt_1001508c;
            else
                v49 = 0.0f;
            bool isType7 = (ts->m_behaviorType == 7);
            double v52 = (double)cosBase - ((double)angle100 + 1.5707963267948966);
            float v122 = (float)(cos(v52) * v49);
            float v121 = (float)(sin(v52) * v49);
            baseX = baseX + v122;
            baseZ = baseZ + v121;
            te->m_angle = defaultAngleOffset;
            if (isType7)
            {
                baseX = (float)(rand() % 5) + m_ui.m_camX - 2.0f;
                baseZ = (float)(rand() % 5) + m_ui.m_camZ - 2.0f;
                te->m_angle = (float)(rand() % 7 - 3) + angle100 + (float)NAV_PI;
            }
            if (m_map.m_skyEvent.m_state == 9)
            {
                int r54 = rand();
                baseX += (float)(r54 % 10 - 5) + (float)(r54 % 10 - 5) + v122;
                int r55 = rand();
                baseZ += (float)(r55 % 10 - 5) + (float)(r55 % 10 - 5) + v121;
                int r56 = rand();
                te->m_angle = (float)(r56 % 7 - 3) + angle100 + (float)NAV_PI;
            }
            tx = baseX;
            tz = baseZ;
            float v57 = (float)((double)countV116 * flt_10015090);
            float v99 = v57 * cosBase;
            tx = v57 * sinBase + baseX;
            tz = v99 + baseZ;
            if (m_ui.m_cameraActive || dword_10015148[0] == 1 ||
                dword_10015148[0] != (int)ts->m_nation || isType7 ||
                m_ui.m_fantomCount <= 0)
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
                int v60 = rand() % 7;
                m_map.m_selectedTargetId = targetId;
                te->m_angle = (float)(v60 - 3) + angle100 + (float)NAV_PI;
                NAV_EVENT_PACKET * v63 = (NAV_EVENT_PACKET *)m_api->v47(2007,
                                        (dword)targetId, (dword)m_id,
                                        aLl, 2, (dword)m_map.m_fortId);
                SendTargetEvent(v63, 4, 0);
                evArg = 0.0f;
                --m_ui.m_fantomCount;
            }
            if (ts->m_behaviorType != 7)
                --countV116;
        }

        m_api->v46(14, (dword)targetId, 0, g_str_10015BF8, (double)evArg);
        NAV_ENTITY_OBJ * te2 = (NAV_ENTITY_OBJ *)m_api->v40((dword)targetId);
        if (te2)
            flt_10015088 = te2->m_radius * 4.0f;
        if (flt_10015088 <= 0.0f)
            flt_10015088 = 3.0f;
        NAV_VEC3 tgtPos;
        tgtPos.x = tx;
        tgtPos.y = ty;
        tgtPos.z = tz;
        NAV_VEC3 outTarget;
        FindNearbyPoint(&outTarget, targetId, &tgtPos);
        flt_10015088 = 3.0f;
        te->m_worldX = outTarget.x;
        te->m_worldY = 0.0f;
        te->m_worldZ = outTarget.z;
        m_service2->s37((dword)targetId);
    }

    for (int li = 0; li < listCount; ++li)
    {
        int v88 = listA[li];
        int v93 = listB[li];
        m_map.m_selectedTargetId = v88;
        NAV_EVENT_PACKET * v76 = (NAV_EVENT_PACKET *)m_api->v47(2007, (dword)v88, (dword)m_id,
                                            aLl_0, 2, (dword)v93);
        if (m_map.m_skyEvent.m_state != 9)
            SendTargetEvent(v76, 2, 0);
    }

    if (m_ui.m_currentShip && m_map.m_skyEvent.m_flags)
    {
        int id1 = m_ui.m_currentShip->m_entityId;
        if (id1 >= 0)
            m_api->v46(1640, (dword)id1, 0, g_str_10015C00,
                       m_map.m_skyEvent.m_name);
        for (int j = 0; j < 8; ++j)
        {
            NAVIGATOR_SHIP_DATA * p = ship->m_abordageShips[j];
            if (p && p->m_entityId >= 0)
                m_api->v46(1640, p->m_entityId, 0, g_str_10015C04,
                           m_map.m_skyEvent.m_name);
        }
    }

    if (m_map.m_skyEvent.m_state == 10 && m_map.m_coordinator)
    {
        int v109 = 2 * ship->GetSkill(0);
        float v114 = (float)v109;
        v109 = rand() % 15;
        float v98 = (float)((double)v109 + v114 + 18.0);
        int v80 = rand();
        int v109b = v80 % 20 - 10;
        double v82 = (double)v109b * 0.1 - angle100 + 1.5707963267948966;
        NAV_VEC3 tmp;
        tmp.x = (float)(cos(v82) * v98 + pos.x);
        tmp.y = 0.0f;
        tmp.z = (float)(sin(v82) * v98 + pos.z);
        m_map.m_coordinator->c16(3, &tmp);
        dword v85 = m_map.m_coordinator->c13(11);
        v85 |= 4;
        m_map.m_coordinator->c14(11, v85);
    }
    m_map.m_selectedTargetId = -1;
    return 0;
}

int NAVIGATOR::CheckTargets(int a2, NAV_VEC3 * pos)
{
    int v4 = 0;
    if (m_map.m_targetCount > 0)
    {
        do
        {
            NAV_ENTITY_OBJ * e = (NAV_ENTITY_OBJ *)m_api->v40((dword)m_map.m_targets[v4].id);
            if (e)
            {
                m_map.m_targets[v4].m_14 = e->m_worldX;
                m_map.m_targets[v4].m_18 = e->m_worldZ;
                m_map.m_targets[v4].m_74 = e->m_radius + e->m_radius;
                if (m_map.m_targets[v4].m_74 <= 0.0f)
                    m_map.m_targets[v4].m_74 = 1.5f;
            }
            ++v4;
        }
        while (v4 < m_map.m_targetCount);
    }
    int count = m_map.m_targetCount;
    float px = pos->x;
    float pz = pos->z;
    float scale = flt_10015088 * 0.5f;
    for (int i = 0; i < count; ++i)
    {
        if (m_map.m_targets[i].id != a2 && m_map.m_targets[i].id != m_map.m_fortId)
        {
            float dz = pz - m_map.m_targets[i].m_18;
            float dx = px - m_map.m_targets[i].m_14;
            float r = scale + m_map.m_targets[i].m_74;
            if (dx * dx + dz * dz < r * r * 1.1f)
                return 0;
        }
    }
    return 1;
}

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"

NAVIGATOR_MAP::NAVIGATOR_MAP()
{
    m_grid = 0;
    m_width = 0;
    m_height = 0;
    m_valid = 0;
}

int NAVIGATOR_MAP::InitMap(byte * grid, int w, int h)
{
    m_width = w;
    m_grid = grid;
    m_height = h;
    if (grid)
        m_valid = 1;
    return (int)grid;
}

NAV_POINT * __stdcall NextDir(NAV_POINT * out, NAV_POINT * a, NAV_POINT * b,
                              int turn)
{
    int ax = a->x;
    int ay = a->y;
    int bx = b->x;
    int by = b->y;
    int dir;
    if (by == ay)
    {
        dir = (bx >= ax) ? 3 : 7;
    }
    else if (by > ay)
    {
        if (bx < ax)
            dir = 6;
        else
            dir = (bx <= ax) + 4;
    }
    else
    {
        if (bx < ax)
            dir = 0;
        else
            dir = (bx > ax) + 1;
    }
    if (turn)
    {
        ++dir;
        if (dir >= 7)
            dir = 0;
    }
    else if (dir <= 0)
        dir = 7;
    else
        --dir;
    out->x = ax + g_dirs[dir][0];
    out->y = ay + g_dirs[dir][1];
    return out;
}

NAV_POINT * NAVIGATOR_MAP::StepDir(NAV_POINT * out, NAV_POINT * a,
                                   NAV_POINT * b, int turn)
{
    int v5 = a->y;
    int v7 = a->x;
    int v8 = b->x;
    int v9 = b->y;
    int v10;
    if (v9 >= v5)
    {
        if (v9 <= v5)
        {
            v10 = (v8 >= v7) ? 3 : 7;
        }
        else
        {
            if (v8 < v7)
                v10 = 6;
            else
                v10 = (v8 <= v7) + 4;
        }
    }
    else
    {
        if (v8 < v7)
            v10 = 0;
        else
            v10 = (v8 > v7) + 1;
    }
    int v27 = 0;
    int v26 = m_width;
    int v13 = 0;
    int v14 = 0;
    if (turn)
    {
        while (1)
        {
            if ((unsigned int)++v10 >= 7)
                v10 = 0;
            v13 = v7 + g_dirs[v10][0];
            v14 = v5 + g_dirs[v10][1];
            int v15 = m_width / 2 + v13;
            if (v15 < 0 || v15 >= v26)
                break;
            int v16 = v14 + m_height / 2;
            if (v16 < 0 || v16 >= m_height || !m_grid[v16 * m_width + v15])
                break;
            if (++v27 >= 8)
            {
                out->x = v7 + g_dirs[v10][0];
                out->y = a->y + g_dirs[v10][1];
                return out;
            }
        }
    }
    else
    {
        int v17 = m_width / 2;
        while (1)
        {
            if (v10)
                --v10;
            else
                v10 = 7;
            v13 = v7 + g_dirs[v10][0];
            v14 = v5 + g_dirs[v10][1];
            int v18 = v17 + v13;
            if (v18 < 0 || v18 >= v26)
                break;
            int v19 = v14 + m_height / 2;
            if (v19 < 0 || v19 >= m_height || !m_grid[v19 * m_width + v18])
                break;
            v7 = a->x;
            if (++v27 >= 8)
            {
                out->x = v7 + g_dirs[v10][0];
                out->y = a->y + g_dirs[v10][1];
                return out;
            }
        }
    }
    out->x = v13;
    out->y = v14;
    return out;
}

NAV_POINT * NAVIGATOR_MAP::StepToClear(NAV_POINT * out, NAV_POINT * a)
{
    NAV_POINT v26;
    v26.x = a->x - 1;
    v26.y = a->y - 1;
    NAV_POINT v23;
    StepDir(&v23, a, &v26, 1);
    int v7 = m_width;
    int v24 = v23.x;
    int v25 = v23.y;
    int v8 = v7 / 2 + v24;
    if (v8 >= 0 && v8 < v7)
    {
        int v28 = m_height;
        int v9 = v28 / 2 + v25;
        if (v9 >= 0 && v9 < v28 && m_grid[v9 * v7 + v8])
        {
            NAV_POINT v27[8];
            for (int i = 0; i < 8; ++i)
                v27[i] = *a;
            int v22 = 128;
            while (1)
            {
                int v13 = 0;
                while (1)
                {
                    v27[v13].x += g_dirs[v13][0];
                    v27[v13].y += g_dirs[v13][1];
                    int v15 = v27[v13].y;
                    int v16 = v27[v13].x + v7 / 2;
                    if (v16 < 0 || v16 >= v7)
                        break;
                    int v17 = v28 / 2 + v15;
                    if (v17 < 0 || v17 >= v28 || !m_grid[v17 * v7 + v16])
                        break;
                    if (++v13 >= 8)
                    {
                        if (--v22 <= 0)
                        {
                            out->x = v24;
                            out->y = v25;
                            return out;
                        }
                        break;
                    }
                }
                if (v13 < 8)
                {
                    out->x = v27[v13].x;
                    out->y = v27[v13].y;
                    return out;
                }
            }
        }
    }
    out->x = v24;
    out->y = v25;
    return out;
}

int NAVIGATOR_MAP::BuildPath(int a2, int a3, int a4, int a5)
{
    if (!m_valid)
        return 0;
    m_temp[0].x = a2;
    m_temp[0].y = a3;
    NAV_POINT cur;
    cur.x = a2;
    cur.y = a3;
    NAV_POINT target;
    target.x = a4;
    target.y = a5;
    int v7 = 1;
    int index = 1;
    while (1)
    {
        NAV_POINT nxt;
        StepDir(&nxt, &cur, &target, 1);
        if (nxt.x == cur.x && nxt.y == cur.y)
            return 0;
        m_temp[index].x = nxt.x;
        m_temp[index].y = nxt.y;
        NAV_POINT nt;
        NextDir(&nt, &cur, &nxt, 0);
        target = nt;
        ++v7;
        ++index;
        cur = nxt;
        if (nxt.x == a2 && nxt.y == a3)
            break;
        if (v7 >= 2048)
        {
            m_tempCount = 2048;
            return 0;
        }
    }
    m_tempCount = v7;
    return 1;
}

int NAVIGATOR_MAP::MarkPath(char value)
{
    int width = m_width;
    int count = m_tempCount;
    int result = m_height / 2;
    if (count > 0)
    {
        byte * grid = m_grid;
        NAV_POINT * p = m_temp;
        do
        {
            int x = p->x;
            int y = result + p->y;
            ++p;
            --count;
            grid[x + width * y + width / 2] = (byte)value;
        }
        while (count);
    }
    return result;
}

int NAVIGATOR_MAP::AtTarget(char a2, char a3, char a4)
{
    int result = m_height;
    if (result > 0)
    {
        int v6 = m_width;
        int rowOffset = 0;
        for (int i = result; ; --i)
        {
            BOOL v8 = 0;
            int col = 0;
            int v7 = rowOffset;
            if (v6 > 0)
            {
                while (1)
                {
                    if (!v8)
                    {
                        if (m_grid[rowOffset + col - 1] == (byte)a3 &&
                            m_grid[v7] == (byte)a4)
                            v8 = 1;
                    }
                    if (m_grid[v7] == (byte)a3 && !m_grid[v7 + 1])
                        v8 = !v8;
                    if (v8)
                        m_grid[v7] = (byte)a2;
                    v6 = m_width;
                    ++col;
                    ++v7;
                    if (col >= v6)
                        break;
                }
            }
            rowOffset += v6;
            result = i - 1;
            if (i == 1)
                return result;
        }
    }
    return result;
}

int NAVIGATOR_MAP::Offscreen(char target, int * out)
{
    int width = m_width;
    int height = m_height;
    int halfW = width / 2;
    int halfH = height / 2;
    int row = 0;
    int offset = 0;
    if (height <= 0)
        return 0;
    while (1)
    {
        int col = 0;
        if (width > 0)
        {
            do
            {
                if (m_grid[offset + col] == (byte)target)
                {
                    out[1] = row - halfH;
                    *out = col - halfW;
                    return 1;
                }
                ++col;
            }
            while (col < width);
        }
        ++row;
        offset += width;
        if (row >= height)
            return 0;
    }
}

int NAVIGATOR_MAP::LineClear(int a2, int a3, int a4, int a5)
{
    int v6 = a4 - a2;
    int v7 = 0;
    int v9 = a5 - a3;
    int v21 = a3;
    int v23 = (a4 == a2) ? 0 : (v6 <= 0 ? -1 : 1);
    int v17 = v9 ? (v9 <= 0 ? -1 : 1) : 0;
    int v19 = abs(v6);
    int v20 = abs(v9);
    int v11 = (v19 <= v20) ? v20 : v19;
    if (v11 >= 2048)
        v11 = 2048;
    int v12 = 0;
    int v18 = 0;
    if (v11 <= 0)
        return 1;
    int v22 = m_width;
    int v13 = a2 + v22 / 2;
    while (1)
    {
        if (v13 >= 0 && v13 < v22)
        {
            int v14 = v21 + m_height / 2;
            if (v14 >= 0 && v14 < m_height && m_grid[v14 * v22 + v13])
                break;
        }
        v7 += v19;
        v12 += v20;
        if (v7 > v11)
        {
            v7 -= v11;
            v13 += v23;
        }
        if (v12 > v11)
        {
            v12 -= v11;
            v21 += v17;
        }
        if (++v18 >= v11)
            return 1;
    }
    return 0;
}

int NAVIGATOR_MAP::LineClearTarget(int target, int a3, int a4, int a5, int a6)
{
    int v6 = a5 - a3;
    int v7 = 0;
    int v9 = a6 - a4;
    int v22 = a4;
    int v17 = (a5 == a3) ? 0 : (v6 <= 0 ? -1 : 1);
    int v18 = v9 ? (v9 <= 0 ? -1 : 1) : 0;
    int v20 = abs(v6);
    int v21 = abs(v9);
    int v11 = (v20 <= v21) ? v21 : v20;
    if (v11 >= 2048)
        v11 = 2048;
    int v12 = 0;
    int v19 = 0;
    if (v11 <= 0)
        return 1;
    int v24 = m_width;
    int v13 = a3 + v24 / 2;
    while (1)
    {
        byte v23;
        if (v13 < 0 || v13 >= v24)
            v23 = 0;
        else
        {
            int v14 = v22 + m_height / 2;
            if (v14 < 0 || v14 >= m_height)
                v23 = 0;
            else
                v23 = m_grid[v14 * v24 + v13];
        }
        if (v23 == (byte)target)
            break;
        v7 += v20;
        v12 += v21;
        if (v7 > v11)
        {
            v7 -= v11;
            v13 += v17;
        }
        if (v12 > v11)
        {
            v12 -= v11;
            v22 += v18;
        }
        if (++v19 >= v11)
            return 1;
    }
    return 0;
}

int NAVIGATOR_MAP::CheckPoint(int a2, int a3, int a4, int a5, int a6, int a7,
                              int * a8)
{
    int v9 = a4 - a2;
    int v10 = 0;
    int v12 = a5 - a3;
    int v26 = a3;
    int v22 = (a4 == a2) ? 0 : (v9 <= 0 ? -1 : 1);
    int v23 = v12 ? (v12 <= 0 ? -1 : 1) : 0;
    int v24 = abs(v9);
    int v25 = abs(v12);
    int v14 = (v24 <= v25) ? v25 : v24;
    if (v14 >= 2048)
        v14 = 2048;
    int v15 = 0;
    int v27 = 0;
    *a8 = 1;
    int v19 = 0;
    if (v14 <= 0)
        return 0;
    int v20 = m_width;
    int v16 = a2 + v20 / 2;
    while (1)
    {
        byte v28;
        if (v16 < 0 || v16 >= v20)
            v28 = 0;
        else
        {
            int v17 = v26 + m_height / 2;
            if (v17 < 0 || v17 >= m_height)
                v28 = 0;
            else
                v28 = m_grid[v17 * v20 + v16];
        }
        if (v28)
        {
            *a8 = 0;
            ++v27;
        }
        else
            v27 = 0;
        if (v27 >= a6 && v19 > a7)
            break;
        v10 += v24;
        v15 += v25;
        if (v10 > v14)
        {
            v10 -= v14;
            v16 += v22;
        }
        if (v15 > v14)
        {
            v15 -= v14;
            v26 += v23;
        }
        if (++v19 >= v14)
            return 0;
    }
    return 1;
}

int NAVIGATOR_MAP::ScanBlock(int a2, int a3, int a4, int a5, int * a6,
                             int * a7, int * a8)
{
    int v8 = a2;
    int v10 = a4 - a2;
    int v11 = a5 - a3;
    int v27 = a2;
    int v12 = a3;
    int v20 = (a4 == a2) ? 0 : (v10 <= 0 ? -1 : 1);
    int v21 = v11 ? (v11 <= 0 ? -1 : 1) : 0;
    int v25 = abs(v10);
    int v26 = abs(v11);
    int v14 = (v25 <= v26) ? v26 : v25;
    if (v14 >= 2048)
        v14 = 2048;
    int v15 = 0;
    int v29 = 0;
    int v24 = 0;
    if (v14 <= 0)
    {
        *a7 = v8;
        a7[1] = v12;
        *a8 = 0;
        return 0;
    }
    int v22 = m_width;
    int v16 = a2 + v22 / 2;
    byte v28 = 0;
    while (1)
    {
        if (v16 < 0 || v16 >= v22)
            v28 = 0;
        else
        {
            int v17 = v12 + m_height / 2;
            if (v17 < 0 || v17 >= m_height)
            {
                v8 = v27;
                v28 = 0;
            }
            else
            {
                v8 = v27;
                v28 = m_grid[v17 * v22 + v16];
            }
        }
        if (v28)
            break;
        v15 += v25;
        int v18 = v26 + v29;
        v29 += v26;
        if (v15 > v14)
        {
            v15 -= v14;
            v8 += v20;
            v16 += v20;
            v27 = v8;
        }
        if (v18 > v14)
        {
            v29 = v18 - v14;
            v12 += v21;
        }
        if (++v24 >= v14)
        {
            *a7 = v8;
            a7[1] = v12;
            *a8 = 0;
            return 0;
        }
    }
    *a8 = v28;
    *a7 = v8;
    a7[1] = v12;
    *a6 = v8 - v20;
    a6[1] = v12 - v21;
    return 1;
}

int NAVIGATOR_MAP::FindPath2(int a2, int a3, int a4, int a5)
{
    if (!m_valid)
        return 0;
    int v6 = m_width;
    int v7 = m_width / 2;
    int v8 = v7 + a2;
    if (v8 >= 0 && v8 < v6)
    {
        int v9 = a3 + m_height / 2;
        if (v9 >= 0 && v9 < m_height && m_grid[v9 * m_width + v8])
            return 0;
    }
    int v10 = a4;
    int v11 = v7 + a4;
    int v12 = a5;
    if (v11 >= 0 && v11 < v6)
    {
        int v13 = a5 + m_height / 2;
        if (v13 >= 0 && v13 < m_height && m_grid[v13 * m_width + v11])
            return 0;
    }
    m_path[0].x = a2;
    m_path[0].y = a3;
    m_pathCount = 1;
    int v33 = a4, v34 = a5;
    int v31 = 0, v32 = 0, vaItem = 0;
    int v16 = ScanBlock(a2, a3, v10, v12, &v33, &v31, &vaItem);
    m_pathCount = 2;
    if (!v16)
    {
        m_path[1].x = v10;
        m_path[1].y = v12;
        return 1;
    }
    int v18 = v34;
    int v19 = v33;
    m_path[1].x = v33;
    m_path[1].y = v34;
    int v30 = v32;
    int v29 = v31;
    int v28 = v19;
    int v20 = vaItem;
    int v35[2];
    int va4 = 0;
    if (!FindPath3(v20, v28, v18, v29, v30, v10, v12, v35, &va4))
        return 0;
    int v21 = 0;
    while (ScanBlock(v35[0], v35[1], v10, v12, &v33, &v31, &vaItem))
    {
        if (++v21 >= 255 ||
            !FindPath3(vaItem, v33, v34, v31, v32, v10, v12, v35, &va4))
            return 0;
    }
    int v22 = m_pathCount;
    m_path[v22].x = v10;
    m_path[v22].y = v12;
    ++m_pathCount;
    if (PrunePath())
    {
        int v23 = vaItem;
        do
            ++v23;
        while (v23 < 16 && PrunePath());
    }
    int v24 = m_pathCount;
    if (v24 > 0)
    {
        int v25 = m_width;
        for (int i = 0; i < v24; ++i)
        {
            int v27 = v25 / 2 + m_path[i].x;
            if (v27 >= 0 && v27 < v25)
                a2 = m_path[i].y + m_height / 2;
        }
    }
    return 1;
}

int NAVIGATOR_MAP::FindPath3(int a2, int a3, int a4, int a5, int a6, int a7,
                             int a8, int * a9, int * a10)
{
    int v10 = a5;
    int v13 = a4;
    int v66 = a3;
    int v14 = a6;
    *a10 = 0;
    m_tempCount = 0;
    int v62 = 1;
    int v67 = v13;
    int v68 = v10;
    int v69 = v14;
    int v63 = 0, v64 = 0, v65 = 0, v70 = 0, v71 = 0;
    int v26 = 0;
    int v24 = 0;
    do
    {
        NAV_POINT cur;
        cur.x = v66;
        cur.y = v67;
        NAV_POINT tgt;
        tgt.x = v68;
        tgt.y = v69;
        NAV_POINT out;
        StepDir(&out, &cur, &tgt, 0);
        v64 = out.x;
        v65 = out.y;
        if (v64 == v66 && v65 == v67)
        {
            *a10 = 1;
            return 0;
        }
        NAV_POINT nxt;
        NextDir(&nxt, &cur, &out, 1);
        int v17 = nxt.x;
        int v20 = nxt.y;
        int v18 = m_tempCount;
        int v19 = v65;
        m_temp[v18].x = v64;
        m_temp[v18].y = v19;
        int v22 = m_tempCount + 1;
        m_tempCount = v22;
        if (v22 >= 2048)
        {
            v62 = 0;
            break;
        }
        v66 = v64;
        v67 = v19;
        v68 = v17;
        v69 = v20;
        if (LineClearTarget(a2, v64, v19, a7, a8))
            break;
    }
    while (1);
    if (v62)
    {
        v71 = v65;
        v24 = m_tempCount;
        v70 = v64;
        v26 = abs(a8 - v65) + v24 + abs(a7 - v64);
        v63 = v24;
        if (v24 > 0)
        {
            for (int i = 0; i < m_tempCount; ++i)
            {
                int v28 = m_pathCount + i;
                m_path[v28].x = m_temp[i].x;
                m_path[v28].y = m_temp[i].y;
            }
        }
    }
    int v30 = a4;
    int v31 = a5;
    int v66b = a3;
    int v32 = a6;
    m_tempCount = 0;
    int v67b = v30;
    int v68b = v31;
    int v69b = v32;
    do
    {
        NAV_POINT cur;
        cur.x = v66b;
        cur.y = v67b;
        NAV_POINT tgt;
        tgt.x = v68b;
        tgt.y = v69b;
        NAV_POINT out;
        StepDir(&out, &cur, &tgt, 1);
        v64 = out.x;
        v65 = out.y;
        if (v64 == v66b && v65 == v67b)
        {
            *a10 = 1;
            return 0;
        }
        NAV_POINT nxt;
        NextDir(&nxt, &cur, &out, 0);
        int v35 = nxt.x;
        int v38 = nxt.y;
        int v36 = m_tempCount;
        int v37 = v65;
        m_temp[v36].x = v64;
        m_temp[v36].y = v37;
        int v40 = m_tempCount + 1;
        m_tempCount = v40;
        if (v40 >= 2048)
            return 0;
        v68b = v35;
        v66b = v64;
        v67b = v37;
        v69b = v38;
        if (LineClearTarget(a2, v64, v37, a7, a8))
            break;
    }
    while (1);
    int v42 = m_tempCount;
    if (v62)
    {
        int v43 = v65;
        if (abs(a8 - v65) + v42 + abs(a7 - v64) >= v26)
        {
            m_pathCount += v63;
            *a9 = v70;
            a9[1] = v71;
            return 1;
        }
        else
        {
            for (int i = 0; i < v42; ++i)
            {
                int v46 = m_pathCount + i;
                m_path[v46].x = m_temp[i].x;
                m_path[v46].y = m_temp[i].y;
            }
            int v48 = v42 + m_pathCount;
            m_pathCount = v48;
            *a9 = v64;
            a9[1] = v43;
            return 1;
        }
    }
    else
    {
        for (int i = 0; i < v42; ++i)
        {
            int v56 = m_pathCount + i;
            m_path[v56].x = m_temp[i].x;
            m_path[v56].y = m_temp[i].y;
        }
        int v58 = v65;
        int v59 = v42 + m_pathCount;
        m_pathCount = v59;
        *a9 = v64;
        a9[1] = v58;
        return 1;
    }
}

int NAVIGATOR_MAP::PrunePath()
{
    int v2 = 0;
    int v3 = 0;
    int v4 = 0;
    int v5 = m_pathCount - 1;
    int v12 = 0;
    int v15 = v5;
    if (v5 > 0)
    {
        int v6 = 0;
        int v13 = 0;
        do
        {
            int v7 = v2;
            if (v2 < m_pathCount)
            {
                int v8 = v2;
                int v14 = v8;
                int v9 = v8;
                while (1)
                {
                    if (LineClear(m_path[v8].x, m_path[v8].y,
                                  m_path[v9].x, m_path[v9].y))
                        v3 = v7;
                    ++v7;
                    ++v9;
                    if (v7 >= m_pathCount)
                        break;
                    v8 = v14;
                }
                v5 = v15;
                v4 = v12;
                v6 = v13;
            }
            ++v6;
            ++v4;
            m_path[v6].x = m_path[v3].x;
            m_path[v6].y = m_path[v3].y;
            v12 = v4;
            v13 = v6;
            v2 = v3;
        }
        while (v3 < v5);
    }
    m_path[v4].x = m_path[v5].x;
    m_path[v4].y = m_path[v5].y;
    int v10 = v4 + 1;
    int result = m_pathCount > v10;
    m_pathCount = v10;
    return result;
}

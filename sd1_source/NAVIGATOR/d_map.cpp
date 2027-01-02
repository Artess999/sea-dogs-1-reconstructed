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
    m_mapTextureId = INVALID_TEXTURE;
    m_font = INVALID_FONT;
}

int NAVIGATOR_MAP::InitMap(byte *grid, int width, int height)
{
    m_grid = grid;
    m_width = width;
    m_height = height;
    if (grid)
        m_valid = 1;
    return (int)grid;
}

NAV_POINT *NAVIGATOR_MAP::NextDir(NAV_POINT *out, NAV_POINT *from, NAV_POINT *to, int turn)
{
    int fromX = from->x;
    int fromY = from->y;
    int toX = to->x;
    int toY = to->y;
    int dir;
    if (toY < fromY)
    {
        if (toX < fromX)
            dir = 0;
        else
            dir = (toX > fromX) + 1;
    }
    else if (toY > fromY)
    {
        if (toX < fromX)
            dir = 6;
        else
            dir = (toX <= fromX) + 4;
    }
    else
    {
        dir = (toX < fromX) ? 7 : 3;
    }
    if (turn)
    {
        ++dir;
        if (dir >= 7)
            dir = 0;
    }
    else if (dir > 0)
        --dir;
    else
        dir = 7;
    NAV_POINT nextPoint;
    nextPoint.x = fromX + g_dirs[dir][0];
    nextPoint.y = fromY + g_dirs[dir][1];
    *out = nextPoint;
    return out;
}

NAV_POINT *NAVIGATOR_MAP::StepDir(NAV_POINT *out, NAV_POINT *from, NAV_POINT *to, int turn)
{
    NAV_POINT fromPt = *from;
    int toX = to->x;
    int toY = to->y;
    unsigned int dir;
    if (toY < fromPt.y)
    {
        if (toX < fromPt.x)
            dir = 0;
        else
            dir = (toX > fromPt.x) + 1;
    }
    else if (toY > fromPt.y)
    {
        if (toX < fromPt.x)
            dir = 6;
        else
            dir = (toX <= fromPt.x) + 4;
    }
    else
    {
        dir = (toX < fromPt.x) ? 7 : 3;
    }
    unsigned int stepCount;
    int nextX = 0;
    int nextY = 0;
    if (turn != 0)
    {
        stepCount = 0;
        while (1)
        {
            if (++dir >= 7)
                dir = 0;
            nextX = fromPt.x + g_dirs[dir][0];
            nextY = fromPt.y + g_dirs[dir][1];
            int gridX = m_width / 2 + nextX;
            if (gridX < 0 || gridX >= m_width)
            {
                out->x = nextX;
                out->y = nextY;
                return out;
            }
            int gridY = nextY + m_height / 2;
            if (gridY < 0 || gridY >= m_height || !m_grid[gridY * m_width + gridX])
            {
                out->x = nextX;
                out->y = nextY;
                return out;
            }
            if (++stepCount >= 8)
                break;
        }
    }
    else
    {
        stepCount = 0;
        int halfWidth = m_width / 2;
        while (1)
        {
            if (dir > 0)
                --dir;
            else
                dir = 7;
            nextX = fromPt.x + g_dirs[dir][0];
            nextY = fromPt.y + g_dirs[dir][1];
            int sampleX = halfWidth + nextX;
            if (sampleX < 0 || sampleX >= m_width)
            {
                out->x = nextX;
                out->y = nextY;
                return out;
            }
            int sampleY = nextY + m_height / 2;
            if (sampleY < 0 || sampleY >= m_height || !m_grid[sampleY * m_width + sampleX])
            {
                out->x = nextX;
                out->y = nextY;
                return out;
            }
            if (++stepCount >= 8)
                break;
        }
    }
    NAV_POINT stepPoint;
    stepPoint.x = fromPt.x + g_dirs[dir][0];
    stepPoint.y = fromPt.y + g_dirs[dir][1];
    *out = stepPoint;
    return out;
}

NAV_POINT *NAVIGATOR_MAP::StepToClear(NAV_POINT *out, NAV_POINT *from)
{
    int passes;
    NAV_POINT probeDir;
    int gridX;
    int gridY;
    NAV_POINT probe;
    NAV_POINT rayPoints[NAVIGATOR_RAY_POINT_COUNT];
    int dirIndex;
    int i;

    probe = *from;
    --probe.x;
    --probe.y;
    {
        NAV_POINT dirPoint;
        probeDir = *StepDir(&dirPoint, from, &probe, 1);
    }
    gridX = (m_width / 2) + probeDir.x;
    if (gridX >= 0 && gridX < m_width)
    {
        gridY = (m_height / 2) + probeDir.y;
        if (gridY >= 0 && gridY < m_height && m_grid[gridY * m_width + gridX])
        {
            for (i = 0; i < (int)(NAVIGATOR_RAY_POINT_COUNT); ++i)
                rayPoints[i] = *from;
            passes = 128;
            while (1)
            {
                for (dirIndex = 0; dirIndex < (int)(NAVIGATOR_RAY_POINT_COUNT); ++dirIndex)
                {
                    rayPoints[dirIndex].x += g_dirs[dirIndex][0];
                    rayPoints[dirIndex].y += g_dirs[dirIndex][1];
                    int rayX = (m_width / 2) + rayPoints[dirIndex].x;
                    if (rayX >= 0 && rayX < m_width)
                    {
                        int rayY = (m_height / 2) + rayPoints[dirIndex].y;
                        if (rayY >= 0 && rayY < m_height && m_grid[rayY * m_width + rayX])
                            continue;
                    }
                    *out = rayPoints[dirIndex];
                    return out;
                }
                if (--passes <= 0)
                    break;
            }
        }
    }
    *out = probeDir;
    return out;
}

int NAVIGATOR_MAP::BuildPath(int startX, int startY, NAV_POINT target)
{
    if (!m_valid)
        return 0;
    NAV_POINT cur;
    cur.x = startX;
    cur.y = startY;
    m_temp[0] = cur;
    int count = 1;
    NAV_POINT *dst = &m_temp[1];
    while (1)
    {
        NAV_POINT step;
        NAV_POINT nextPoint = *StepDir(&step, &cur, &target, 1);
        if (nextPoint.x == cur.x && nextPoint.y == cur.y)
            return 0;
        dst->x = nextPoint.x;
        dst->y = nextPoint.y;
        NAV_POINT nextTarget;
        target = *NextDir(&nextTarget, &cur, &nextPoint, 0);
        ++count;
        ++dst;
        cur = nextPoint;
        if (nextPoint.x == startX && nextPoint.y == startY)
            break;
        if (count >= 2048)
        {
            m_tempCount = 2048;
            return 0;
        }
    }
    m_tempCount = count;
    return 1;
}

int NAVIGATOR_MAP::MarkPath(int value)
{
    int halfWidth = m_width / 2;
    int halfHeight = m_height / 2;
    int count = m_tempCount;
    if (count <= 0)
        return halfHeight;
    byte *grid = m_grid;
    NAV_POINT *point = m_temp;
    while (count > 0)
    {
        grid[point->x + (halfHeight + point->y) * m_width + halfWidth] = (byte)value;
        ++point;
        --count;
    }
    return halfHeight;
}

int NAVIGATOR_MAP::AtTarget(int newValue, int edgeValue, int targetValue)
{
    int y = m_height;
    int inside = 0;
    int col = 0;
    int cellIndex = 0;
    int cellCount = m_width * m_height;
    if (y > 0)
    {
        do
        {
            inside = 0;
            col = 0;
            if (m_width > 0)
            {
                do
                {
                    if (!inside)
                    {
                        if (cellIndex > 0 && m_grid[cellIndex - 1] == (byte)edgeValue
                            && m_grid[cellIndex] == (byte)targetValue)
                        {
                            inside = 1;
                        }
                    }
                    if (inside)
                    {
                        if (m_grid[cellIndex] == (byte)edgeValue
                            && (cellIndex + 1 >= cellCount || !m_grid[cellIndex + 1]))
                        {
                            inside = !inside;
                        }
                        if (inside)
                            m_grid[cellIndex] = (byte)newValue;
                    }
                    ++col;
                    ++cellIndex;
                } while (col < m_width);
            }
            --y;
        } while (y);
    }
    return y;
}

int NAVIGATOR_MAP::Offscreen(int target, int *out)
{
    int width = m_width;
    int halfW = width / 2;
    int height = m_height;
    int halfH = height / 2;
    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            if (m_grid[row * width + col] == (byte)target)
            {
                *out = col - halfW;
                out[1] = row - halfH;
                return 1;
            }
        }
    }
    return 0;
}

int NAVIGATOR_MAP::LineClear(int startX, int startY, int endX, int endY)
{
    int dx = endX - startX;
    int errorX;
    int dy = endY - startY;
    int stepX = (dx == 0) ? 0 : (dx > 0 ? 1 : -1);
    int curY = startY;
    int stepY = (dy == 0) ? 0 : (dy > 0 ? 1 : -1);
    int absDx = abs(dx);
    int absDy = abs(dy);
    int steps = (absDx > absDy) ? absDx : absDy;
    if (steps >= 2048)
        steps = 2048;
    int errorY = 0;
    int iter = 0;
    errorX = 0;
    if (steps <= 0)
        return 1;
    int sampleX = startX + m_width / 2;
    while (iter < steps)
    {
        if (sampleX >= 0 && sampleX < m_width)
        {
            int sampleY = curY + m_height / 2;
            if (sampleY >= 0 && sampleY < m_height && m_grid[sampleY * m_width + sampleX])
                return 0;
        }
        errorX += absDx;
        errorY += absDy;
        if (errorX > steps)
        {
            errorX -= steps;
            sampleX += stepX;
        }
        if (errorY > steps)
        {
            errorY -= steps;
            curY += stepY;
        }
        ++iter;
    }
    return 1;
}

int NAVIGATOR_MAP::LineClearTarget(int target, int startX, int startY, int endX, int endY)
{
    int dx = endX - startX;
    int errorX = 0;
    int errorY = 0;
    int dy = endY - startY;
    int curY = startY;
    int stepX = (dx == 0) ? 0 : (dx > 0 ? 1 : -1);
    int stepY = (dy == 0) ? 0 : (dy > 0 ? 1 : -1);
    int absDx = abs(dx);
    int absDy = abs(dy);
    int steps = (absDx > absDy) ? absDx : absDy;
    if (steps >= 2048)
        steps = 2048;
    int iter = 0;
    if (steps > 0)
    {
        int sampleX = startX + m_width / 2;
        do
        {
            byte cellValue;
            if (sampleX < 0 || sampleX >= m_width)
                cellValue = 0;
            else
            {
                int sampleY = curY + m_height / 2;
                if (sampleY < 0 || sampleY >= m_height)
                    cellValue = 0;
                else
                    cellValue = m_grid[sampleY * m_width + sampleX];
            }
            if (cellValue != target)
            {
                errorX += absDx;
                errorY += absDy;
                if (errorX > steps)
                {
                    errorX -= steps;
                    sampleX += stepX;
                }
                if (errorY > steps)
                {
                    errorY -= steps;
                    curY += stepY;
                }
            }
            else
                return 0;
            ++iter;
        } while (iter < steps);
    }
    return 1;
}

int NAVIGATOR_MAP::CheckPoint(int startX, int startY, int endX, int endY, int minRun, int minSteps, int *blocked)
{
    int dx = endX - startX;
    int iter = 0;
    int dy = endY - startY;
    int curY = startY;
    int stepX = (dx == 0) ? 0 : (dx > 0 ? 1 : -1);
    int stepY = (dy == 0) ? 0 : (dy > 0 ? 1 : -1);
    int absDx = abs(dx);
    int absDy = abs(dy);
    int steps = (absDx > absDy) ? absDx : absDy;
    if (steps >= 2048)
        steps = 2048;
    int errorX = 0;
    int errorY = 0;
    int runLength = 0;
    *blocked = 1;
    if (steps > 0)
    {
        int sampleX = startX + m_width / 2;
        while (1)
        {
            byte cellValue;
            if (sampleX < 0 || sampleX >= m_width)
                cellValue = 0;
            else
            {
                int sampleY = curY + m_height / 2;
                if (sampleY < 0 || sampleY >= m_height)
                    cellValue = 0;
                else
                    cellValue = m_grid[sampleY * m_width + sampleX];
            }
            if (cellValue)
            {
                *blocked = 0;
                ++runLength;
            }
            else
                runLength = 0;
            if (runLength >= minRun && iter > minSteps)
                break;
            errorX += absDx;
            errorY += absDy;
            if (errorX > steps)
            {
                errorX -= steps;
                sampleX += stepX;
            }
            if (errorY > steps)
            {
                errorY -= steps;
                curY += stepY;
            }
            if (++iter >= steps)
                return 0;
        }
        return 1;
    }
    return 0;
}

int NAVIGATOR_MAP::ScanBlock(int startX, int startY, int endX, int endY, int *prevPoint, int *hitPoint, int *hitValue)
{
    int curX = startX;
    int dx = endX - startX;
    int dy = endY - startY;
    int curY = startY;
    int stepX = (dx == 0) ? 0 : (dx > 0 ? 1 : -1);
    int stepY = (dy == 0) ? 0 : (dy > 0 ? 1 : -1);
    int absDx = abs(dx);
    int absDy = abs(dy);
    int steps = (absDx > absDy) ? absDx : absDy;
    int storedX = startX;
    if (steps >= 2048)
        steps = 2048;
    int width;
    int sampleX;
    byte cellValue = 0;
    int errorX = 0;
    int errorY = 0;
    int iter = 0;
    if (steps <= 0)
        goto fail;
    width = m_width;
    sampleX = startX + width / 2;
    while (1)
    {
        if (sampleX < 0 || sampleX >= width)
            cellValue = 0;
        else
        {
            int sampleY = curY + m_height / 2;
            if (sampleY < 0 || sampleY >= m_height)
            {
                cellValue = 0;
                curX = storedX;
            }
            else
            {
                cellValue = m_grid[sampleY * width + sampleX];
                curX = storedX;
            }
        }
        if (cellValue)
            break;
        errorX += absDx;
        errorY += absDy;
        if (errorX > steps)
        {
            errorX -= steps;
            curX += stepX;
            sampleX += stepX;
            storedX = curX;
        }
        if (errorY > steps)
        {
            errorY -= steps;
            curY += stepY;
        }
        if (++iter >= steps)
            goto fail;
    }
    *hitValue = cellValue;
    *hitPoint = curX;
    hitPoint[1] = curY;
    *prevPoint = curX - stepX;
    prevPoint[1] = curY - stepY;
    return 1;
fail:
    *hitPoint = curX;
    hitPoint[1] = curY;
    *hitValue = 0;
    return 0;
}

int NAVIGATOR_MAP::FindPath2(int startX, int startY, int targetX, int targetY)
{
    int width;
    int halfWidth;
    int gridStartX;
    int gridStartY;
    int gridTargetX;
    int gridTargetY;
    int destX;
    int destY;
    NAV_POINT prevPoint;
    NAV_POINT hitPoint;
    int hitValue;
    int scanResult;
    NAV_POINT cellPoint;
    int stuckFlag;
    int retryCount;
    int pathIndex;
    int pruneIteration;
    int pathCount;
    int gridX;
    NAV_POINT *point;
    NAV_POINT lastPoint;

    if (!m_valid)
        goto fail;
    width = m_width;
    halfWidth = m_width / 2;
    gridStartX = halfWidth + startX;
    if (gridStartX >= 0 && gridStartX < width)
    {
        gridStartY = startY + m_height / 2;
        if (gridStartY >= 0 && gridStartY < m_height && m_grid[gridStartY * m_width + gridStartX])
            goto fail;
    }
    destX = targetX;
    gridTargetX = halfWidth + destX;
    destY = targetY;
    if (gridTargetX >= 0 && gridTargetX < width)
    {
        gridTargetY = destY + m_height / 2;
        if (gridTargetY >= 0 && gridTargetY < m_height && m_grid[gridTargetY * m_width + gridTargetX])
            goto fail;
    }
    lastPoint.x = startX;
    lastPoint.y = startY;
    m_path[0] = lastPoint;
    m_pathCount = 1;
    scanResult = ScanBlock(startX, startY, destX, destY, &prevPoint.x, &hitPoint.x, &hitValue);
    m_pathCount = 2;
    if (!scanResult)
    {
        lastPoint.x = destX;
        lastPoint.y = destY;
        m_path[1] = lastPoint;
        return 1;
    }
    m_path[1].x = prevPoint.x;
    m_path[1].y = prevPoint.y;
    retryCount = 0;
    if (!FindPath3(hitValue, prevPoint, hitPoint, destX, destY, &cellPoint.x, &stuckFlag))
        goto fail;
    while (1)
    {
        scanResult = ScanBlock(cellPoint.x, cellPoint.y, destX, destY, &prevPoint.x, &hitPoint.x, &hitValue);
        if (!scanResult)
            break;
        if (++retryCount >= 255)
            goto fail;
        if (!FindPath3(hitValue, prevPoint, hitPoint, destX, destY, &cellPoint.x, &stuckFlag))
            goto fail;
    }
    pathIndex = m_pathCount;
    if (pathIndex >= NAVIGATOR_POINT_CAPACITY)
    {
        goto fail;
    }
    lastPoint.x = destX;
    lastPoint.y = destY;
    m_path[pathIndex] = lastPoint;
    ++m_pathCount;
    if (PrunePath())
    {
        pruneIteration = hitValue;
        do
            ++pruneIteration;
        while (pruneIteration < 16 && PrunePath());
    }
    pathCount = m_pathCount;
    if (pathCount > 0)
    {
        int width = m_width;
        point = m_path;
        do
        {
            gridX = width / 2 + point->x;
            if (gridX >= 0 && gridX < width)
                startX = point->y + m_height / 2;
            ++point;
        } while (--pathCount);
    }
    return 1;
fail:
    return 0;
}

int NAVIGATOR_MAP::FindPath3(int obstacleValue, NAV_POINT start, NAV_POINT away, int targetX, int targetY,
                             int *outPoint, int *stuckFlag)
{
    m_tempCount = 0;
    int firstFound = 1;
    NAV_POINT cur;
    cur.x = start.x;
    cur.y = start.y;
    NAV_POINT tgt;
    tgt.x = away.x;
    tgt.y = away.y;
    *stuckFlag = 0;
    NAV_POINT next;
    while (1)
    {
        NAV_POINT step;
        NAV_POINT nextTgt;
        next = *StepDir(&step, &cur, &tgt, 0);
        if (!memcmp(&next, &cur, sizeof(next)))
        {
            *stuckFlag = 1;
            return 0;
        }
        tgt = *NextDir(&nextTgt, &cur, &next, 1);
        m_temp[m_tempCount] = next;
        ++m_tempCount;
        if (m_tempCount >= NAVIGATOR_POINT_CAPACITY)
        {
            firstFound = 0;
            goto second_pass;
        }
        cur.x = next.x;
        cur.y = next.y;
        if (LineClearTarget(obstacleValue, next.x, next.y, targetX, targetY))
            break;
    }
    NAV_POINT firstEnd;
    int firstPathCount;
    int bestCost;
    firstEnd = next;
    bestCost = abs(targetY - next.y) + m_tempCount + abs(targetX - next.x);
    firstPathCount = m_tempCount;
    if (m_pathCount + firstPathCount > NAVIGATOR_POINT_CAPACITY)
    {
        *stuckFlag = 1;
        return 0;
    }
    {
        for (int i = 0; i < m_tempCount; ++i)
        {
            m_path[m_pathCount + i] = m_temp[i];
        }
    }
second_pass:
    m_tempCount = 0;
    cur.x = start.x;
    cur.y = start.y;
    tgt.x = away.x;
    tgt.y = away.y;
    while (1)
    {
        NAV_POINT step;
        NAV_POINT nextTgt;
        next = *StepDir(&step, &cur, &tgt, 1);
        if (!memcmp(&next, &cur, sizeof(next)))
        {
            *stuckFlag = 1;
            return 0;
        }
        tgt = *NextDir(&nextTgt, &cur, &next, 0);
        m_temp[m_tempCount] = next;
        ++m_tempCount;
        if (m_tempCount >= NAVIGATOR_POINT_CAPACITY)
            return 0;
        cur.x = next.x;
        cur.y = next.y;
        if (LineClearTarget(obstacleValue, next.x, next.y, targetX, targetY))
            break;
    }
    int secondTempCount = m_tempCount;
    if (firstFound)
    {
        if (abs(targetY - next.y) + secondTempCount + abs(targetX - next.x) < bestCost)
        {
            if (m_pathCount + secondTempCount > NAVIGATOR_POINT_CAPACITY)
            {
                *stuckFlag = 1;
                return 0;
            }
            for (int i = 0; i < secondTempCount; ++i)
            {
                m_path[m_pathCount + i] = m_temp[i];
            }
            m_pathCount += secondTempCount;
            *outPoint = next.x;
            outPoint[1] = next.y;
            return 1;
        }
        else
        {
            m_pathCount += firstPathCount;
            *outPoint = firstEnd.x;
            outPoint[1] = firstEnd.y;
            return 1;
        }
    }
    else
    {
        if (m_pathCount + secondTempCount > NAVIGATOR_POINT_CAPACITY)
        {
            *stuckFlag = 1;
            return 0;
        }
        for (int i = 0; i < secondTempCount; ++i)
        {
            m_path[m_pathCount + i] = m_temp[i];
        }
        m_pathCount += secondTempCount;
        *outPoint = next.x;
        outPoint[1] = next.y;
        return 1;
    }
}

int NAVIGATOR_MAP::PrunePath()
{
    int startIndex = 0;
    int farthestIndex = 0;
    int lastIndex = m_pathCount - 1;
    int outCount = 0;
    if (lastIndex > 0)
    {
        do
        {
            int candidateIndex = startIndex;
            if (startIndex < m_pathCount)
            {
                NAV_POINT *anchor = &m_path[startIndex];
                NAV_POINT *probe = anchor;
                do
                {
                    if (LineClear(anchor->x, anchor->y, probe->x, probe->y))
                        farthestIndex = candidateIndex;
                    ++candidateIndex;
                    ++probe;
                } while (candidateIndex < m_pathCount);
            }
            ++outCount;
            m_path[outCount] = m_path[farthestIndex];
            startIndex = farthestIndex;
        } while (farthestIndex < lastIndex);
    }
    m_path[outCount].x = m_path[lastIndex].x;
    m_path[outCount].y = m_path[lastIndex].y;
    int result = 0;
    if (m_pathCount > outCount + 1)
        result = 1;
    outCount += 1;
    m_pathCount = outCount;
    return result;
}

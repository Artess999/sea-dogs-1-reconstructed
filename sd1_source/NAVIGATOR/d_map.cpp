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
    NAV_POINT result;
    result.x = fromX + g_dirs[dir][0];
    result.y = fromY + g_dirs[dir][1];
    *out = result;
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
    NAV_POINT result;
    result.x = fromPt.x + g_dirs[dir][0];
    result.y = fromPt.y + g_dirs[dir][1];
    *out = result;
    return out;
}

NAV_POINT *NAVIGATOR_MAP::StepToClear(NAV_POINT *out, NAV_POINT *from)
{
    NAV_POINT probe;
    probe.x = from->x - 1;
    probe.y = from->y - 1;
    NAV_POINT dirPoint;
    StepDir(&dirPoint, from, &probe, 1);
    int width = m_width;
    int probeX = dirPoint.x;
    int probeY = dirPoint.y;
    int startGridX = width / 2 + probeX;
    if (startGridX >= 0 && startGridX < width)
    {
        int height = m_height;
        int startGridY = height / 2 + probeY;
        if (startGridY >= 0 && startGridY < height && m_grid[startGridY * width + startGridX])
        {
            NAV_POINT rayPoints[8];
            for (int i = 0; i < 8; ++i)
                rayPoints[i] = *from;
            int passes = 128;
            while (1)
            {
                int dirIndex = 0;
                while (1)
                {
                    rayPoints[dirIndex].x += g_dirs[dirIndex][0];
                    rayPoints[dirIndex].y += g_dirs[dirIndex][1];
                    int pointY = rayPoints[dirIndex].y;
                    int gridX = rayPoints[dirIndex].x + width / 2;
                    if (gridX < 0 || gridX >= width)
                        break;
                    int gridY = height / 2 + pointY;
                    if (gridY < 0 || gridY >= height || !m_grid[gridY * width + gridX])
                        break;
                    if (++dirIndex >= 8)
                    {
                        if (--passes <= 0)
                        {
                            out->x = probeX;
                            out->y = probeY;
                            return out;
                        }
                        break;
                    }
                }
                if (dirIndex < 8)
                {
                    out->x = rayPoints[dirIndex].x;
                    out->y = rayPoints[dirIndex].y;
                    return out;
                }
            }
        }
    }
    out->x = probeX;
    out->y = probeY;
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
    int halfHeight = m_height / 2;
    int count = m_tempCount;
    for (int i = 0; i < count; ++i)
    {
        m_grid[m_temp[i].x + m_width * (halfHeight + m_temp[i].y) + m_width / 2] = (byte)value;
    }
    return halfHeight;
}

int NAVIGATOR_MAP::AtTarget(int newValue, int edgeValue, int targetValue)
{
    int remainingRows = m_height;
    if (remainingRows > 0)
    {
        int width = m_width;
        int rowOffset = 0;
        for (int row = remainingRows;; --row)
        {
            BOOL inside = 0;
            int col = 0;
            int cellIndex = rowOffset;
            if (width > 0)
            {
                while (1)
                {
                    if (!inside)
                    {
                        if (m_grid[rowOffset + col - 1] == (byte)edgeValue && m_grid[cellIndex] == (byte)targetValue)
                            inside = 1;
                    }
                    if (m_grid[cellIndex] == (byte)edgeValue && !m_grid[cellIndex + 1])
                        inside = !inside;
                    if (inside)
                        m_grid[cellIndex] = (byte)newValue;
                    width = m_width;
                    ++col;
                    ++cellIndex;
                    if (col >= width)
                        break;
                }
            }
            rowOffset += width;
            remainingRows = row - 1;
            if (row == 1)
                return remainingRows;
        }
    }
    return remainingRows;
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

int NAVIGATOR_MAP::LineClear(int x0, int y0, int x1, int y1)
{
    int dx = x1 - x0;
    int errorX;
    int dy = y1 - y0;
    int curY = y0;
    int stepX = (dx == 0) ? 0 : (dx > 0 ? 1 : -1);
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
    int sampleX = x0 + m_width / 2;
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

int NAVIGATOR_MAP::LineClearTarget(int target, int x0, int y0, int x1, int y1)
{
    int dx = x1 - x0;
    int errorX = 0;
    int errorY = 0;
    int dy = y1 - y0;
    int curY = y0;
    int stepX = (dx == 0) ? 0 : (dx > 0 ? 1 : -1);
    int stepY = (dy == 0) ? 0 : (dy > 0 ? 1 : -1);
    int absDx = abs(dx);
    int absDy = abs(dy);
    int steps = (absDx > absDy) ? absDx : absDy;
    if (steps >= 2048)
        steps = 2048;
    int iter = 0;
    if (steps <= 0)
        return 1;
    int sampleX = x0 + m_width / 2;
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
    return 1;
}

int NAVIGATOR_MAP::CheckPoint(int x0, int y0, int x1, int y1, int minRun, int minSteps, int *blocked)
{
    int dx = x1 - x0;
    int errorX = 0;
    int dy = y1 - y0;
    int curY = y0;
    int stepX = (x1 == x0) ? 0 : (dx <= 0 ? -1 : 1);
    int stepY = dy ? (dy <= 0 ? -1 : 1) : 0;
    int absDx = abs(dx);
    int absDy = abs(dy);
    int steps = (absDx <= absDy) ? absDy : absDx;
    if (steps >= 2048)
        steps = 2048;
    int errorY = 0;
    int runLength = 0;
    *blocked = 1;
    int iter = 0;
    if (steps <= 0)
        return 0;
    int width = m_width;
    int sampleX = x0 + width / 2;
    while (1)
    {
        byte cellValue;
        if (sampleX < 0 || sampleX >= width)
            cellValue = 0;
        else
        {
            int sampleY = curY + m_height / 2;
            if (sampleY < 0 || sampleY >= m_height)
                cellValue = 0;
            else
                cellValue = m_grid[sampleY * width + sampleX];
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

int NAVIGATOR_MAP::ScanBlock(int x0, int y0, int x1, int y1, int *prevPoint, int *hitPoint, int *hitValue)
{
    int curX = x0;
    int dx = x1 - x0;
    int dy = y1 - y0;
    int storedX = x0;
    int curY = y0;
    int stepX = (x1 == x0) ? 0 : (dx <= 0 ? -1 : 1);
    int stepY = dy ? (dy <= 0 ? -1 : 1) : 0;
    int absDx = abs(dx);
    int absDy = abs(dy);
    int steps = (absDx <= absDy) ? absDy : absDx;
    if (steps >= 2048)
        steps = 2048;
    int errorX = 0;
    int errorY = 0;
    int iter = 0;
    if (steps <= 0)
    {
        *hitPoint = curX;
        hitPoint[1] = curY;
        *hitValue = 0;
        return 0;
    }
    int width = m_width;
    int sampleX = x0 + width / 2;
    byte cellValue = 0;
    while (1)
    {
        if (sampleX < 0 || sampleX >= width)
            cellValue = 0;
        else
        {
            int sampleY = curY + m_height / 2;
            if (sampleY < 0 || sampleY >= m_height)
            {
                curX = storedX;
                cellValue = 0;
            }
            else
            {
                curX = storedX;
                cellValue = m_grid[sampleY * width + sampleX];
            }
        }
        if (cellValue)
            break;
        errorX += absDx;
        int sumErrorY = absDy + errorY;
        errorY += absDy;
        if (errorX > steps)
        {
            errorX -= steps;
            curX += stepX;
            sampleX += stepX;
            storedX = curX;
        }
        if (sumErrorY > steps)
        {
            errorY = sumErrorY - steps;
            curY += stepY;
        }
        if (++iter >= steps)
        {
            *hitPoint = curX;
            hitPoint[1] = curY;
            *hitValue = 0;
            return 0;
        }
    }
    *hitValue = cellValue;
    *hitPoint = curX;
    hitPoint[1] = curY;
    *prevPoint = curX - stepX;
    prevPoint[1] = curY - stepY;
    return 1;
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
    int prevPoint[2];
    int hitPoint[2];
    int hitValue;
    int scanResult;
    int cellPoint[2];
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
    scanResult = ScanBlock(startX, startY, destX, destY, prevPoint, hitPoint, &hitValue);
    m_pathCount = 2;
    if (!scanResult)
    {
        lastPoint.x = destX;
        lastPoint.y = destY;
        m_path[1] = lastPoint;
        return 1;
    }
    m_path[1].x = prevPoint[0];
    m_path[1].y = prevPoint[1];
    retryCount = 0;
    if (!FindPath3(hitValue, prevPoint[0], prevPoint[1], hitPoint[0], hitPoint[1], destX, destY, cellPoint, &stuckFlag))
        goto fail;
    while (1)
    {
        scanResult = ScanBlock(cellPoint[0], cellPoint[1], destX, destY, prevPoint, hitPoint, &hitValue);
        if (!scanResult)
            break;
        if (++retryCount >= 255)
            goto fail;
        if (!FindPath3(hitValue, prevPoint[0], prevPoint[1], hitPoint[0], hitPoint[1], destX, destY, cellPoint,
                       &stuckFlag))
            goto fail;
    }
    pathIndex = m_pathCount;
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

int NAVIGATOR_MAP::FindPath3(int obstacleValue, int startX, int startY, int awayX, int awayY, int targetX, int targetY,
                             int *outPoint, int *stuckFlag)
{
    int initialX = awayX;
    int initialY = startY;
    int curX = startX;
    int initialAwayY = awayY;
    *stuckFlag = 0;
    m_tempCount = 0;
    int firstFound = 1;
    int curY = initialY;
    int tgtX = initialX;
    int tgtY = initialAwayY;
    int firstPathCount = 0, nextX = 0, nextY = 0, firstEndX = 0, firstEndY = 0;
    int bestCost = 0;
    int firstTempCount = 0;
    do
    {
        NAV_POINT cur;
        cur.x = curX;
        cur.y = curY;
        NAV_POINT tgt;
        tgt.x = tgtX;
        tgt.y = tgtY;
        NAV_POINT out;
        StepDir(&out, &cur, &tgt, 0);
        nextX = out.x;
        nextY = out.y;
        if (nextX == curX && nextY == curY)
        {
            *stuckFlag = 1;
            return 0;
        }
        NAV_POINT nxt;
        NextDir(&nxt, &cur, &out, 1);
        int nextTgtX = nxt.x;
        int nextTgtY = nxt.y;
        int tempIndex = m_tempCount;
        int outY = nextY;
        m_temp[tempIndex].x = nextX;
        m_temp[tempIndex].y = outY;
        int newTempCount = m_tempCount + 1;
        m_tempCount = newTempCount;
        if (newTempCount >= 2048)
        {
            firstFound = 0;
            break;
        }
        curX = nextX;
        curY = outY;
        tgtX = nextTgtX;
        tgtY = nextTgtY;
        if (LineClearTarget(obstacleValue, nextX, outY, targetX, targetY))
            break;
    } while (1);
    if (firstFound)
    {
        firstEndY = nextY;
        firstTempCount = m_tempCount;
        firstEndX = nextX;
        bestCost = abs(targetY - nextY) + firstTempCount + abs(targetX - nextX);
        firstPathCount = firstTempCount;
        if (firstTempCount > 0)
        {
            for (int i = 0; i < m_tempCount; ++i)
            {
                int pathIndex = m_pathCount + i;
                m_path[pathIndex].x = m_temp[i].x;
                m_path[pathIndex].y = m_temp[i].y;
            }
        }
    }
    int secondStartY = startY;
    int secondTargetX = awayX;
    int curX2 = startX;
    int secondTargetY = awayY;
    m_tempCount = 0;
    int curY2 = secondStartY;
    int tgtX2 = secondTargetX;
    int tgtY2 = secondTargetY;
    do
    {
        NAV_POINT cur;
        cur.x = curX2;
        cur.y = curY2;
        NAV_POINT tgt;
        tgt.x = tgtX2;
        tgt.y = tgtY2;
        NAV_POINT out;
        StepDir(&out, &cur, &tgt, 1);
        nextX = out.x;
        nextY = out.y;
        if (nextX == curX2 && nextY == curY2)
        {
            *stuckFlag = 1;
            return 0;
        }
        NAV_POINT nxt;
        NextDir(&nxt, &cur, &out, 0);
        int nextTgtX2 = nxt.x;
        int nextTgtY2 = nxt.y;
        int tempIndex2 = m_tempCount;
        int outY2 = nextY;
        m_temp[tempIndex2].x = nextX;
        m_temp[tempIndex2].y = outY2;
        int newTempCount2 = m_tempCount + 1;
        m_tempCount = newTempCount2;
        if (newTempCount2 >= 2048)
            return 0;
        tgtX2 = nextTgtX2;
        curX2 = nextX;
        curY2 = outY2;
        tgtY2 = nextTgtY2;
        if (LineClearTarget(obstacleValue, nextX, outY2, targetX, targetY))
            break;
    } while (1);
    int secondTempCount = m_tempCount;
    if (firstFound)
    {
        int secondOutY = nextY;
        if (abs(targetY - nextY) + secondTempCount + abs(targetX - nextX) >= bestCost)
        {
            m_pathCount += firstPathCount;
            *outPoint = firstEndX;
            outPoint[1] = firstEndY;
            return 1;
        }
        else
        {
            for (int i = 0; i < secondTempCount; ++i)
            {
                int pathIndex = m_pathCount + i;
                m_path[pathIndex].x = m_temp[i].x;
                m_path[pathIndex].y = m_temp[i].y;
            }
            int newPathCount = secondTempCount + m_pathCount;
            m_pathCount = newPathCount;
            *outPoint = nextX;
            outPoint[1] = secondOutY;
            return 1;
        }
    }
    else
    {
        for (int i = 0; i < secondTempCount; ++i)
        {
            int pathIndex2 = m_pathCount + i;
            m_path[pathIndex2].x = m_temp[i].x;
            m_path[pathIndex2].y = m_temp[i].y;
        }
        int secondNextY = nextY;
        int newPathCount2 = secondTempCount + m_pathCount;
        m_pathCount = newPathCount2;
        *outPoint = nextX;
        outPoint[1] = secondNextY;
        return 1;
    }
}

int NAVIGATOR_MAP::PrunePath()
{
    int startIndex = 0;
    int farthestIndex = 0;
    int outCount = 0;
    int lastIndex = m_pathCount - 1;
    int savedOutCount = 0;
    int savedLastIndex = lastIndex;
    if (lastIndex > 0)
    {
        int outIndex = 0;
        int savedOutIndex = 0;
        do
        {
            int candidateIndex = startIndex;
            if (startIndex < m_pathCount)
            {
                int anchorIndex = startIndex;
                int anchorStart = anchorIndex;
                int probeIndex = anchorIndex;
                while (1)
                {
                    if (LineClear(m_path[anchorIndex].x, m_path[anchorIndex].y, m_path[probeIndex].x,
                                  m_path[probeIndex].y))
                        farthestIndex = candidateIndex;
                    ++candidateIndex;
                    ++probeIndex;
                    if (candidateIndex >= m_pathCount)
                        break;
                    anchorIndex = anchorStart;
                }
                lastIndex = savedLastIndex;
                outCount = savedOutCount;
                outIndex = savedOutIndex;
            }
            ++outIndex;
            ++outCount;
            m_path[outIndex].x = m_path[farthestIndex].x;
            m_path[outIndex].y = m_path[farthestIndex].y;
            savedOutCount = outCount;
            savedOutIndex = outIndex;
            startIndex = farthestIndex;
        } while (farthestIndex < lastIndex);
    }
    m_path[outCount].x = m_path[lastIndex].x;
    m_path[outCount].y = m_path[lastIndex].y;
    int newCount = outCount + 1;
    int result = m_pathCount > newCount;
    m_pathCount = newCount;
    return result;
}

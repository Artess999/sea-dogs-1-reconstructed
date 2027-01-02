#include <windows.h>
#include <vfw.h>
#include <string.h>
#include "VideoCamera.h"

static __inline BYTE *AviBottomRow(BYTE *buffer, int height, UINT stride)
{
    return buffer + (height - 1) * stride;
}

VIDEO_AVI::VIDEO_AVI()
{
    m_open = 0;
    AVIFileInit();
    m_buffer = 0;
}

VIDEO_AVI::~VIDEO_AVI()
{
    Close();
    AVIFileExit();
}

void VIDEO_AVI::Close()
{
    if (m_open)
    {
        GlobalUnlock(m_hMem);
        GlobalFree(m_hMem);
        AVIStreamRelease(m_stream);
        if (m_compress)
            AVIStreamRelease(m_compressed);
        AVIFileRelease(m_file);
        m_open = 0;
    }
}

byte VIDEO_AVI::Open(char *filename, unsigned int width, unsigned int height, byte compress)
{
    Close();

    m_compress = compress;
    HRESULT result = AVIFileOpenA(&m_file, filename, 0x1001, 0);
    if (result != AVIERR_OK)
        return 0;

    m_stride = (int)(((width * 24 + 31) & ~31) / 8);

    memset(&m_bih, 0, sizeof(m_bih));
    m_bih.biSize = sizeof(m_bih);
    m_bih.biWidth = width;
    m_bih.biHeight = height;
    m_bih.biBitCount = 24;
    m_bih.biPlanes = 1;
    m_bih.biCompression = BI_RGB;
    m_bih.biXPelsPerMeter = 0;
    m_bih.biYPelsPerMeter = 0;
    m_bih.biClrUsed = 0;
    m_bih.biClrImportant = 0;
    m_bih.biSizeImage = m_stride * height;

    AVISTREAMINFOA streamInfo;
    memset(&streamInfo, 0, sizeof(streamInfo));
    streamInfo.fccType = streamtypeVIDEO;
    streamInfo.fccHandler = 0;
    streamInfo.dwScale = 1;
    streamInfo.dwRate = 25;
    SetRect(&streamInfo.rcFrame, 0, 0, width, height);
    streamInfo.dwSuggestedBufferSize = m_bih.biSizeImage;
    strcpy(streamInfo.szName, "Sea Dogs video");

    result = AVIFileCreateStreamA(m_file, &m_stream, &streamInfo);
    if (result != AVIERR_OK)
    {
        AVIFileRelease(m_file);
        return 0;
    }

    if (m_compress)
    {
        m_compressed = m_stream;
        memset(&m_opts, 0, sizeof(m_opts));
        LPAVICOMPRESSOPTIONS optionsPtr = &m_opts;
        if (AVISaveOptions(0, 0, 1, &m_compressed, (LPAVICOMPRESSOPTIONS FAR *)&optionsPtr))
        {
            result = AVIMakeCompressedStream(&m_stream, m_compressed, &m_opts, 0);
            if (result != AVIERR_OK)
                m_compress = 0;
        }
        else
        {
            m_compress = 0;
        }
    }

    result = AVIStreamSetFormat(m_stream, 0, &m_bih, sizeof(m_bih));
    if (result != AVIERR_OK)
    {
        AVIStreamRelease(m_stream);
        if (m_compress)
            AVIStreamRelease(m_compressed);
        AVIFileRelease(m_file);
        return 0;
    }

    m_hMem = GlobalAlloc(GMEM_MOVEABLE, m_bih.biSizeImage + sizeof(m_bih));
    m_buffer = (unsigned char *)GlobalLock(m_hMem);
    if (m_buffer == 0)
    {
        if (m_hMem)
        {
            GlobalFree(m_hMem);
            m_hMem = 0;
        }
        AVIStreamRelease(m_stream);
        if (m_compress)
            AVIStreamRelease(m_compressed);
        AVIFileRelease(m_file);
        return 0;
    }

    m_frame = 0;
    m_open = 1;
    return 1;
}


void VIDEO_AVI::Frame(unsigned int *pixels, int pitch, int format)
{
    if (!m_open)
        return;

    switch (format)
    {
        case 1:
        {
            int x = (int)m_bih.biWidth;
            UINT bmpPtch = m_stride;
            int y = (int)m_bih.biHeight;
            BYTE *src = (BYTE *)pixels;
            BYTE *dst = AviBottomRow(m_buffer, y, bmpPtch);
            for (int rowIndex = 0; rowIndex < y; ++rowIndex)
            {
                const BYTE *sourceRow = src + rowIndex * pitch;
                BYTE *destinationRow = dst - rowIndex * (int)bmpPtch;
                for (int columnIndex = 0; columnIndex < x; ++columnIndex)
                {
                    word pixel = (word)(sourceRow[columnIndex * 2] | (sourceRow[columnIndex * 2 + 1] << 8));
                    destinationRow[columnIndex * 3 + 0] = (BYTE)((pixel & 0x001F) << 3);
                    destinationRow[columnIndex * 3 + 1] = (BYTE)(((pixel & 0x03E0) << 6) >> 8);
                    destinationRow[columnIndex * 3 + 2] = (BYTE)(((pixel & 0x7C00) << 1) >> 8);
                }
            }
            return;
        }

        case 2:
        {
            int x = (int)m_bih.biWidth;
            UINT bmpPtch = m_stride;
            int y = (int)m_bih.biHeight;
            BYTE *src = (BYTE *)pixels;
            BYTE *dst = AviBottomRow(m_buffer, y, bmpPtch);
            for (int rowIndex = 0; rowIndex < y; ++rowIndex)
            {
                const BYTE *sourceRow = src + rowIndex * pitch;
                BYTE *destinationRow = dst - rowIndex * (int)bmpPtch;
                for (int columnIndex = 0; columnIndex < x; ++columnIndex)
                {
                    word pixel = (word)(sourceRow[columnIndex * 2] | (sourceRow[columnIndex * 2 + 1] << 8));
                    destinationRow[columnIndex * 3 + 0] = (BYTE)((pixel & 0x001F) << 3);
                    destinationRow[columnIndex * 3 + 1] = (BYTE)(((pixel & 0x07E0) << 5) >> 8);
                    destinationRow[columnIndex * 3 + 2] = (BYTE)(((pixel & 0xF800) >> 8));
                }
            }
            return;
        }

        case 3:
        {
            int x = (int)m_bih.biWidth;
            UINT bmpPtch = m_stride;
            int y = (int)m_bih.biHeight;
            BYTE *src = (BYTE *)pixels;
            BYTE *dst = AviBottomRow(m_buffer, y, bmpPtch);
            for (int rowIndex = 0; rowIndex < y; ++rowIndex)
            {
                const BYTE *sourceRow = src + rowIndex * pitch;
                BYTE *destinationRow = dst - rowIndex * (int)bmpPtch;
                for (int columnIndex = 0; columnIndex < x; ++columnIndex)
                {
                    destinationRow[columnIndex * 3 + 0] = sourceRow[columnIndex * 3 + 0];
                    destinationRow[columnIndex * 3 + 1] = sourceRow[columnIndex * 3 + 1];
                    destinationRow[columnIndex * 3 + 2] = sourceRow[columnIndex * 3 + 2];
                }
            }
            return;
        }

        case 4:
        {
            int x = (int)m_bih.biWidth;
            UINT bmpPtch = m_stride;
            int y = (int)m_bih.biHeight;
            BYTE *src = (BYTE *)pixels;
            BYTE *dst = AviBottomRow(m_buffer, y, bmpPtch);
            for (int rowIndex = 0; rowIndex < y; ++rowIndex)
            {
                const BYTE *sourceRow = src + rowIndex * pitch;
                BYTE *destinationRow = dst - rowIndex * (int)bmpPtch;
                for (int columnIndex = 0; columnIndex < x; ++columnIndex)
                {
                    destinationRow[columnIndex * 3 + 0] = sourceRow[columnIndex * 4 + 0];
                    destinationRow[columnIndex * 3 + 1] = sourceRow[columnIndex * 4 + 1];
                    destinationRow[columnIndex * 3 + 2] = sourceRow[columnIndex * 4 + 2];
                }
            }
            return;
        }

        default:
            return;
    }
}


byte VIDEO_AVI::WriteFrame()
{
    if (!m_open)
        return 0;

    if (AVIStreamWrite(m_stream, m_frame, 1, m_buffer, m_bih.biSizeImage, 0x10, 0, 0) != 0)
        return 0;

    ++m_frame;
    return 1;
}

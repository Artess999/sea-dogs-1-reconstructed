#include <windows.h>
#include <vfw.h>
#include <string.h>
#include "VideoCamera.h"

static char g_aviName[] = "Sea Dogs video";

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
    strcpy(streamInfo.szName, g_aviName);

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

#pragma optimize("y", off)

void VIDEO_AVI::Frame(unsigned int *pixels, int pitch, int format)
{
    if (!m_open)
        return;

    switch (format)
    {
        case 1:
        {
            int width = (int)m_bih.biWidth;
            int stride = m_stride;
            int height = (int)m_bih.biHeight;
            unsigned char *srcRow = (unsigned char *)pixels;
            unsigned char *dstRow = m_buffer + (height - 1) * stride;
            do
            {
                unsigned char *srcPtr = srcRow;
                unsigned char *dstPtr = dstRow;
                int pixelCount = width;
                do
                {
                    unsigned int pixel = *(const unsigned int *)srcPtr;
                    unsigned int blue = (pixel & 0x1f) << 3;
                    unsigned int green = (pixel & 0x3e0) << 6;
                    unsigned int red = (pixel & 0x7c00) << 1;
                    unsigned char *blueBytes = (unsigned char *)&blue;
                    unsigned char *greenBytes = (unsigned char *)&green;
                    unsigned char *redBytes = (unsigned char *)&red;
                    dstPtr[0] = blueBytes[0];
                    dstPtr[1] = greenBytes[1];
                    dstPtr[2] = redBytes[1];
                    srcPtr += 2;
                    dstPtr += 3;
                } while (--pixelCount);
                srcRow += pitch;
                dstRow -= stride;
            } while (--height);
            return;
        }

        case 2:
        {
            int height = (int)m_bih.biHeight;
            int stride = m_stride;
            int width = (int)m_bih.biWidth;
            unsigned char *srcRow = (unsigned char *)pixels;
            unsigned char *dstRow = m_buffer + (height - 1) * stride;
            do
            {
                unsigned char *srcPtr = srcRow;
                unsigned char *dstPtr = dstRow;
                int pixelCount = width;
                do
                {
                    unsigned int pixel = *(const unsigned int *)srcPtr;
                    unsigned int red = pixel & 0xf800;
                    unsigned int green = (pixel & 0x7e0) << 5;
                    unsigned int blue = (pixel & 0x1f) << 3;
                    unsigned char *redBytes = (unsigned char *)&red;
                    unsigned char *greenBytes = (unsigned char *)&green;
                    unsigned char *blueBytes = (unsigned char *)&blue;
                    dstPtr[0] = blueBytes[0];
                    dstPtr[1] = greenBytes[1];
                    dstPtr[2] = redBytes[1];
                    srcPtr += 2;
                    dstPtr += 3;
                } while (--pixelCount);
                srcRow += pitch;
                dstRow -= stride;
            } while (--height);
            return;
        }

        case 3:
        {
            int width = (int)m_bih.biWidth;
            int height = (int)m_bih.biHeight;
            unsigned char *srcRow = (unsigned char *)pixels;
            int stride = m_stride;
            unsigned char *dstRow = m_buffer + (height - 1) * stride;
            do
            {
                unsigned char *srcPtr = srcRow;
                unsigned char *dstPtr = dstRow;
                int pixelCount = width;
                do
                {
                    unsigned int pixel = *(const unsigned int *)srcPtr;
                    *(unsigned short *)dstPtr = (unsigned short)pixel;
                    unsigned int shifted = pixel >> 8;
                    unsigned char *shiftedBytes = (unsigned char *)&shifted;
                    dstPtr[2] = shiftedBytes[1];
                    srcPtr += 3;
                    dstPtr += 3;
                } while (--pixelCount);
                srcRow += pitch;
                dstRow -= stride;
            } while (--height);
            return;
        }

        case 4:
        {
            int height = (int)m_bih.biHeight;
            int stride = m_stride;
            unsigned char *srcRow = (unsigned char *)pixels;
            unsigned char *dstRow = m_buffer + (height - 1) * stride;
            int width = (int)m_bih.biWidth;
            do
            {
                unsigned char *srcPtr = srcRow;
                unsigned char *dstPtr = dstRow;
                int pixelCount = width;
                do
                {
                    unsigned int pixel = *(const unsigned int *)srcPtr;
                    *(unsigned short *)dstPtr = (unsigned short)pixel;
                    unsigned int shifted = pixel >> 8;
                    unsigned char *shiftedBytes = (unsigned char *)&shifted;
                    dstPtr[2] = shiftedBytes[1];
                    srcPtr += 3;
                    dstPtr += 4;
                } while (--pixelCount);
                srcRow += pitch;
                dstRow -= stride;
            } while (--height);
            return;
        }

        default:
            return;
    }
}

#pragma optimize("y", on)

byte VIDEO_AVI::WriteFrame()
{
    if (!m_open)
        return 0;

    if (AVIStreamWrite(m_stream, m_frame, 1, m_buffer, m_bih.biSizeImage, 0x10, 0, 0) != 0)
        return 0;

    ++m_frame;
    return 1;
}

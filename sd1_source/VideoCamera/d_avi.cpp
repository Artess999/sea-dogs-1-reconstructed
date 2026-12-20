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
    HRESULT hr = AVIFileOpenA(&m_file, filename, 0x1001, 0);
    if (hr != AVIERR_OK)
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

    AVISTREAMINFOA psi;
    memset(&psi, 0, sizeof(psi));
    psi.fccType = streamtypeVIDEO;
    psi.fccHandler = 0;
    psi.dwScale = 1;
    psi.dwRate = 25;
    SetRect(&psi.rcFrame, 0, 0, width, height);
    psi.dwSuggestedBufferSize = m_bih.biSizeImage;
    strcpy(psi.szName, g_aviName);

    hr = AVIFileCreateStreamA(m_file, &m_stream, &psi);
    if (hr != AVIERR_OK)
    {
        AVIFileRelease(m_file);
        return 0;
    }

    if (m_compress)
    {
        m_compressed = m_stream;
        memset(&m_opts, 0, sizeof(m_opts));
        LPAVICOMPRESSOPTIONS aopts = &m_opts;
        if (AVISaveOptions(0, 0, 1, &m_compressed, (LPAVICOMPRESSOPTIONS FAR *)&aopts))
        {
            hr = AVIMakeCompressedStream(&m_stream, m_compressed, &m_opts, 0);
            if (hr != AVIERR_OK)
                m_compress = 0;
        }
        else
        {
            m_compress = 0;
        }
    }

    hr = AVIStreamSetFormat(m_stream, 0, &m_bih, sizeof(m_bih));
    if (hr != AVIERR_OK)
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
            int x = (int)m_bih.biWidth;
            int y = (int)m_bih.biHeight;
            unsigned int bmpPtch = (unsigned int)m_stride;
            unsigned char *src = (unsigned char *)pixels;
            unsigned char *dst = m_buffer + (y - 1) * (int)bmpPtch;
            do
            {
                unsigned char *s = src;
                unsigned char *d = dst;
                int count = x;
                do
                {
                    unsigned int v = *(const unsigned int *)s;
                    unsigned int b = (v & 0x1f) << 3;
                    unsigned int g = (v & 0x3e0) << 6;
                    unsigned int r = (v & 0x7c00) << 1;
                    unsigned char *bp = (unsigned char *)&b;
                    unsigned char *gp = (unsigned char *)&g;
                    unsigned char *rp = (unsigned char *)&r;
                    d[0] = bp[0];
                    d[1] = gp[1];
                    d[2] = rp[1];
                    s += 2;
                    d += 3;
                } while (--count);
                src += pitch;
                dst -= bmpPtch;
            } while (--y);
            return;
        }

        case 2:
        {
            int x = (int)m_bih.biWidth;
            int y = (int)m_bih.biHeight;
            unsigned int bmpPtch = (unsigned int)m_stride;
            unsigned char *src = (unsigned char *)pixels;
            unsigned char *dst = m_buffer + (y - 1) * (int)bmpPtch;
            do
            {
                unsigned char *s = src;
                unsigned char *d = dst;
                int count = x;
                do
                {
                    unsigned int v = *(const unsigned int *)s;
                    unsigned int b = (v & 0x1f) << 3;
                    unsigned int g = (v & 0x7e0) << 5;
                    unsigned int r = v & 0xf800;
                    unsigned char *bp = (unsigned char *)&b;
                    unsigned char *gp = (unsigned char *)&g;
                    unsigned char *rp = (unsigned char *)&r;
                    d[0] = bp[0];
                    d[1] = gp[1];
                    d[2] = rp[1];
                    s += 2;
                    d += 3;
                } while (--count);
                src += pitch;
                dst -= bmpPtch;
            } while (--y);
            return;
        }

        case 3:
        {
            int x = (int)m_bih.biWidth;
            int y = (int)m_bih.biHeight;
            unsigned int bmpPtch = (unsigned int)m_stride;
            unsigned char *src = (unsigned char *)pixels;
            unsigned char *dst = m_buffer + (y - 1) * (int)bmpPtch;
            do
            {
                unsigned char *s = src;
                unsigned char *d = dst;
                int count = x;
                do
                {
                    unsigned int v = *(const unsigned int *)s;
                    short wordValue = (short)v;
                    memcpy(d, &wordValue, sizeof(wordValue));
                    d[2] = (unsigned char)(v >> 16);
                    s += 3;
                    d += 3;
                } while (--count);
                src += pitch;
                dst -= bmpPtch;
            } while (--y);
            return;
        }

        case 4:
        {
            int x = (int)m_bih.biWidth;
            int y = (int)m_bih.biHeight;
            unsigned int bmpPtch = (unsigned int)m_stride;
            unsigned char *src = (unsigned char *)pixels;
            unsigned char *dst = m_buffer + (y - 1) * (int)bmpPtch;
            do
            {
                unsigned char *s = src;
                unsigned char *d = dst;
                int count = x;
                do
                {
                    unsigned int v = *(const unsigned int *)s;
                    short wordValue = (short)v;
                    memcpy(d, &wordValue, sizeof(wordValue));
                    d[2] = (unsigned char)(v >> 16);
                    s += 3;
                    d += 4;
                } while (--count);
                src += pitch;
                dst -= bmpPtch;
            } while (--y);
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

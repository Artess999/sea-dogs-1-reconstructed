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
    if (m_open) {
        GlobalUnlock(m_hMem);
        GlobalFree(m_hMem);
        AVIStreamRelease(m_stream);
        if (m_compress)
            AVIStreamRelease(m_compressed);
        AVIFileRelease(m_file);
        m_open = 0;
    }
}

byte VIDEO_AVI::Open(char * filename, unsigned int width, unsigned int height,
                     byte compress)
{
    if (m_open)
        Close();

    m_compress = compress;
    if (AVIFileOpenA(&m_file, filename, 0x1001, 0) != 0)
        return 0;

    m_stride = ((width * 24 + 31) >> 3) & ~3;

    memset(&m_bih, 0, sizeof(m_bih));
    m_bih.biSize = sizeof(m_bih);
    m_bih.biWidth = width;
    m_bih.biHeight = height;
    m_bih.biPlanes = 1;
    m_bih.biBitCount = 24;
    m_bih.biCompression = 0;
    m_bih.biSizeImage = m_stride * height;

    AVISTREAMINFOA psi;
    memset(&psi, 0, sizeof(psi));
    psi.fccType = 0x73646976;
    psi.dwScale = 1;
    psi.dwRate = 25;
    SetRect(&psi.rcFrame, 0, 0, width, height);
    strcpy(psi.szName, g_aviName);
    psi.dwSuggestedBufferSize = m_bih.biSizeImage;

    if (AVIFileCreateStreamA(m_file, &m_stream, &psi) != 0) {
        AVIFileRelease(m_file);
        return 0;
    }

    if (m_compress) {
        m_compressed = m_stream;
        memset(&m_opts, 0, sizeof(m_opts));
        AVICOMPRESSOPTIONS * opts = &m_opts;
        if (!AVISaveOptions(0, 0, 1, &m_compressed, &opts) ||
            AVIMakeCompressedStream(&m_stream, m_compressed, &m_opts, 0) != 0)
            m_compress = 0;
    }

    if (AVIStreamSetFormat(m_stream, 0, &m_bih, 0x28) != 0) {
        AVIStreamRelease(m_stream);
        if (m_compress)
            AVIStreamRelease(m_compressed);
        AVIFileRelease(m_file);
        return 0;
    }

    m_hMem = GlobalAlloc(2, m_bih.biSizeImage + 0x28);
    m_buffer = GlobalLock(m_hMem);
    if (m_buffer != 0) {
        m_frame = 0;
        m_open = 1;
        return 1;
    }

    AVIStreamRelease(m_stream);
    if (m_compress)
        AVIStreamRelease(m_compressed);
    AVIFileRelease(m_file);
    return 0;
}

union VIDEO_RGB_BYTES
{
    dword value;
    byte  bytes[4];
};

void VIDEO_AVI::Frame(unsigned int * pixels, int pitch, int format)
{
    if (!m_open)
        return;

    switch (format) {
    case 1: {
        int width = m_bih.biWidth;
        int height = m_bih.biHeight;
        int stride = m_stride;
        const unsigned char * src = (const unsigned char *)pixels;
        unsigned char * dst = (unsigned char *)m_buffer +
                              (height - 1) * stride;
        do {
            const unsigned char * s = src;
            unsigned char * d = dst;
            int x = width;
            do {
                dword v = *(const dword *)s;
                VIDEO_RGB_BYTES b, g, r;
                b.value = (v & 0x1f) << 3;
                g.value = (v & 0x3e0) << 6;
                r.value = (v & 0x7c00) << 1;
                d[0] = b.bytes[0];
                d[1] = g.bytes[1];
                d[2] = r.bytes[1];
                s += 2;
                d += 3;
            } while (--x);
            src += pitch;
            dst -= stride;
        } while (--height);
        return;
    }

    case 2: {
        int width = m_bih.biWidth;
        int height = m_bih.biHeight;
        int stride = m_stride;
        const unsigned char * src = (const unsigned char *)pixels;
        unsigned char * dst = (unsigned char *)m_buffer +
                              (height - 1) * stride;
        do {
            const unsigned char * s = src;
            unsigned char * d = dst;
            int x = width;
            do {
                dword v = *(const dword *)s;
                VIDEO_RGB_BYTES b, g, r;
                b.value = (v & 0x1f) << 3;
                g.value = (v & 0x7e0) << 5;
                r.value = v & 0xf800;
                d[0] = b.bytes[0];
                d[1] = g.bytes[1];
                d[2] = r.bytes[1];
                s += 2;
                d += 3;
            } while (--x);
            src += pitch;
            dst -= stride;
        } while (--height);
        return;
    }

    case 3: {
        int width = m_bih.biWidth;
        int height = m_bih.biHeight;
        int stride = m_stride;
        const unsigned char * src = (const unsigned char *)pixels;
        unsigned char * dst = (unsigned char *)m_buffer +
                              (height - 1) * stride;
        do {
            const unsigned char * s = src;
            unsigned char * d = dst;
            int x = width;
            do {
                dword v = *(const dword *)s;
                *(short *)d = (short)v;
                d[2] = (byte)(v >> 16);
                s += 3;
                d += 3;
            } while (--x);
            src += pitch;
            dst -= stride;
        } while (--height);
        return;
    }

    case 4: {
        int width = m_bih.biWidth;
        int height = m_bih.biHeight;
        int stride = m_stride;
        const unsigned char * src = (const unsigned char *)pixels;
        unsigned char * dst = (unsigned char *)m_buffer +
                              (height - 1) * stride;
        do {
            const unsigned char * s = src;
            unsigned char * d = dst;
            int x = width;
            do {
                dword v = *(const dword *)s;
                *(short *)d = (short)v;
                d[2] = (byte)(v >> 16);
                s += 3;
                d += 4;
            } while (--x);
            src += pitch;
            dst -= stride;
        } while (--height);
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

    if (AVIStreamWrite(m_stream, m_frame, 1, m_buffer, m_bih.biSizeImage,
                       0x10, 0, 0) != 0)
        return 0;

    ++m_frame;
    return 1;
}

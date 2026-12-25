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
            int x = (int)m_bih.biWidth;
            UINT bmpPtch = m_stride;
            int y = (int)m_bih.biHeight;
            BYTE *src = (BYTE *)pixels;
            BYTE *dst = m_buffer + (y - 1) * bmpPtch;
            // The reference pixel loop is hand-written assembly (the same
            // Copy555/Copy565/Copy888/Copy8888 shape as the AVI writer); the
            // __asm block reproduces its EBP frame, register allocation and
            // instruction stream exactly.
            __asm
            {
            outloop1:
                mov esi, src
                mov edi, dst
                mov edx, x
            inloop1:
                mov eax, [esi]
                mov ecx, 0x001f
                mov ebx, 0x03e0
                and ecx, eax
                and ebx, eax
                and eax, 0x7c00
                shl ecx, 3
                shl ebx, 6
                shl eax, 1
                mov [edi + 0], cl
                mov [edi + 1], bh
                mov [edi + 2], ah
                add esi, 2
                add edi, 3
                dec edx
                jnz inloop1
                mov eax, pitch
                mov ebx, bmpPtch
                add src, eax
                sub dst, ebx
                dec y
                jnz outloop1
            }
            return;
        }

        case 2:
        {
            int x = (int)m_bih.biWidth;
            UINT bmpPtch = m_stride;
            int y = (int)m_bih.biHeight;
            BYTE *src = (BYTE *)pixels;
            BYTE *dst = m_buffer + (y - 1) * bmpPtch;
            __asm
            {
            outloop2:
                mov esi, src
                mov edi, dst
                mov edx, x
            inloop2:
                mov eax, [esi]
                mov ecx, 0x001f
                mov ebx, 0x07e0
                and ecx, eax
                and ebx, eax
                and eax, 0xf800
                shl ecx, 3
                shl ebx, 5
                mov [edi + 0], cl
                mov [edi + 1], bh
                mov [edi + 2], ah
                add esi, 2
                add edi, 3
                dec edx
                jnz inloop2
                mov eax, pitch
                mov ebx, bmpPtch
                add src, eax
                sub dst, ebx
                dec y
                jnz outloop2
            }
            return;
        }

        case 3:
        {
            int x = (int)m_bih.biWidth;
            UINT bmpPtch = m_stride;
            int y = (int)m_bih.biHeight;
            BYTE *src = (BYTE *)pixels;
            BYTE *dst = m_buffer + (y - 1) * bmpPtch;
            __asm
            {
            outloop3:
                mov esi, src
                mov edi, dst
                mov edx, x
            inloop3:
                mov eax, [esi]
                mov [edi + 0], ax
                shr eax, 8
                mov [edi + 2], ah
                add esi, 3
                add edi, 3
                dec edx
                jnz inloop3
                mov eax, pitch
                mov ebx, bmpPtch
                add src, eax
                sub dst, ebx
                dec y
                jnz outloop3
            }
            return;
        }

        case 4:
        {
            int x = (int)m_bih.biWidth;
            UINT bmpPtch = m_stride;
            int y = (int)m_bih.biHeight;
            BYTE *src = (BYTE *)pixels;
            BYTE *dst = m_buffer + (y - 1) * bmpPtch;
            __asm
            {
            outloop4:
                mov esi, src
                mov edi, dst
                mov edx, x
            inloop4:
                mov eax, [esi]
                mov [edi + 0], ax
                shr eax, 8
                mov [edi + 2], ah
                add esi, 3
                add edi, 4
                dec edx
                jnz inloop4
                mov eax, pitch
                mov ebx, bmpPtch
                add src, eax
                sub dst, ebx
                dec y
                jnz outloop4
            }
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

#include "g03_texture.h"
#include "g_view.h"
#include "g09_layer.h"
static const char g_strTraceEngineCreateTextureName[39] = "ENGINE::CreateTexture(char * uni_name)";
static const char g_strTraceEngineCreateTextureFile[35] = "ENGINE::CreateTexture(char *fname)";

void *__cdecl operator new(unsigned int size);

// ---------------------------------------------------------------------------
// Globals owned by the texture/render-context translation unit.
// ---------------------------------------------------------------------------
int g_textureNameCount;                // named texture entries
int g_loadedTextureCount;              // loaded textures
int g_loadedTextureBytes;              // loaded texture bytes
DDSURFACEDESC2 g_surfaceDescScratch;   // scratch surface descriptor
char g_emptyTextureName[4];            // empty texture name
char g_emptySlotName[4];               // empty slot name
byte g_scanlineConvertBuffer[0x2000];  // scanline conversion buffer

G03_TGA_HEADER g_tgaHeader = {0, 0, 2, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0x10, 0, {0, 0}};

static const GUID g03_iidTexture2 = {0x93281502, 0x8cf8, 0x11d0, {0x89, 0xab, 0x00, 0xa0, 0xc9, 0x05, 0x41, 0x29}};

// 0x424AF0
void ENGINE::InitTextureCache()
{
    DDSCAPS2 caps;
    memset(&caps, 0, sizeof(caps));
    caps.dwCaps = DDSCAPS_TEXTURE;
    DWORD total;
    DWORD freeMem;
    m_lowDetail = 0;
    m_frameCounter = 0;
    m_ddraw->GetAvailableVidMem(&caps, &total, &freeMem);
    m_textureTimeout = (int)((freeMem >> 10) / 10);
    if (m_textureTimeout < 300)
        m_textureTimeout = 300;

    for (int i = 0; i < 2048; ++i)
    {
        strcpy(m_textureEntries[i].m_name, g_emptyTextureName);
        m_textureEntries[i].m_width = 0;
        m_textureEntries[i].m_height = 0;
        m_textureEntries[i].m_usage = 0;
        m_textureEntries[i].m_pixelFormat = 0;
        m_textureEntries[i].m_lastUsedFrame = -1;
        m_textureEntries[i].m_data = NULL;
        m_textureEntries[i].m_surface = NULL;
        m_textureEntries[i].m_texture = NULL;
    }
}

// 0x424BF0
int ENGINE::ReleaseTextures()
{
    int result = 0;
    for (int i = 0; i < 2048; ++i)
    {
        strcpy(m_textureEntries[i].m_name, g_emptySlotName);
        if (m_textureEntries[i].m_surface)
            m_textureEntries[i].m_surface->Release();
        IDirect3DTexture2 *texture = m_textureEntries[i].m_texture;
        result = (int)texture;
        if (texture)
            result = texture->Release();
    }
    return result;
}

// 0x424C50
int ENGINE::CreateTexture(char *uni_name, int, int width, int height, int format, int *outDataIndex)
{
    try
    {
        char uniqueName[256];
        wsprintfA(uniqueName, "@%s.tf", uni_name);

        int dataIndex = 0;
        while (dataIndex < 2048 && m_textureData[dataIndex].m_pixels)
            ++dataIndex;

        m_textureData[dataIndex].m_width = width;
        m_textureData[dataIndex].m_height = height;
        m_textureData[dataIndex].m_flags = 1;
        int pixelCount = width * height;
        byte *pixels = (byte *)::operator new(2 * pixelCount);
        *outDataIndex = dataIndex;
        m_textureData[dataIndex].m_pixels = pixels;

        for (int i = 0; i < 2048; ++i)
        {
            if (_strcmpi(m_textureEntries[i].m_name, uniqueName) == 0)
                return i;
        }

        int empty = 0;
        while (empty < 2048 && m_textureEntries[empty].m_name[0] != 0)
            ++empty;
        if (empty == 2048)
            return INVALID_TEXTURE;

        strcpy(m_textureEntries[empty].m_name, uniqueName);
        if (m_textureEntries[empty].m_name[0] == '*')
            return INVALID_TEXTURE;

        m_textureEntries[empty].m_surface = NULL;
        m_textureEntries[empty].m_lastUsedFrame = 0;
        m_textureEntries[empty].m_usage = 0;
        m_textureEntries[empty].m_width = width;
        m_textureEntries[empty].m_height = height;
        m_textureEntries[empty].m_pixelFormat = format;
        m_textureEntries[empty].m_data = &m_textureData[dataIndex];
        m_textureEntries[empty].m_width = m_textureData[dataIndex].m_width;
        m_textureEntries[empty].m_height = m_textureData[dataIndex].m_height;
        BindTexture(empty, 0);
        return empty;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceEngineCreateTextureName);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceEngineCreateTextureName);
        throw;
    }
}

// 0x424E90
int ENGINE::CreateTexture(char *fname)
{
    try
    {
        char str[256];
        strcpy(str, "RESOURCE\\TEXTURES\\");
        strcat(str, fname);
        strcpy(strrchr(str, '.'), ".tf");

        for (int i = 0; i < 2048; ++i)
        {
            if (_strcmpi(m_textureEntries[i].m_name, str) == 0)
                return i;
        }

        int empty = 0;
        while (empty < 2048)
        {
            if (m_textureEntries[empty].m_name[0] == 0)
                break;
            ++empty;
        }
        if (empty == 2048)
            return INVALID_TEXTURE;

        strcpy(m_textureEntries[empty].m_name, str);
        if (m_textureEntries[empty].m_name[0] == '*')
            return INVALID_TEXTURE;

        HANDLE hFile = CreateFileA(m_textureEntries[empty].m_name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                   FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile == INVALID_HANDLE_VALUE)
        {
            char message[256];
            sprintf(message, "Can't open texture file %s", m_textureEntries[empty].m_name);
            ViewAs<ENGINE_SERVER>(&g_server)->SetErrorText(message);
            strcpy(m_textureEntries[empty].m_name, "*");
            return INVALID_TEXTURE;
        }

        G03_TEX_FILE_HEADER header;
        DWORD bytesRead;
        ReadFile(hFile, &header, sizeof(header), &bytesRead, NULL);
        if (g_server.m_config.textureDetail == 1)
            m_lowDetail = 1;
        if (m_lowDetail == 1 && header.m_mipCount > 1)
        {
            --header.m_mipCount;
            header.m_width >>= 1;
            header.m_height >>= 1;
        }
        m_textureEntries[empty].m_width = (int)header.m_width;
        m_textureEntries[empty].m_height = (int)header.m_height;
        if (header.m_format == 0)
        {
            m_textureEntries[empty].m_pixelFormat = 0;
        }
        else if (header.m_format == 1)
        {
            m_textureEntries[empty].m_pixelFormat = 1;
            header.m_mipCount = 1;
        }
        else
        {
            m_textureEntries[empty].m_pixelFormat = 2;
        }
        CloseHandle(hFile);
        return empty;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceEngineCreateTextureFile);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceEngineCreateTextureFile);
        throw;
    }
}

// 0x425190
void ENGINE::ReleaseLostTextures()
{
    for (int j = 0; j < 8; ++j)
        m_textureStages[j] = INVALID_TEXTURE;
    for (int i = 0; i < 2048; ++i)
    {
        if (m_textureEntries[i].m_surface && m_textureEntries[i].m_surface->IsLost())
        {
            m_textureEntries[i].m_texture->Release();
            m_textureEntries[i].m_texture = NULL;
            m_textureEntries[i].m_surface->Release();
            m_textureEntries[i].m_surface = NULL;
        }
    }
}

// 0x4251F0
// The reference body for this function is generated without optimization.
#pragma optimize("", off)
int ENGINE::BindTexture(int texIndex, int stage)
{
    HRESULT result;
    G03_TEX_FILE_HEADER textureHeader;
    DDSURFACEDESC2 desc;
    dword pixelFlags;
    IDirectDrawSurface4 *systemSurface;
    DWORD readCount;
    IDirect3DTexture2 *sourceTexture;
    int mipLevel;
    dword alphaBits;
    dword redBits;
    byte *pixelBuffer;
    int alphaBitDepth;
    IDirectDrawSurface4 *surfaceLevelPtr;
    DDSCAPS2 capsData;
    dword greenChannel;
    dword bMask;
    HANDLE handle;
    int lruIndex;
    unsigned int mipWidthSpan;
    unsigned int mipHeight;
    int usageWeight;
    int maxScore;
    int pendingReload;
    int index;
    int ageScore;

    if (texIndex == INVALID_TEXTURE)
    {
        return m_device->SetTexture(stage, NULL);
    }

    if (m_textureEntries[texIndex].m_pixelFormat == 1)
    {
        m_device->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, 1);
        m_device->SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        m_device->SetTextureStageState(stage, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    }
    else if (m_textureEntries[texIndex].m_pixelFormat == 0)
    {
        m_device->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, 0);
        m_device->SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        m_device->SetTextureStageState(stage, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
    }
    else
    {
        m_device->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, 0);
        m_device->SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        m_device->SetTextureStageState(stage, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    }

    m_textureEntries[texIndex].m_lastUsedFrame = m_frameCounter;
    if (m_textureStages[stage] == texIndex)
    {
        // The reference falls out of the function here without setting a result.
    }
    else
    {
        m_textureStages[stage] = texIndex;

        if (!m_textureEntries[texIndex].m_surface)
        {
reload:
            if (!m_textureEntries[texIndex].m_data)
            {
                if (m_textureEntries[texIndex].m_name[0] == '*')
                    return m_device->SetTexture(stage, NULL);
                handle = CreateFileA(m_textureEntries[texIndex].m_name, GENERIC_READ, FILE_SHARE_READ, NULL,
                                     OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
                ReadFile(handle, &textureHeader, sizeof(textureHeader), &readCount, NULL);
            }
            else
            {
                if (!m_textureEntries[texIndex].m_data->m_pixels)
                    return m_device->SetTexture(stage, NULL);
                textureHeader.m_width = m_textureEntries[texIndex].m_data->m_width;
                textureHeader.m_height = m_textureEntries[texIndex].m_data->m_height;
                textureHeader.m_mipCount = (byte)m_textureEntries[texIndex].m_data->m_flags;
                pixelBuffer = m_textureEntries[texIndex].m_data->m_pixels;
                textureHeader.m_format = (byte)m_textureEntries[texIndex].m_pixelFormat;
            }

            if (m_lowDetail == 1 && textureHeader.m_mipCount > 1)
            {
                --textureHeader.m_mipCount;
                SetFilePointer(handle, textureHeader.m_width * textureHeader.m_height * 2, NULL, FILE_CURRENT);
                pixelBuffer += textureHeader.m_width * textureHeader.m_height * 2;
                textureHeader.m_width >>= 1;
                textureHeader.m_height >>= 1;
            }

            m_textureEntries[texIndex].m_width = textureHeader.m_width;
            m_textureEntries[texIndex].m_height = textureHeader.m_height;

            switch (textureHeader.m_format)
            {
                case 0:
                    redBits = 0xF800;
                    greenChannel = 0x7E0;
                    bMask = 0x1F;
                    alphaBits = 0;
                    alphaBitDepth = 0;
                    pixelFlags = 0x40;
                    m_textureEntries[texIndex].m_pixelFormat = 0;
                    break;
                case 1:
                    redBits = 0x7C00;
                    greenChannel = 0x3E0;
                    bMask = 0x1F;
                    alphaBits = 0x8000;
                    alphaBitDepth = 1;
                    pixelFlags = 0x41;
                    m_textureEntries[texIndex].m_pixelFormat = 1;
                    textureHeader.m_mipCount = 1;
                    break;
                case 2:
                    redBits = 0xF00;
                    greenChannel = 0xF0;
                    bMask = 0xF;
                    alphaBits = 0xF000;
                    alphaBitDepth = 4;
                    pixelFlags = 0x41;
                    m_textureEntries[texIndex].m_pixelFormat = 2;
                    break;
            }

            memset(&desc, 0, sizeof(desc));
            desc.dwSize = sizeof(DDSURFACEDESC2);
            desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT | DDSD_MIPMAPCOUNT;
            desc.ddsCaps.dwCaps = DDSCAPS_SYSTEMMEMORY | DDSCAPS_COMPLEX | DDSCAPS_TEXTURE | DDSCAPS_MIPMAP;
            desc.dwMipMapCount = textureHeader.m_mipCount;
            desc.dwWidth = textureHeader.m_width;
            desc.dwHeight = textureHeader.m_height;
            desc.ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);
            desc.ddpfPixelFormat.dwFlags = pixelFlags;
            desc.ddpfPixelFormat.dwRGBBitCount = 16;
            desc.dwAlphaBitDepth = alphaBitDepth;
            desc.ddpfPixelFormat.dwRBitMask = redBits;
            desc.ddpfPixelFormat.dwGBitMask = greenChannel;
            desc.ddpfPixelFormat.dwBBitMask = bMask;
            desc.ddpfPixelFormat.dwRGBAlphaBitMask = alphaBits;

            result = m_ddraw->CreateSurface(&desc, &systemSurface, NULL);
            if (result != 0)
                return m_device->SetTexture(stage, NULL);

            result = systemSurface->QueryInterface(g03_iidTexture2, (void **)&sourceTexture);
            if (result != 0)
                return m_device->SetTexture(stage, NULL);

            surfaceLevelPtr = systemSurface;
            mipWidthSpan = textureHeader.m_width;
            mipHeight = textureHeader.m_height;
            for (mipLevel = 0; mipLevel < textureHeader.m_mipCount; mipLevel++)
            {
                if (mipLevel > 0)
                {
                    capsData.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_MIPMAP;
                    result = surfaceLevelPtr->GetAttachedSurface(&capsData, &surfaceLevelPtr);
                    if (result != 0)
                        return m_device->SetTexture(stage, NULL);
                }

                desc.dwSize = sizeof(DDSURFACEDESC2);
                result = surfaceLevelPtr->Lock(NULL, &desc, DDLOCK_WAIT, NULL);
                if (result != 0)
                    return m_device->SetTexture(stage, NULL);

                if (!m_textureEntries[texIndex].m_data)
                {
                    ReadFile(handle, desc.lpSurface, mipWidthSpan * mipHeight * 2, &readCount, NULL);
                }
                else
                {
                    memcpy(desc.lpSurface, pixelBuffer, mipWidthSpan * mipHeight * 2);
                    pixelBuffer += mipWidthSpan * mipHeight * 2;
                }
                surfaceLevelPtr->Unlock(NULL);
                mipWidthSpan >>= 1;
                mipHeight >>= 1;
            }

            if (!m_textureEntries[texIndex].m_data)
                CloseHandle(handle);

            memset(&desc, 0, sizeof(desc));
            desc.dwSize = sizeof(DDSURFACEDESC2);
            desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT | DDSD_MIPMAPCOUNT;
            desc.ddsCaps.dwCaps = 0x4405008;
            desc.dwMipMapCount = textureHeader.m_mipCount;
            desc.dwWidth = textureHeader.m_width;
            desc.dwHeight = textureHeader.m_height;
            desc.dwAlphaBitDepth = alphaBitDepth;
            desc.ddpfPixelFormat.dwRGBBitCount = 16;
            desc.ddpfPixelFormat.dwFlags = pixelFlags;
            desc.ddpfPixelFormat.dwRBitMask = redBits;
            desc.ddpfPixelFormat.dwGBitMask = greenChannel;
            desc.ddpfPixelFormat.dwBBitMask = bMask;
            desc.ddpfPixelFormat.dwRGBAlphaBitMask = alphaBits;

            for (;;)
            {
                m_availableVidMem = GetFreeVideoMemory();
                result = m_ddraw->CreateSurface(&desc, &m_textureEntries[texIndex].m_surface, NULL);
                if (result != 0)
                {
                    lruIndex = 0;
                    maxScore = 0;
                    for (index = 0; index < 2048; index++)
                    {
                        if (m_textureEntries[index].m_surface)
                        {
                            usageWeight = 2 - m_textureEntries[index].m_usage;
                            ageScore = m_textureEntries[index].m_width * m_textureEntries[index].m_height
                                       * (m_frameCounter - m_textureEntries[index].m_lastUsedFrame + 1) * usageWeight;
                            if (ageScore > maxScore)
                            {
                                maxScore = ageScore;
                                lruIndex = index;
                            }
                        }
                    }
                    // Preserved store from the reference (the value is not read).
                    pendingReload = 0;
                    if (m_lowDetail == 0)
                    {
                        if (m_textureEntries[lruIndex].m_lastUsedFrame >= m_frameCounter - 1)
                        {
                            sourceTexture->Release();
                            systemSurface->Release();
                            m_lowDetail = 1;
                            goto reload;
                        }
                        m_textureEntries[lruIndex].m_texture->Release();
                        m_textureEntries[lruIndex].m_texture = NULL;
                        m_textureEntries[lruIndex].m_surface->Release();
                        m_textureEntries[lruIndex].m_surface = NULL;
                        continue;
                    }
                    else
                    {
                        m_textureEntries[lruIndex].m_texture->Release();
                        m_textureEntries[lruIndex].m_texture = NULL;
                        m_textureEntries[lruIndex].m_surface->Release();
                        m_textureEntries[lruIndex].m_surface = NULL;
                        continue;
                    }
                }
                break;
            }

            result = m_textureEntries[texIndex].m_surface->QueryInterface(
                g03_iidTexture2, (void **)&m_textureEntries[texIndex].m_texture);
            if (result != 0)
                return m_device->SetTexture(stage, NULL);

            result = m_textureEntries[texIndex].m_texture->Load(sourceTexture);
            if (result != 0)
                return m_device->SetTexture(stage, NULL);

            sourceTexture->Release();
            systemSurface->Release();
            m_textureEntries[texIndex].m_width = textureHeader.m_width;
            m_textureEntries[texIndex].m_height = textureHeader.m_height;
            m_textureEntries[texIndex].m_usage = m_lowDetail;
        }

        result = m_device->SetTexture(stage, m_textureEntries[texIndex].m_texture);
    }
}

#pragma optimize("", on)

// 0x426050
int ENGINE::UpdateTextureCache()
{
    DDSCAPS2 caps;
    memset(&caps, 0, sizeof(caps));
    caps.dwCaps = DDSCAPS_TEXTURE;
    {
        DWORD total;
        DWORD freeMem;
        m_ddraw->GetAvailableVidMem(&caps, &total, &freeMem);
        m_availableVidMem = (int)freeMem;
    }

    int minFrame = m_frameCounter - m_textureTimeout;
    int freed = 0;
    g_loadedTextureCount = 0;
    g_textureNameCount = 0;
    g_loadedTextureBytes = 0;

    for (int i = 0; i < 2048; ++i)
    {
        if (m_textureEntries[i].m_name[0] != 0)
        {
            ++g_textureNameCount;
            if (m_textureEntries[i].m_surface)
            {
                ++g_loadedTextureCount;
                g_loadedTextureBytes += 2 * m_textureEntries[i].m_width * m_textureEntries[i].m_height;
            }
        }
        if (m_textureEntries[i].m_surface)
        {
            if (m_textureEntries[i].m_lastUsedFrame < minFrame)
            {
                m_textureEntries[i].m_texture->Release();
                m_textureEntries[i].m_texture = NULL;
                m_textureEntries[i].m_surface->Release();
                m_textureEntries[i].m_surface = NULL;

                DWORD total2;
                DWORD free2;
                memset(&caps, 0, sizeof(caps));
                caps.dwCaps = DDSCAPS_TEXTURE;
                m_ddraw->GetAvailableVidMem(&caps, &total2, &free2);
                m_availableVidMem = (int)free2;
                if (!g_server.m_config.textureDetail)
                    m_lowDetail = 0;
            }
            else if (!g_server.m_config.textureDetail && m_textureEntries[i].m_usage > m_lowDetail
                     && (m_availableVidMem - freed) >= 8 * m_textureEntries[i].m_width * m_textureEntries[i].m_height)
            {
                m_textureEntries[i].m_texture->Release();
                m_textureEntries[i].m_texture = NULL;
                m_textureEntries[i].m_surface->Release();
                m_textureEntries[i].m_surface = NULL;
                freed += (int)(2 * m_textureEntries[i].m_height * m_textureEntries[i].m_width * 1.3333f);
                m_lowDetail = 0;
            }
        }
    }
    ++m_frameCounter;
    return m_frameCounter;
}

// 0x426220
DDSURFACEDESC2 *ENGINE::GetTextureDesc(int index)
{
    memset(&g_surfaceDescScratch, 0, sizeof(g_surfaceDescScratch));
    g_surfaceDescScratch.dwSize = sizeof(DDSURFACEDESC2);
    if (index == -1)
    {
        m_renderSurface->GetSurfaceDesc(&g_surfaceDescScratch);
        return &g_surfaceDescScratch;
    }

    if (!m_textureEntries[index].m_surface)
    {
        g_surfaceDescScratch.dwWidth = m_textureEntries[index].m_width;
        g_surfaceDescScratch.dwHeight = m_textureEntries[index].m_height;
        g_surfaceDescScratch.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT | DDSD_MIPMAPCOUNT;
        g_surfaceDescScratch.ddsCaps.dwCaps = 0x4405008;
        g_surfaceDescScratch.dwMipMapCount = 1;
        g_surfaceDescScratch.ddpfPixelFormat.dwRGBBitCount = 16;
        if (!m_textureEntries[index].m_pixelFormat)
        {
            g_surfaceDescScratch.ddpfPixelFormat.dwRBitMask = 0xF800;
            g_surfaceDescScratch.ddpfPixelFormat.dwGBitMask = 0x7E0;
            g_surfaceDescScratch.ddpfPixelFormat.dwBBitMask = 0x1F;
            g_surfaceDescScratch.ddpfPixelFormat.dwFlags = 0x40;
        }
        else
        {
            g_surfaceDescScratch.ddpfPixelFormat.dwRBitMask = 0x7C00;
            g_surfaceDescScratch.ddpfPixelFormat.dwGBitMask = 0x3E0;
            g_surfaceDescScratch.ddpfPixelFormat.dwBBitMask = 0x1F;
            g_surfaceDescScratch.ddpfPixelFormat.dwRGBAlphaBitMask = 0x8000;
            g_surfaceDescScratch.dwAlphaBitDepth = 1;
            g_surfaceDescScratch.ddpfPixelFormat.dwFlags = 0x41;
        }
        return &g_surfaceDescScratch;
    }

    m_textureEntries[index].m_surface->GetSurfaceDesc(&g_surfaceDescScratch);
    return &g_surfaceDescScratch;
}

// 0x4264E0
void TakeScreenshot()
{
    G03_TGA_HEADER *header = &g_tgaHeader;
    header->m_width = (word)lpContext->m_screenWidth;
    header->m_height = (word)lpContext->m_screenHeight;

    FILE *stream = fopen(g_strScreenshotTgaName, "w+b");
    if (!stream)
        return;
    fwrite(header, 0x14, 1, stream);

    int pitch;
    byte *surface = (byte *)reinterpret_cast<ENGINE *>(lpContext)->LockScreen(&pitch);
    if (!surface)
        return;

    int row = 0;
    byte *rowPtr = surface + 2 * (((dword)pitch * (dword)lpContext->m_screenHeight) >> 1);
    if (lpContext->m_screenHeight > 0)
    {
        for (;;)
        {
            rowPtr -= 2 * ((dword)pitch >> 1);
            if (!reinterpret_cast<ENGINE *>(lpContext)->IsScreenFlipped())
            {
                memcpy(g_scanlineConvertBuffer, rowPtr, (dword)pitch);
            }
            else
            {
                __asm
                {
                    mov esi, rowPtr
                    mov edi, offset g_scanlineConvertBuffer
                    mov ecx, pitch
                    shr ecx, 1
                screenshot_conv_loop:
                    movzx eax, word ptr [esi]
                    mov ebx, eax
                    and eax, 1Fh
                    shr ebx, 1
                    and ebx, 7FE0h
                    or eax, ebx
                    mov word ptr [edi], ax
                    add esi, 2
                    add edi, 2
                    dec ecx
                    jnz screenshot_conv_loop
                }
            }
            fwrite(g_scanlineConvertBuffer, 2, lpContext->m_screenWidth, stream);
            ++row;
            if (row >= lpContext->m_screenHeight)
                break;
        }
    }
    reinterpret_cast<ENGINE *>(lpContext)->UnlockScreen();
    fclose(stream);

    ++g_strScreenshotTgaName[7];
    if (g_strScreenshotTgaName[7] > '9')
    {
        g_strScreenshotTgaName[7] = '0';
        ++g_strScreenshotTgaName[6];
        if (g_strScreenshotTgaName[6] > '9')
        {
            g_strScreenshotTgaName[6] = '0';
            ++g_strScreenshotTgaName[5];
            if (g_strScreenshotTgaName[5] > '9')
            {
                g_strScreenshotTgaName[5] = '0';
                ++g_strScreenshotTgaName[4];
            }
        }
    }
}

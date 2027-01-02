#include "g03_texture.h"
#include "g09_layer.h"
#include "g_global_params.h"
#include "g_view.h"
#include "pixel_convert.h"
static const char g_strTraceEngineCreateTextureName[] = "ENGINE::CreateTexture(char * uni_name)";
static const char g_strTraceEngineCreateTextureFile[] = "ENGINE::CreateTexture(char *fname)";

void *__cdecl operator new(unsigned int size);

int g_textureNameCount;
int g_loadedTextureCount;
int g_loadedTextureBytes;
DDSURFACEDESC2 g_surfaceDescScratch;
char g_emptyTextureName[ENGINE_EMPTY_TEXTURE_NAME_CAPACITY];
char g_emptySlotName[ENGINE_EMPTY_SLOT_NAME_CAPACITY];
byte g_scanlineConvertBuffer[ENGINE_SCANLINE_CONVERT_BUFFER_CAPACITY];

ENGINE_TGA_HEADER g_tgaHeader = {0, 0, 2, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0x10, 0, {0, 0}};

static const GUID g_iidTexture2 = {0x93281502, 0x8cf8, 0x11d0, {0x89, 0xab, 0x00, 0xa0, 0xc9, 0x05, 0x41, 0x29}};

void ENGINE::InitTextureCache()
{
    DDSCAPS2 caps;
    memset(&caps, 0, sizeof(caps));
    caps.dwCaps = DDSCAPS_TEXTURE;
    DWORD total;
    DWORD freeMem;
    LowDetail(*this) = 0;
    FrameCounter(*this) = 0;
    m_ddraw->GetAvailableVidMem(&caps, &total, &freeMem);
    m_textureTimeout = (int)((freeMem >> 10) / 10);
    if (m_textureTimeout < 300)
        m_textureTimeout = 300;

    for (int i = 0; i < (int)(ENGINE_TEXTURE_SLOT_CAPACITY); ++i)
    {
        strcpy(m_textureSlots[i].m_name, g_emptyTextureName);
        m_textureSlots[i].m_width = 0;
        m_textureSlots[i].m_height = 0;
        m_textureSlots[i].m_usage = 0;
        m_textureSlots[i].m_pixelFormat = 0;
        m_textureSlots[i].m_lastUsedFrame = -1;
        m_textureSlots[i].m_data = NULL;
        m_textureSlots[i].m_surface = NULL;
        m_textureSlots[i].m_texture = NULL;
    }
}

int ENGINE::ReleaseTextures()
{
    int result = 0;
    for (int i = 0; i < (int)(ENGINE_TEXTURE_SLOT_CAPACITY); ++i)
    {
        strcpy(m_textureSlots[i].m_name, g_emptySlotName);
        if (m_textureSlots[i].m_surface)
            m_textureSlots[i].m_surface->Release();
        IDirect3DTexture2 *texture = m_textureSlots[i].m_texture;
        result = (int)texture;
        if (texture)
            result = texture->Release();
    }
    return result;
}

int ENGINE::CreateTexture(char *uni_name, int, int width, int height, int format, int *outDataIndex)
{
    try
    {
        char uniqueName[256];
        wsprintfA(uniqueName, "@%s.tf", uni_name);

        int dataIndex = FindFreeEngineTextureIndex(m_textures, (int)(ENGINE_TEXTURE_CAPACITY));
        if (dataIndex == INVALID_TEXTURE)
        {
            if (outDataIndex)
            {
                *outDataIndex = INVALID_TEXTURE;
            }
            return INVALID_TEXTURE;
        }

        m_textures[dataIndex].m_width = width;
        m_textures[dataIndex].m_height = height;
        m_textures[dataIndex].m_mipCount = 1;
        int pixelCount = width * height;
        byte *pixels = (byte *)::operator new(2 * pixelCount);
        *outDataIndex = dataIndex;
        m_textures[dataIndex].m_pixels = pixels;

        for (int i = 0; i < (int)(ENGINE_TEXTURE_SLOT_CAPACITY); ++i)
        {
            if (_strcmpi(m_textureSlots[i].m_name, uniqueName) == 0)
                return i;
        }

        int empty = 0;
        while (empty < (int)(ENGINE_TEXTURE_SLOT_CAPACITY) && m_textureSlots[empty].m_name[0] != 0)
            ++empty;
        if (empty == (int)(ENGINE_TEXTURE_SLOT_CAPACITY))
            return INVALID_TEXTURE;

        strcpy(m_textureSlots[empty].m_name, uniqueName);
        if (m_textureSlots[empty].m_name[0] == '*')
            return INVALID_TEXTURE;

        m_textureSlots[empty].m_surface = NULL;
        m_textureSlots[empty].m_lastUsedFrame = 0;
        m_textureSlots[empty].m_usage = 0;
        m_textureSlots[empty].m_width = width;
        m_textureSlots[empty].m_height = height;
        m_textureSlots[empty].m_pixelFormat = format;
        m_textureSlots[empty].m_data = &m_textures[dataIndex];
        m_textureSlots[empty].m_width = m_textures[dataIndex].m_width;
        m_textureSlots[empty].m_height = m_textures[dataIndex].m_height;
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

int ENGINE::CreateTexture(char *fname)
{
    try
    {
        char str[256];
        strcpy(str, "RESOURCE\\TEXTURES\\");
        strcat(str, fname);
        strcpy(strrchr(str, '.'), ".tf");

        for (int i = 0; i < (int)(ENGINE_TEXTURE_SLOT_CAPACITY); ++i)
        {
            if (_strcmpi(m_textureSlots[i].m_name, str) == 0)
                return i;
        }

        int empty = 0;
        while (empty < (int)(ENGINE_TEXTURE_SLOT_CAPACITY))
        {
            if (m_textureSlots[empty].m_name[0] == 0)
                break;
            ++empty;
        }
        if (empty == (int)(ENGINE_TEXTURE_SLOT_CAPACITY))
            return INVALID_TEXTURE;

        strcpy(m_textureSlots[empty].m_name, str);
        if (m_textureSlots[empty].m_name[0] == '*')
            return INVALID_TEXTURE;

        HANDLE hFile = CreateFileA(m_textureSlots[empty].m_name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                   FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile == INVALID_HANDLE_VALUE)
        {
            char message[256];
            sprintf(message, "Can't open texture file %s", m_textureSlots[empty].m_name);
            g_server.SetErrorText(message);
            strcpy(m_textureSlots[empty].m_name, "*");
            return INVALID_TEXTURE;
        }

        ENGINE_TEXTURE_FILE_HEADER header;
        DWORD bytesRead;
        ReadFile(hFile, &header, sizeof(header), &bytesRead, NULL);
        if (g_server.m_config.textureDetail == 1)
            LowDetail(*this) = 1;
        if (LowDetail(*this) == 1 && header.m_mipCount > 1)
        {
            --header.m_mipCount;
            header.m_width >>= 1;
            header.m_height >>= 1;
        }
        m_textureSlots[empty].m_width = (int)header.m_width;
        m_textureSlots[empty].m_height = (int)header.m_height;
        if (header.m_format == 0)
        {
            m_textureSlots[empty].m_pixelFormat = 0;
        }
        else if (header.m_format == 1)
        {
            m_textureSlots[empty].m_pixelFormat = 1;
            header.m_mipCount = 1;
        }
        else
        {
            m_textureSlots[empty].m_pixelFormat = 2;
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

void ENGINE::ReleaseLostTextures()
{
    for (int j = 0; j < (int)(ENGINE_TEXTURE_STAGE_COUNT); ++j)
        m_textureStages[j] = INVALID_TEXTURE;
    for (int i = 0; i < (int)(ENGINE_TEXTURE_SLOT_CAPACITY); ++i)
    {
        if (m_textureSlots[i].m_surface && m_textureSlots[i].m_surface->IsLost())
        {
            m_textureSlots[i].m_texture->Release();
            m_textureSlots[i].m_texture = NULL;
            m_textureSlots[i].m_surface->Release();
            m_textureSlots[i].m_surface = NULL;
        }
    }
}

int ENGINE::BindTexture(int texIndex, int stage)
{
    HRESULT result = 0;
    ENGINE_TEXTURE_FILE_HEADER textureHeader;
    memset(&textureHeader, 0, sizeof(textureHeader));
    DDSURFACEDESC2 desc;
    dword pixelFlags = 0;
    IDirectDrawSurface4 *systemSurface = 0;
    DWORD readCount = 0;
    IDirect3DTexture2 *sourceTexture = 0;
    int mipLevel;
    dword alphaBits = 0;
    dword redBits = 0;
    byte *pixelBuffer = 0;
    int alphaBitDepth = 0;
    IDirectDrawSurface4 *surfaceLevelPtr = 0;
    DDSCAPS2 capsData;
    memset(&capsData, 0, sizeof(capsData));
    dword greenChannel = 0;
    dword bMask = 0;
    HANDLE handle = INVALID_HANDLE_VALUE;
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

    if (m_textureSlots[texIndex].m_pixelFormat == 1)
    {
        m_device->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, 1);
        m_device->SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        m_device->SetTextureStageState(stage, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    }
    else if (m_textureSlots[texIndex].m_pixelFormat == 0)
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

    m_textureSlots[texIndex].m_lastUsedFrame = FrameCounter(*this);
    if (m_textureStages[stage] == texIndex)
        return 0;
    m_textureStages[stage] = texIndex;

    if (!m_textureSlots[texIndex].m_surface)
    {
        for (;;)
        {
            bool reloadNeeded = false;
            if (!m_textureSlots[texIndex].m_data)
            {
                if (m_textureSlots[texIndex].m_name[0] == '*')
                {
                    return m_device->SetTexture(stage, NULL);
                }
                handle = CreateFileA(
                    m_textureSlots[texIndex].m_name,
                    GENERIC_READ,
                    FILE_SHARE_READ,
                    NULL,
                    OPEN_EXISTING,
                    FILE_ATTRIBUTE_NORMAL,
                    NULL);
                if (handle == INVALID_HANDLE_VALUE)
                {
                    return m_device->SetTexture(stage, NULL);
                }
                memset(&textureHeader, 0, sizeof(textureHeader));
                if (!ReadFile(handle, &textureHeader, sizeof(textureHeader), &readCount, NULL))
                {
                    CloseHandle(handle);
                    handle = INVALID_HANDLE_VALUE;
                    return m_device->SetTexture(stage, NULL);
                }
            }
            else
            {
                if (!m_textureSlots[texIndex].m_data->m_pixels)
                {
                    return m_device->SetTexture(stage, NULL);
                }
                memset(&textureHeader, 0, sizeof(textureHeader));
                textureHeader.m_width = m_textureSlots[texIndex].m_data->m_width;
                textureHeader.m_height = m_textureSlots[texIndex].m_data->m_height;
                textureHeader.m_mipCount = (byte)m_textureSlots[texIndex].m_data->m_mipCount;
                pixelBuffer = m_textureSlots[texIndex].m_data->m_pixels;
                textureHeader.m_format = (byte)m_textureSlots[texIndex].m_pixelFormat;
            }

            if (LowDetail(*this) == 1 && textureHeader.m_mipCount > 1)
            {
                --textureHeader.m_mipCount;
                if (m_textureSlots[texIndex].m_data)
                {
                    if (pixelBuffer)
                    {
                        pixelBuffer += textureHeader.m_width * textureHeader.m_height * 2;
                    }
                }
                else
                {
                    SetFilePointer(handle, textureHeader.m_width * textureHeader.m_height * 2, NULL, FILE_CURRENT);
                }
                textureHeader.m_width >>= 1;
                textureHeader.m_height >>= 1;
            }

                m_textureSlots[texIndex].m_width = textureHeader.m_width;
                m_textureSlots[texIndex].m_height = textureHeader.m_height;

                switch (textureHeader.m_format)
                {
                    case 0:
                        redBits = 0xF800;
                        greenChannel = 0x7E0;
                        bMask = 0x1F;
                        alphaBits = 0;
                        alphaBitDepth = 0;
                        pixelFlags = 0x40;
                        m_textureSlots[texIndex].m_pixelFormat = 0;
                        break;
                    case 1:
                        redBits = 0x7C00;
                        greenChannel = 0x3E0;
                        bMask = 0x1F;
                        alphaBits = 0x8000;
                        alphaBitDepth = 1;
                        pixelFlags = 0x41;
                        m_textureSlots[texIndex].m_pixelFormat = 1;
                        textureHeader.m_mipCount = 1;
                        break;
                    case 2:
                        redBits = 0xF00;
                        greenChannel = 0xF0;
                        bMask = 0xF;
                        alphaBits = 0xF000;
                        alphaBitDepth = 4;
                        pixelFlags = 0x41;
                        m_textureSlots[texIndex].m_pixelFormat = 2;
                        break;
                    default:
                        if (handle != INVALID_HANDLE_VALUE)
                        {
                            CloseHandle(handle);
                            handle = INVALID_HANDLE_VALUE;
                        }
                        return m_device->SetTexture(stage, NULL);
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
                {
                    if (handle != INVALID_HANDLE_VALUE)
                    {
                        CloseHandle(handle);
                        handle = INVALID_HANDLE_VALUE;
                    }
                    return m_device->SetTexture(stage, NULL);
                }

                result = systemSurface->QueryInterface(g_iidTexture2, (void **)&sourceTexture);
                if (result != 0)
                {
                    systemSurface->Release();
                    if (handle != INVALID_HANDLE_VALUE)
                    {
                        CloseHandle(handle);
                        handle = INVALID_HANDLE_VALUE;
                    }
                    return m_device->SetTexture(stage, NULL);
                }

                surfaceLevelPtr = systemSurface;
                mipWidthSpan = textureHeader.m_width;
                mipHeight = textureHeader.m_height;
                for (mipLevel = 0; mipLevel < textureHeader.m_mipCount; mipLevel++)
                {
                    if (mipLevel > 0)
                    {
                        memset(&capsData, 0, sizeof(capsData));
                        capsData.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_MIPMAP;
                        result = surfaceLevelPtr->GetAttachedSurface(&capsData, &surfaceLevelPtr);
                        if (result != 0)
                        {
                            sourceTexture->Release();
                            systemSurface->Release();
                            if (handle != INVALID_HANDLE_VALUE)
                            {
                                CloseHandle(handle);
                                handle = INVALID_HANDLE_VALUE;
                            }
                            return m_device->SetTexture(stage, NULL);
                        }
                    }

                    desc.dwSize = sizeof(DDSURFACEDESC2);
                    result = surfaceLevelPtr->Lock(NULL, &desc, DDLOCK_WAIT, NULL);
                    if (result != 0)
                    {
                        sourceTexture->Release();
                        systemSurface->Release();
                        if (handle != INVALID_HANDLE_VALUE)
                        {
                            CloseHandle(handle);
                            handle = INVALID_HANDLE_VALUE;
                        }
                        return m_device->SetTexture(stage, NULL);
                    }

                    if (!m_textureSlots[texIndex].m_data)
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

                if (!m_textureSlots[texIndex].m_data)
                {
                    CloseHandle(handle);
                    handle = INVALID_HANDLE_VALUE;
                }

                memset(&desc, 0, sizeof(desc));
                desc.dwSize = sizeof(DDSURFACEDESC2);
                desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT | DDSD_MIPMAPCOUNT;
                desc.ddsCaps.dwCaps = 0x4405008;
                desc.dwMipMapCount = textureHeader.m_mipCount;
                desc.dwWidth = textureHeader.m_width;
                desc.dwHeight = textureHeader.m_height;
                desc.dwAlphaBitDepth = alphaBitDepth;
                desc.ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);
                desc.ddpfPixelFormat.dwRGBBitCount = 16;
                desc.ddpfPixelFormat.dwFlags = pixelFlags;
                desc.ddpfPixelFormat.dwRBitMask = redBits;
                desc.ddpfPixelFormat.dwGBitMask = greenChannel;
                desc.ddpfPixelFormat.dwBBitMask = bMask;
                desc.ddpfPixelFormat.dwRGBAlphaBitMask = alphaBits;

                for (;;)
                {
                    AvailableVidMem(*this) = GetFreeVideoMemory();
                    result = m_ddraw->CreateSurface(&desc, &m_textureSlots[texIndex].m_surface, NULL);
                    if (result != 0)
                    {
                        lruIndex = 0;
                        maxScore = 0;
                        for (index = 0; index < (int)(ENGINE_TEXTURE_SLOT_CAPACITY); index++)
                        {
                            if (m_textureSlots[index].m_surface)
                            {
                                usageWeight = 2 - m_textureSlots[index].m_usage;
                                ageScore = m_textureSlots[index].m_width * m_textureSlots[index].m_height
                                           * (FrameCounter(*this) - m_textureSlots[index].m_lastUsedFrame + 1)
                                           * usageWeight;
                                if (ageScore > maxScore)
                                {
                                    maxScore = ageScore;
                                    lruIndex = index;
                                }
                            }
                        }
                        pendingReload = 0;
                        if (LowDetail(*this) == 0)
                        {
                            if (m_textureSlots[lruIndex].m_lastUsedFrame >= FrameCounter(*this) - 1)
                            {
                                sourceTexture->Release();
                                systemSurface->Release();
                                LowDetail(*this) = 1;
                                reloadNeeded = true;
                                break;
                            }
                            m_textureSlots[lruIndex].m_texture->Release();
                            m_textureSlots[lruIndex].m_texture = NULL;
                            m_textureSlots[lruIndex].m_surface->Release();
                            m_textureSlots[lruIndex].m_surface = NULL;
                            continue;
                        }
                        else
                        {
                            m_textureSlots[lruIndex].m_texture->Release();
                            m_textureSlots[lruIndex].m_texture = NULL;
                            m_textureSlots[lruIndex].m_surface->Release();
                            m_textureSlots[lruIndex].m_surface = NULL;
                            continue;
                        }
                    }
                    break;
                }

                if (reloadNeeded)
                    continue;

                result = m_textureSlots[texIndex].m_surface->QueryInterface(
                    g_iidTexture2, (void **)&m_textureSlots[texIndex].m_texture);
                if (result != 0)
                {
                    sourceTexture->Release();
                    systemSurface->Release();
                    return m_device->SetTexture(stage, NULL);
                }

                result = m_textureSlots[texIndex].m_texture->Load(sourceTexture);
                if (result != 0)
                {
                    sourceTexture->Release();
                    systemSurface->Release();
                    return m_device->SetTexture(stage, NULL);
                }

                sourceTexture->Release();
                systemSurface->Release();
                m_textureSlots[texIndex].m_width = textureHeader.m_width;
                m_textureSlots[texIndex].m_height = textureHeader.m_height;
                m_textureSlots[texIndex].m_usage = LowDetail(*this);
                break;
            }
    }

        result = m_device->SetTexture(stage, m_textureSlots[texIndex].m_texture);
        return result;
}


int ENGINE::UpdateTextureCache()
{
    DDSCAPS2 caps;
    memset(&caps, 0, sizeof(caps));
    caps.dwCaps = DDSCAPS_TEXTURE;
    {
        DWORD total;
        DWORD freeMem;
        m_ddraw->GetAvailableVidMem(&caps, &total, &freeMem);
        AvailableVidMem(*this) = (int)freeMem;
    }

    int minFrame = FrameCounter(*this) - m_textureTimeout;
    int freed = 0;
    g_loadedTextureCount = 0;
    g_textureNameCount = 0;
    g_loadedTextureBytes = 0;

    for (int i = 0; i < (int)(ENGINE_TEXTURE_SLOT_CAPACITY); ++i)
    {
        if (m_textureSlots[i].m_name[0] != 0)
        {
            ++g_textureNameCount;
            if (m_textureSlots[i].m_surface)
            {
                ++g_loadedTextureCount;
                g_loadedTextureBytes += sizeof(word) * m_textureSlots[i].m_width * m_textureSlots[i].m_height;
            }
        }
        if (m_textureSlots[i].m_surface)
        {
            if (m_textureSlots[i].m_lastUsedFrame < minFrame)
            {
                m_textureSlots[i].m_texture->Release();
                m_textureSlots[i].m_texture = NULL;
                m_textureSlots[i].m_surface->Release();
                m_textureSlots[i].m_surface = NULL;

                DWORD totalBytes;
                DWORD freeBytes;
                memset(&caps, 0, sizeof(caps));
                caps.dwCaps = DDSCAPS_TEXTURE;
                m_ddraw->GetAvailableVidMem(&caps, &totalBytes, &freeBytes);
                AvailableVidMem(*this) = (int)freeBytes;
                if (!g_server.m_config.textureDetail)
                    LowDetail(*this) = 0;
            }
            else if (!g_server.m_config.textureDetail && m_textureSlots[i].m_usage > LowDetail(*this)
                     && (AvailableVidMem(*this) - freed) >= 8 * m_textureSlots[i].m_width * m_textureSlots[i].m_height)
            {
                m_textureSlots[i].m_texture->Release();
                m_textureSlots[i].m_texture = NULL;
                m_textureSlots[i].m_surface->Release();
                m_textureSlots[i].m_surface = NULL;
                freed += (int)(2 * m_textureSlots[i].m_height * m_textureSlots[i].m_width * 1.3333f);
                LowDetail(*this) = 0;
            }
        }
    }
    ++FrameCounter(*this);
    return FrameCounter(*this);
}

DDSURFACEDESC2 *ENGINE::GetTextureDesc(int index)
{
    memset(&g_surfaceDescScratch, 0, sizeof(g_surfaceDescScratch));
    g_surfaceDescScratch.dwSize = sizeof(DDSURFACEDESC2);
    if (index == -1)
    {
        m_renderSurface->GetSurfaceDesc(&g_surfaceDescScratch);
        return &g_surfaceDescScratch;
    }

    if (!m_textureSlots[index].m_surface)
    {
        g_surfaceDescScratch.dwWidth = m_textureSlots[index].m_width;
        g_surfaceDescScratch.dwHeight = m_textureSlots[index].m_height;
        g_surfaceDescScratch.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT | DDSD_MIPMAPCOUNT;
        g_surfaceDescScratch.ddsCaps.dwCaps = 0x4405008;
        g_surfaceDescScratch.dwMipMapCount = 1;
        g_surfaceDescScratch.ddpfPixelFormat.dwRGBBitCount = 16;
        if (!m_textureSlots[index].m_pixelFormat)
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

    m_textureSlots[index].m_surface->GetSurfaceDesc(&g_surfaceDescScratch);
    return &g_surfaceDescScratch;
}

void TakeScreenshot()
{
    ENGINE_TGA_HEADER *header = &g_tgaHeader;
    header->m_width = (word)lpContext->m_screenWidth;
    header->m_height = (word)lpContext->m_screenHeight;

    FILE *stream = fopen(g_strScreenshotTgaName, "w+b");
    if (!stream)
        return;
    fwrite(header, sizeof(ENGINE_TGA_HEADER), 1, stream);

    int pitch;
    byte *surface = (byte *)lpContext->LockScreen(&pitch);
    if (!surface)
        return;

    int row = 0;
    word *rowPtr = reinterpret_cast<word *>(surface) + (((dword)pitch * (dword)lpContext->m_screenHeight) >> 1);
    if (lpContext->m_screenHeight > 0)
    {
        for (;;)
        {
            rowPtr -= (dword)pitch >> 1;
            if (!lpContext->IsScreenFlipped())
            {
                memcpy(g_scanlineConvertBuffer, rowPtr, (dword)pitch);
            }
            else
            {
                word *convertBuffer = reinterpret_cast<word *>(g_scanlineConvertBuffer);
                int wordCount = pitch >> 1;
                for (int convertIndex = 0; convertIndex < wordCount; ++convertIndex)
                {
                    convertBuffer[convertIndex] = ConvertRgb565ToRgb555(rowPtr[convertIndex]);
                }
            }
            fwrite(g_scanlineConvertBuffer, 2, lpContext->m_screenWidth, stream);
            ++row;
            if (row >= lpContext->m_screenHeight)
                break;
        }
    }
    lpContext->UnlockScreen();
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

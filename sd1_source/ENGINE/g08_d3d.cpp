#include "g08_geometry.h"
#include "g_view.h"
#include <string.h>

extern const float g_f_half;

unsigned int g_gammaRamp[ENGINE_GAMMA_RAMP_ENTRIES];

const GUID g_guidDirect3DHalDevice = {0x84E63DE0, 0x46AA, 0x11CF, {0x81, 0x6F, 0x00, 0x00, 0xC0, 0x20, 0x15, 0x6E}};
const GUID g_guidDirect3D3 = {0xBB223240, 0xE72B, 0x11D0, {0xA9, 0xB4, 0x00, 0xAA, 0x00, 0xC0, 0x99, 0x3E}};
const GUID g_guidDirectDrawGammaControl = {
    0x69C11C3E, 0xB46B, 0x11D1, {0xAD, 0x7A, 0x00, 0xC0, 0x4F, 0xC2, 0x9B, 0x4E}};
const GUID g_guidDirectDraw4 = {0x9C59509A, 0x39BD, 0x11D1, {0x8C, 0x4A, 0x00, 0xC0, 0x4F, 0xD9, 0x30, 0xC5}};
const GUID g_guidDirectDrawClass = {0xD7B70EE0, 0x4340, 0x11CF, {0xB0, 0x63, 0x00, 0x20, 0xAF, 0xC2, 0xCD, 0x35}};

void ENGINE::FlipToGDISurface()
{
    if ((m_flags & 1) == 0)
    {
        m_ddraw->lpVtbl->FlipToGDISurface(m_ddraw);
    }
}

const char *ENGINE::SetDisplayMode(int adapterIndex, int width, int height, int colorDepth, int flags, HWND hwnd)
{
    m_screenWidth = width;
    m_screenHeight = height;
    m_flags = flags;
    m_hwnd = hwnd;
    m_centerX = (float)(width / 2);
    m_projScale = 1.0f;
    m_gamma = 0.05f;
    g_alphaRamp = (byte *)g_gammaRamp;
    m_centerY = (float)(height / 2);

    SetProjection(1.2272952f, (float)width - 1.0f, (float)height - 51.0f, (float)width * g_f_half - g_f_half,
                  (float)height * g_f_half - 25.5f);

    m_gammaControl = 0;
    m_lockedScreen = 0;
    m_device = 0;
    m_viewport = 0;
    m_renderSurface = 0;
    m_primarySurface = 0;
    m_d3d = 0;
    m_ddraw = 0;

    memset(m_sprites, 0, sizeof(m_sprites));
    for (int i = 0; i < (int)(sizeof(m_textures) / sizeof(m_textures[0])); ++i)
        m_textures[i].m_pixels = 0;
    memset(m_textures, 0, sizeof(m_textures));

    HRESULT hr = CoInitialize(0);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = CoCreateInstance(g_guidDirectDrawClass, 0, 7, g_guidDirectDraw4, (void **)&m_ddraw);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_ddraw->lpVtbl->Initialize(m_ddraw, &m_deviceGuids[adapterIndex]);
    if (hr)
        return DirectDrawErrorMessage(hr);

    if ((m_flags & 1) != 0)
        hr = m_ddraw->lpVtbl->SetCooperativeLevel(m_ddraw, m_hwnd, DDSCL_NORMAL);
    else
        hr = m_ddraw->lpVtbl->SetCooperativeLevel(m_ddraw, m_hwnd, 0x13);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_ddraw->lpVtbl->QueryInterface(m_ddraw, g_guidDirect3D3, (void **)&m_d3d);
    if (hr)
        return DirectDrawErrorMessage(hr);

    if ((m_flags & 1) == 0)
    {
        hr = m_ddraw->lpVtbl->SetDisplayMode(m_ddraw, m_screenWidth, m_screenHeight, colorDepth, 0, 0);
        if (hr)
            return DirectDrawErrorMessage(hr);
    }

    DDSCAPS2 caps;
    DWORD total;
    memset(&caps, 0, sizeof(caps));
    caps.dwCaps = 0x10002000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps, &total, &m_vidMemCaps10002000Free);
    caps.dwCaps = 0x1000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps, &total, &m_vidMemCaps1000Free);

    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);
    if ((m_flags & 1) == 0)
    {
        int needed = m_screenHeight * m_screenWidth * 8;
        desc.dwFlags = 0x21;
        desc.ddsCaps.dwCaps = 0x6218;
        if (m_vidMemCaps1000Free == 0)
            desc.dwBackBufferCount = ((int)(m_vidMemCaps10002000Free - needed) > 0x400000) + 1;
        else
            desc.dwBackBufferCount = ((int)m_vidMemCaps10002000Free >= needed) + 1;
    }
    else
    {
        desc.dwFlags = 0x1;
        desc.ddsCaps.dwCaps = 0x4200;
    }

    hr = m_ddraw->lpVtbl->CreateSurface(m_ddraw, &desc, &m_primarySurface, 0);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = DirectDrawCreateClipper(0, &m_clipper, 0);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_clipper->lpVtbl->SetHWnd(m_clipper, 0, m_hwnd);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_primarySurface->lpVtbl->SetClipper(m_primarySurface, m_clipper);
    if (hr)
    {
        m_clipper->lpVtbl->Release(m_clipper);
        return DirectDrawErrorMessage(hr);
    }
    m_clipper->lpVtbl->Release(m_clipper);

    DDPIXELFORMAT pf;
    memset(&pf, 0, sizeof(pf));
    pf.dwSize = sizeof(DDPIXELFORMAT);
    m_primarySurface->lpVtbl->GetPixelFormat(m_primarySurface, &pf);
    if (pf.dwGBitMask == 0x7E0)
        m_is565 = 1;
    else
        m_is565 = 0;

    DDBLTFX fx;
    if ((m_flags & 1) == 0)
    {
        caps.dwCaps = DDSCAPS_BACKBUFFER;
        hr = m_primarySurface->lpVtbl->GetAttachedSurface(m_primarySurface, &caps, &m_renderSurface);
        if (hr)
            return DirectDrawErrorMessage(hr);

        fx.dwSize = sizeof(DDBLTFX);
        fx.dwFillColor = 0;
        m_renderSurface->lpVtbl->Blt(m_renderSurface, 0, 0, 0, DDBLT_WAIT | DDBLT_COLORFILL, &fx);
        m_primarySurface->lpVtbl->Flip(m_primarySurface, 0, 1);
        fx.dwSize = sizeof(DDBLTFX);
        fx.dwFillColor = 0;
        m_renderSurface->lpVtbl->Blt(m_renderSurface, 0, 0, 0, DDBLT_WAIT | DDBLT_COLORFILL, &fx);
        m_primarySurface->lpVtbl->Flip(m_primarySurface, 0, 1);
        fx.dwSize = sizeof(DDBLTFX);
        fx.dwFillColor = 0;
        m_renderSurface->lpVtbl->Blt(m_renderSurface, 0, 0, 0, DDBLT_WAIT | DDBLT_COLORFILL, &fx);
        m_primarySurface->lpVtbl->Flip(m_primarySurface, 0, 1);
    }
    else
    {
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(DDSURFACEDESC2);
        desc.dwFlags = 0x1007;
        desc.ddsCaps.dwCaps = 0x6000;
        desc.dwWidth = m_screenWidth;
        desc.dwHeight = m_screenHeight;
        desc.ddpfPixelFormat = pf;
        hr = m_ddraw->lpVtbl->CreateSurface(m_ddraw, &desc, &m_renderSurface, 0);
        if (hr)
            return DirectDrawErrorMessage(hr);
    }

    {
        DDBLTFX clearFx;
        clearFx.dwSize = sizeof(DDBLTFX);
        clearFx.dwFillColor = 0;
        m_renderSurface->lpVtbl->Blt(m_renderSurface, 0, 0, 0, DDBLT_WAIT | DDBLT_COLORFILL, &clearFx);
    }

    DDPIXELFORMAT zpf = pf;
    zpf.dwFlags = 0x400;
    zpf.dwRGBBitCount = 0x10;
    zpf.dwRBitMask = 0;
    zpf.dwGBitMask = 0xFFFF;
    zpf.dwBBitMask = 0;
    zpf.dwRGBAlphaBitMask = 0;

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);
    desc.dwFlags = 0x1007;
    desc.ddsCaps.dwCaps = 0x24000;
    desc.dwWidth = m_screenWidth;
    desc.dwHeight = m_screenHeight;
    desc.ddpfPixelFormat = zpf;
    hr = m_ddraw->lpVtbl->CreateSurface(m_ddraw, &desc, &m_zbufferSurface, 0);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_renderSurface->lpVtbl->AddAttachedSurface(m_renderSurface, m_zbufferSurface);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_d3d->lpVtbl->CreateDevice(m_d3d, g_guidDirect3DHalDevice, m_renderSurface, &m_device, 0);
    if (hr)
        return D3DErrorMessage(hr);

    hr = m_d3d->lpVtbl->CreateViewport(m_d3d, &m_viewport, 0);
    if (hr)
        return D3DErrorMessage(hr);

    m_device->lpVtbl->AddViewport(m_device, m_viewport);

    D3DVIEWPORT2 vp;
    memset(&vp, 0, sizeof(vp));
    vp.dwSize = sizeof(D3DVIEWPORT2);
    vp.dwX = 0;
    vp.dwY = 0;
    vp.dwWidth = m_screenWidth;
    vp.dwHeight = m_screenHeight;
    vp.dvClipX = -1.0f;
    vp.dvClipWidth = 2.0f;
    vp.dvMinZ = 0.0f;
    vp.dvMaxZ = 1.0f;
    float aspect = ((float)m_screenHeight + (float)m_screenHeight) / (float)m_screenWidth;
    vp.dvClipHeight = aspect;
    vp.dvClipY = aspect * g_f_half;

    hr = m_viewport->lpVtbl->SetViewport2(m_viewport, &vp);
    if (hr)
        return D3DErrorMessage(hr);

    hr = m_device->lpVtbl->SetCurrentViewport(m_device, m_viewport);
    if (hr)
        return D3DErrorMessage(hr);

    D3DDEVICEDESC hwDesc;
    D3DDEVICEDESC swDesc;
    memset(&hwDesc, 0, sizeof(hwDesc));
    memset(&swDesc, 0, sizeof(swDesc));
    hwDesc.dwSize = sizeof(D3DDEVICEDESC);
    swDesc.dwSize = sizeof(D3DDEVICEDESC);
    hwDesc.dwFlags = 0x40;
    swDesc.dwFlags = 0x40;
    m_device->lpVtbl->GetCaps(m_device, &hwDesc, &swDesc);

    BYTE filterCaps = (BYTE)hwDesc.dpcTriCaps.dwTextureFilterCaps;
    dword filter;
    if (filterCaps & 0x20)
        filter = 6;
    else if (filterCaps & 0x10)
        filter = 5;
    else if (filterCaps & 0x08)
        filter = 4;
    else if (filterCaps & 0x04)
        filter = 3;
    else if (filterCaps & 0x02)
        filter = 2;
    else
        filter = (dword)&m_gammaControl;

    caps.dwCaps = 0x10001000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps, &total, &m_vidMemCaps10002000Free);
    caps.dwCaps = 0x20001000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps, &total, &m_vidMemCaps1000Free);

    InitTextureCache();

    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ZENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ZWRITEENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ZFUNC, D3DCMP_GREATEREQUAL);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_SHADEMODE, D3DSHADE_GOURAUD);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_DITHERENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREPERSPECTIVE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREMIN, filter);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_LINEAR);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_FILLMODE, D3DFILL_SOLID);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);

    if ((m_flags & 4) != 0)
    {
        if (m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ANTIALIAS, D3DANTIALIAS_SORTINDEPENDENT) != 0)
            m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ANTIALIAS, D3DANTIALIAS_SORTDEPENDENT);
    }
    else
    {
        m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ANTIALIAS, D3DANTIALIAS_NONE);
    }

    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHABLENDENABLE, 0);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHATESTENABLE, 0);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREMAPBLEND, D3DTBLEND_MODULATE);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHAFUNC, D3DCMP_EQUAL);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHAREF, 0);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_FOGENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_FOGCOLOR, 0xFFFFFF);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_SPECULARENABLE, 1);

    for (int stage = 0; stage < 8; ++stage)
    {
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_TEXCOORDINDEX, 0);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_COLORARG2, D3DTA_CURRENT);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_COLOROP, D3DTOP_DISABLE);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_MINFILTER, D3DTFN_LINEAR);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_MIPFILTER, D3DTFP_LINEAR);
    }
    m_device->lpVtbl->SetTextureStageState(m_device, 0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    m_device->lpVtbl->SetTextureStageState(m_device, 1, D3DTSS_TEXCOORDINDEX, 1);

    memset(g_alphaRamp, 0xFF, sizeof(g_gammaRamp));
    SetClipScaleB(0x43800000u);

    hr = m_primarySurface->lpVtbl->QueryInterface(m_primarySurface, g_guidDirectDrawGammaControl,
                                                  (void **)&m_gammaControl);
    if (hr)
        return DirectDrawErrorMessage(hr);
    return 0;
}

char *ENGINE::ResetDirect3D(int width, int height)
{
    if (m_gammaControl)
    {
        m_gammaControl->lpVtbl->Release(m_gammaControl);
        m_gammaControl = 0;
    }
    if (m_device)
    {
        m_device->lpVtbl->Release(m_device);
        m_device = 0;
    }
    if (m_viewport)
    {
        m_viewport->lpVtbl->Release(m_viewport);
        m_viewport = 0;
    }
    if (m_zbufferSurface)
    {
        m_zbufferSurface->lpVtbl->Release(m_zbufferSurface);
        m_zbufferSurface = 0;
    }
    if (m_renderSurface)
    {
        m_renderSurface->lpVtbl->Release(m_renderSurface);
        m_renderSurface = 0;
    }
    if (m_primarySurface)
    {
        m_primarySurface->lpVtbl->Release(m_primarySurface);
        m_primarySurface = 0;
    }

    m_screenWidth = width;
    m_screenHeight = height;
    m_centerX = (float)(width / 2);
    m_centerY = (float)(height / 2);
    m_projScale = 1.0f;

    SetProjection(1.2272952f, (float)width - 1.0f, (float)height - 51.0f, (float)width * g_f_half - g_f_half,
                  (float)height * g_f_half - 25.5f);

    HRESULT hr;
    if ((m_flags & 1) == 0)
    {
        hr = m_ddraw->lpVtbl->SetDisplayMode(m_ddraw, m_screenWidth, m_screenHeight, 16, 0, 0);
        if (hr)
            return DirectDrawErrorMessage(hr);
    }

    DDSCAPS2 caps;
    DWORD total;
    memset(&caps, 0, sizeof(caps));
    caps.dwCaps = 0x10002000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps, &total, &m_vidMemCaps10002000Free);
    caps.dwCaps = 0x1000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps, &total, &m_vidMemCaps1000Free);

    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);
    if ((m_flags & 1) == 0)
    {
        int needed = 8 * m_screenWidth * m_screenHeight;
        desc.dwFlags = 0x21;
        desc.ddsCaps.dwCaps = 0x6218;
        if (m_vidMemCaps1000Free == 0)
            desc.dwBackBufferCount = ((int)(m_vidMemCaps10002000Free - needed) > 0x400000) + 1;
        else
            desc.dwBackBufferCount = ((int)m_vidMemCaps10002000Free >= needed) + 1;
    }
    else
    {
        desc.dwFlags = 0x1;
        desc.ddsCaps.dwCaps = 0x4200;
    }

    hr = m_ddraw->lpVtbl->CreateSurface(m_ddraw, &desc, &m_primarySurface, 0);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = DirectDrawCreateClipper(0, &m_clipper, 0);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_clipper->lpVtbl->SetHWnd(m_clipper, 0, m_hwnd);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_primarySurface->lpVtbl->SetClipper(m_primarySurface, m_clipper);
    if (hr)
    {
        m_clipper->lpVtbl->Release(m_clipper);
        return DirectDrawErrorMessage(hr);
    }
    m_clipper->lpVtbl->Release(m_clipper);

    DDPIXELFORMAT pf;
    memset(&pf, 0, sizeof(pf));
    pf.dwSize = sizeof(DDPIXELFORMAT);
    m_primarySurface->lpVtbl->GetPixelFormat(m_primarySurface, &pf);
    if (pf.dwGBitMask == 0x7E0)
        m_is565 = 1;
    else
        m_is565 = 0;

    DDBLTFX fx;
    if ((m_flags & 1) == 0)
    {
        caps.dwCaps = DDSCAPS_BACKBUFFER;
        hr = m_primarySurface->lpVtbl->GetAttachedSurface(m_primarySurface, &caps, &m_renderSurface);
        if (hr)
            return DirectDrawErrorMessage(hr);

        fx.dwSize = sizeof(DDBLTFX);
        fx.dwFillColor = 0;
        m_renderSurface->lpVtbl->Blt(m_renderSurface, 0, 0, 0, DDBLT_WAIT | DDBLT_COLORFILL, &fx);
        m_primarySurface->lpVtbl->Flip(m_primarySurface, 0, 1);
        fx.dwSize = sizeof(DDBLTFX);
        fx.dwFillColor = 0;
        m_renderSurface->lpVtbl->Blt(m_renderSurface, 0, 0, 0, DDBLT_WAIT | DDBLT_COLORFILL, &fx);
        m_primarySurface->lpVtbl->Flip(m_primarySurface, 0, 1);
        fx.dwSize = sizeof(DDBLTFX);
        fx.dwFillColor = 0;
        m_renderSurface->lpVtbl->Blt(m_renderSurface, 0, 0, 0, DDBLT_WAIT | DDBLT_COLORFILL, &fx);
        m_primarySurface->lpVtbl->Flip(m_primarySurface, 0, 1);
    }
    else
    {
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(DDSURFACEDESC2);
        desc.dwFlags = 0x1007;
        desc.ddsCaps.dwCaps = 0x6000;
        desc.dwWidth = m_screenWidth;
        desc.dwHeight = m_screenHeight;
        desc.ddpfPixelFormat = pf;
        hr = m_ddraw->lpVtbl->CreateSurface(m_ddraw, &desc, &m_renderSurface, 0);
        if (hr)
            return DirectDrawErrorMessage(hr);
    }

    {
        DDBLTFX clearFx;
        clearFx.dwSize = sizeof(DDBLTFX);
        clearFx.dwFillColor = 0;
        m_renderSurface->lpVtbl->Blt(m_renderSurface, 0, 0, 0, DDBLT_WAIT | DDBLT_COLORFILL, &clearFx);
    }

    DDPIXELFORMAT zpf = pf;
    zpf.dwFlags = 0x400;
    zpf.dwRGBBitCount = 0x10;
    zpf.dwRBitMask = 0;
    zpf.dwGBitMask = 0xFFFF;
    zpf.dwBBitMask = 0;
    zpf.dwRGBAlphaBitMask = 0;

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);
    desc.dwFlags = 0x1007;
    desc.ddsCaps.dwCaps = 0x24000;
    desc.dwWidth = m_screenWidth;
    desc.dwHeight = m_screenHeight;
    desc.ddpfPixelFormat = zpf;
    hr = m_ddraw->lpVtbl->CreateSurface(m_ddraw, &desc, &m_zbufferSurface, 0);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_renderSurface->lpVtbl->AddAttachedSurface(m_renderSurface, m_zbufferSurface);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_d3d->lpVtbl->CreateDevice(m_d3d, g_guidDirect3DHalDevice, m_renderSurface, &m_device, 0);
    if (hr)
        return D3DErrorMessage(hr);

    hr = m_d3d->lpVtbl->CreateViewport(m_d3d, &m_viewport, 0);
    if (hr)
        return D3DErrorMessage(hr);

    m_device->lpVtbl->AddViewport(m_device, m_viewport);

    D3DVIEWPORT2 vp;
    memset(&vp, 0, sizeof(vp));
    vp.dwSize = sizeof(D3DVIEWPORT2);
    vp.dwX = 0;
    vp.dwY = 0;
    vp.dwWidth = m_screenWidth;
    vp.dwHeight = m_screenHeight;
    float aspect = ((float)m_screenHeight + (float)m_screenHeight) / (float)m_screenWidth;
    vp.dvClipX = -1.0f;
    vp.dvClipWidth = 2.0f;
    vp.dvClipHeight = aspect;
    vp.dvClipY = aspect * g_f_half;
    vp.dvMinZ = 0.0f;
    vp.dvMaxZ = 1.0f;

    hr = m_viewport->lpVtbl->SetViewport2(m_viewport, &vp);
    if (hr)
        return D3DErrorMessage(hr);

    hr = m_device->lpVtbl->SetCurrentViewport(m_device, m_viewport);
    if (hr)
        return D3DErrorMessage(hr);

    D3DDEVICEDESC hwDesc;
    D3DDEVICEDESC swDesc;
    memset(&hwDesc, 0, sizeof(hwDesc));
    memset(&swDesc, 0, sizeof(swDesc));
    hwDesc.dwSize = sizeof(D3DDEVICEDESC);
    swDesc.dwSize = sizeof(D3DDEVICEDESC);
    hwDesc.dwFlags = 0x40;
    swDesc.dwFlags = 0x40;
    m_device->lpVtbl->GetCaps(m_device, &hwDesc, &swDesc);

    BYTE filterCaps = (BYTE)hwDesc.dpcTriCaps.dwTextureFilterCaps;
    dword filter;
    if (filterCaps & 0x20)
        filter = 6;
    else if (filterCaps & 0x10)
        filter = 5;
    else if (filterCaps & 0x08)
        filter = 4;
    else if (filterCaps & 0x04)
        filter = 3;
    else if (filterCaps & 0x02)
        filter = 2;
    else
        filter = (dword)&m_gammaControl;

    caps.dwCaps = 0x10001000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps, &total, &m_vidMemCaps10002000Free);
    caps.dwCaps = 0x20001000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps, &total, &m_vidMemCaps1000Free);

    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ZENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ZWRITEENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ZFUNC, D3DCMP_GREATEREQUAL);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_SHADEMODE, D3DSHADE_GOURAUD);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_DITHERENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREPERSPECTIVE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREMIN, filter);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_LINEAR);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_FILLMODE, D3DFILL_SOLID);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);

    if ((m_flags & 4) != 0)
    {
        if (m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ANTIALIAS, D3DANTIALIAS_SORTINDEPENDENT) != 0)
            m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ANTIALIAS, D3DANTIALIAS_SORTDEPENDENT);
    }
    else
    {
        m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ANTIALIAS, D3DANTIALIAS_NONE);
    }

    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHABLENDENABLE, 0);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHATESTENABLE, 0);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREMAPBLEND, D3DTBLEND_MODULATE);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHAFUNC, D3DCMP_EQUAL);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHAREF, 0);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_FOGENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_FOGCOLOR, 0xFFFFFF);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_SPECULARENABLE, 1);

    for (int stage = 0; stage < 8; ++stage)
    {
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_TEXCOORDINDEX, 0);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_COLORARG2, D3DTA_CURRENT);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_COLOROP, D3DTOP_DISABLE);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_MINFILTER, D3DTFN_LINEAR);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_MIPFILTER, D3DTFP_LINEAR);
    }
    m_device->lpVtbl->SetTextureStageState(m_device, 0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    m_device->lpVtbl->SetTextureStageState(m_device, 1, D3DTSS_TEXCOORDINDEX, 1);

    hr = m_primarySurface->lpVtbl->QueryInterface(m_primarySurface, g_guidDirectDrawGammaControl,
                                                  (void **)&m_gammaControl);
    if (hr)
        return DirectDrawErrorMessage(hr);
    return 0;
}

void ENGINE::ShutdownDirect3D()
{
    ReleaseTextures();

    int i;
    for (i = 0; i < (int)(sizeof(m_textures) / sizeof(m_textures[0])); ++i)
    {
        operator delete(m_textures[i].m_pixels);
    }

    for (i = 0; i < (int)(sizeof(m_sprites) / sizeof(m_sprites[0])); ++i)
    {
        if (m_sprites[i])
        {
            if ((m_spriteFlags[i] & 1) == 0)
            {
                IUnknown *com = (IUnknown *)m_sprites[i];
                com->lpVtbl->Release(com);
            }
            else
            {
                operator delete(m_sprites[i]);
            }
            m_sprites[i] = 0;
        }
    }

    if (m_gammaControl)
    {
        m_gammaControl->lpVtbl->Release(m_gammaControl);
        m_gammaControl = 0;
    }
    if (m_device)
    {
        m_device->lpVtbl->Release(m_device);
        m_device = 0;
    }
    if (m_viewport)
    {
        m_viewport->lpVtbl->Release(m_viewport);
        m_viewport = 0;
    }
    if (m_zbufferSurface)
    {
        m_zbufferSurface->lpVtbl->Release(m_zbufferSurface);
        m_zbufferSurface = 0;
    }
    if (m_renderSurface)
    {
        m_renderSurface->lpVtbl->Release(m_renderSurface);
        m_renderSurface = 0;
    }
    if (m_primarySurface)
    {
        m_primarySurface->lpVtbl->Release(m_primarySurface);
        m_primarySurface = 0;
    }
    if (m_d3d)
    {
        m_d3d->lpVtbl->Release(m_d3d);
        m_d3d = 0;
    }
    if (m_ddraw)
    {
        m_ddraw->lpVtbl->Release(m_ddraw);
        m_ddraw = 0;
    }

    CoUninitialize();
}

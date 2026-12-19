#include "g08_geometry.h"
#include "g_view.h"
#include <string.h>

unsigned int g_gammaRamp[0x4000];

// Canonical owner views (implemented by sibling groups).
class ENGINE_CONTEXT
{
public:
    int InitTextureCache();      // 0x424AF0 (G03)
    int ReleaseTextures();       // 0x424BF0 (G03)
    void SetProjection(float fov, float width, float height,
                       float centerX, float centerY); // 0x40B580 (G04)
};

dword __stdcall SetGlobal711F70(dword value); // 0x418100 (G01)

const GUID g_guidDirect3DHalDevice =
    { 0x84E63DE0, 0x46AA, 0x11CF, { 0x81, 0x6F, 0x00, 0x00, 0xC0, 0x20, 0x15, 0x6E } };
const GUID g_guidDirect3D3 =
    { 0xBB223240, 0xE72B, 0x11D0, { 0xA9, 0xB4, 0x00, 0xAA, 0x00, 0xC0, 0x99, 0x3E } };
const GUID g_guidDirectDrawGammaControl =
    { 0x69C11C3E, 0xB46B, 0x11D1, { 0xAD, 0x7A, 0x00, 0xC0, 0x4F, 0xC2, 0x9B, 0x4E } };
const GUID g_guidDirectDraw4 =
    { 0x9C59509A, 0x39BD, 0x11D1, { 0x8C, 0x4A, 0x00, 0xC0, 0x4F, 0xD9, 0x30, 0xC5 } };
const GUID g_guidDirectDrawClass =
    { 0xD7B70EE0, 0x4340, 0x11CF, { 0xB0, 0x63, 0x00, 0x20, 0xAF, 0xC2, 0xCD, 0x35 } };

// ---------------------------------------------------------------------------
// Reference 0x4088B0: flip to the GDI surface only when not in normal mode.
// ---------------------------------------------------------------------------
void EngineRenderDevice::FlipToGDISurface()
{
    if ((m_flags & 1) == 0)
    {
        m_ddraw->lpVtbl->FlipToGDISurface(m_ddraw);
    }
}

// ---------------------------------------------------------------------------
// Reference 0x4088D0: create DirectDraw/Direct3D objects and the initial
// render targets.
// ---------------------------------------------------------------------------
char * EngineRenderDevice::InitializeDirect3D(int adapterIndex, int width,
                                             int height, int colorDepth,
                                             dword flags, HWND hwnd)
{
    m_flags = flags;
    m_width = width;
    m_hwnd = hwnd;
    m_halfWidth = (float)(width / 2);
    m_height = height;
    m_halfHeight = (float)(height / 2);
    m_unk_9C38C = 1.0f;
    m_unk_9C4AC = 0.05f;
    g_alphaRamp = (byte *)g_gammaRamp;

    float wf = (float)width;
    float hf = (float)height;
    ViewAs<ENGINE_CONTEXT>(this)->SetProjection(1.2272952f, wf - 1.0f,
        hf - 51.0f, wf * 0.5f - 0.5f, hf * 0.5f - 25.5f);

    m_gamma = 0;
    m_device = 0;
    m_viewport = 0;
    m_renderSurface = 0;
    m_primarySurface = 0;
    m_d3d = 0;
    m_ddraw = 0;
    m_unk_9C36C = 0;

    memset(m_modelPtrs, 0, sizeof(m_modelPtrs));
    for (int i = 0; i < 0x800; ++i)
        m_texSlots[i].m_ptr = 0;
    memset(m_texSlots, 0, sizeof(m_texSlots));

    HRESULT hr = CoInitialize(0);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = CoCreateInstance(g_guidDirectDrawClass, 0, 7, g_guidDirectDraw4,
                          (void **)&m_ddraw);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_ddraw->lpVtbl->Initialize(m_ddraw, &m_adapterGuids[adapterIndex]);
    if (hr)
        return DirectDrawErrorMessage(hr);

    if ((m_flags & 1) != 0)
        hr = m_ddraw->lpVtbl->SetCooperativeLevel(m_ddraw, m_hwnd, DDSCL_NORMAL);
    else
        hr = m_ddraw->lpVtbl->SetCooperativeLevel(m_ddraw, m_hwnd, 0x13);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_ddraw->lpVtbl->QueryInterface(m_ddraw, g_guidDirect3D3,
                                         (void **)&m_d3d);
    if (hr)
        return DirectDrawErrorMessage(hr);

    if ((m_flags & 1) == 0)
    {
        hr = m_ddraw->lpVtbl->SetDisplayMode(m_ddraw, m_width, m_height,
                                             colorDepth, 0, 0);
        if (hr)
            return DirectDrawErrorMessage(hr);
    }

    DDSCAPS2 caps;
    DWORD total;
    memset(&caps, 0, sizeof(caps));
    caps.dwCaps = 0x10002000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps, &total,
                                        &m_vidMemCaps10002000Free);
    caps.dwCaps = 0x1000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps, &total,
                                        &m_vidMemCaps1000Free);

    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);
    if ((m_flags & 1) == 0)
    {
        int freeMain = (int)m_vidMemCaps10002000Free;
        int freeAux = (int)m_vidMemCaps1000Free;
        int needed = 8 * m_width * m_height;
        desc.dwFlags = 0x21;
        desc.ddsCaps.dwCaps = 0x6218;
        if (freeAux != 0)
            desc.dwBackBufferCount = (freeMain >= needed) + 1;
        else
            desc.dwBackBufferCount = ((freeMain - needed) > 0x400000) + 1;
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
    m_is565 = (pf.dwGBitMask == 0x7E0) ? 1 : 0;

    if ((m_flags & 1) == 0)
    {
        DDSCAPS2 backCaps;
        memset(&backCaps, 0, sizeof(backCaps));
        backCaps.dwCaps = DDSCAPS_BACKBUFFER;
        hr = m_primarySurface->lpVtbl->GetAttachedSurface(m_primarySurface,
                                                          &backCaps,
                                                          &m_renderSurface);
        if (hr)
            return DirectDrawErrorMessage(hr);

        for (int pass = 0; pass < 3; ++pass)
        {
            DDBLTFX fx;
            fx.dwSize = sizeof(DDBLTFX);
            fx.dwFillColor = 0;
            m_renderSurface->lpVtbl->Blt(m_renderSurface, 0, 0, 0,
                                         DDBLT_WAIT | DDBLT_COLORFILL, &fx);
            m_primarySurface->lpVtbl->Flip(m_primarySurface, 0, 1);
        }
    }
    else
    {
        DDSURFACEDESC2 rdesc;
        memset(&rdesc, 0, sizeof(rdesc));
        rdesc.dwSize = sizeof(DDSURFACEDESC2);
        rdesc.dwFlags = 0x1007;
        rdesc.dwHeight = m_height;
        rdesc.dwWidth = m_width;
        rdesc.ddpfPixelFormat = pf;
        rdesc.ddsCaps.dwCaps = 0x6000;
        hr = m_ddraw->lpVtbl->CreateSurface(m_ddraw, &rdesc, &m_renderSurface, 0);
        if (hr)
            return DirectDrawErrorMessage(hr);
    }

    {
        DDBLTFX fx;
        fx.dwSize = sizeof(DDBLTFX);
        fx.dwFillColor = 0;
        m_renderSurface->lpVtbl->Blt(m_renderSurface, 0, 0, 0,
                                     DDBLT_WAIT | DDBLT_COLORFILL, &fx);
    }

    DDPIXELFORMAT zpf = pf;
    zpf.dwFlags = 0x400;
    zpf.dwRGBBitCount = 0x10;
    zpf.dwRBitMask = 0;
    zpf.dwGBitMask = 0xFFFF;
    zpf.dwBBitMask = 0;
    zpf.dwRGBAlphaBitMask = 0;

    DDSURFACEDESC2 zdesc;
    memset(&zdesc, 0, sizeof(zdesc));
    zdesc.dwSize = sizeof(DDSURFACEDESC2);
    zdesc.dwFlags = 0x1007;
    zdesc.dwHeight = m_height;
    zdesc.dwWidth = m_width;
    zdesc.ddpfPixelFormat = zpf;
    zdesc.ddsCaps.dwCaps = 0x24000;
    hr = m_ddraw->lpVtbl->CreateSurface(m_ddraw, &zdesc, &m_zbufferSurface, 0);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_renderSurface->lpVtbl->AddAttachedSurface(m_renderSurface,
                                                     m_zbufferSurface);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_d3d->lpVtbl->CreateDevice(m_d3d, g_guidDirect3DHalDevice,
                                     m_renderSurface, &m_device, 0);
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
    vp.dwWidth = m_width;
    vp.dwHeight = m_height;
    double aspect = ((double)m_height + (double)m_height) / (double)m_width;
    vp.dvClipX = -1.0f;
    vp.dvClipWidth = 2.0f;
    vp.dvClipHeight = (float)aspect;
    vp.dvClipY = (float)(aspect * 0.5);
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
        filter = (dword)&m_primarySurface;

    DDSCAPS2 caps2;
    memset(&caps2, 0, sizeof(caps2));
    caps2.dwCaps = 0x10001000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps2, &total,
                                        &m_vidMemCaps10002000Free);
    caps2.dwCaps = 0x20001000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps2, &total,
                                        &m_vidMemCaps1000Free);

    ViewAs<ENGINE_CONTEXT>(this)->InitTextureCache();

    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ZENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ZWRITEENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ZFUNC, 7);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_SHADEMODE, 2);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_DITHERENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREPERSPECTIVE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREMIN, filter);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREMAG, 2);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_FILLMODE, 3);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_CULLMODE, 1);

    if ((m_flags & 4) != 0)
    {
        if (m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ANTIALIAS, 2) != 0)
            m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ANTIALIAS, 1);
    }
    else
    {
        m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ANTIALIAS, 0);
    }

    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHABLENDENABLE, 0);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHATESTENABLE, 0);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREMAPBLEND, 2);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_SRCBLEND, 5);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_DESTBLEND, 6);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHAFUNC, 3);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHAREF, 0);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_FOGENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_FOGCOLOR, 0xFFFFFF);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_SPECULARENABLE, 1);

    for (int stage = 0; stage < 8; ++stage)
    {
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_TEXCOORDINDEX, 0);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_COLORARG1, 2);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_COLORARG2, 1);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_COLOROP, 1);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_MAGFILTER, 2);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_MINFILTER, 2);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_MIPFILTER, 3);
    }
    m_device->lpVtbl->SetTextureStageState(m_device, 0, D3DTSS_COLOROP, 4);
    m_device->lpVtbl->SetTextureStageState(m_device, 1, D3DTSS_TEXCOORDINDEX, 1);

    memset(g_alphaRamp, 0xFF, 0x10000);
    SetGlobal711F70(0x43800000u);

    hr = m_primarySurface->lpVtbl->QueryInterface(m_primarySurface,
        g_guidDirectDrawGammaControl, (void **)&m_gamma);
    if (hr)
        return DirectDrawErrorMessage(hr);
    return 0;
}

// ---------------------------------------------------------------------------
// Reference 0x409470: release current targets and recreate them.
// ---------------------------------------------------------------------------
char * EngineRenderDevice::ResetDirect3D(int width, int height)
{
    if (m_gamma)
    {
        m_gamma->lpVtbl->Release(m_gamma);
        m_gamma = 0;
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

    m_width = width;
    m_height = height;
    m_halfWidth = (float)(width / 2);
    m_halfHeight = (float)(height / 2);
    m_unk_9C38C = 1.0f;

    float wf = (float)width;
    float hf = (float)height;
    ViewAs<ENGINE_CONTEXT>(this)->SetProjection(1.2272952f, wf - 1.0f,
        hf - 51.0f, wf * 0.5f - 0.5f, hf * 0.5f - 25.5f);

    HRESULT hr;
    if ((m_flags & 1) == 0)
    {
        hr = m_ddraw->lpVtbl->SetDisplayMode(m_ddraw, m_width, m_height, 16, 0, 0);
        if (hr)
            return DirectDrawErrorMessage(hr);
    }

    DDSCAPS2 caps;
    DWORD total;
    memset(&caps, 0, sizeof(caps));
    caps.dwCaps = 0x10002000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps, &total,
                                        &m_vidMemCaps10002000Free);
    caps.dwCaps = 0x1000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps, &total,
                                        &m_vidMemCaps1000Free);

    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);
    if ((m_flags & 1) == 0)
    {
        int freeMain = (int)m_vidMemCaps10002000Free;
        int freeAux = (int)m_vidMemCaps1000Free;
        int needed = 8 * m_width * m_height;
        desc.dwFlags = 0x21;
        desc.ddsCaps.dwCaps = 0x6218;
        if (freeAux != 0)
            desc.dwBackBufferCount = (freeMain >= needed) + 1;
        else
            desc.dwBackBufferCount = ((freeMain - needed) > 0x400000) + 1;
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
    m_is565 = (pf.dwGBitMask == 0x7E0) ? 1 : 0;

    if ((m_flags & 1) == 0)
    {
        DDSCAPS2 backCaps;
        memset(&backCaps, 0, sizeof(backCaps));
        backCaps.dwCaps = DDSCAPS_BACKBUFFER;
        hr = m_primarySurface->lpVtbl->GetAttachedSurface(m_primarySurface,
                                                          &backCaps,
                                                          &m_renderSurface);
        if (hr)
            return DirectDrawErrorMessage(hr);

        for (int pass = 0; pass < 3; ++pass)
        {
            DDBLTFX fx;
            fx.dwSize = sizeof(DDBLTFX);
            fx.dwFillColor = 0;
            m_renderSurface->lpVtbl->Blt(m_renderSurface, 0, 0, 0,
                                         DDBLT_WAIT | DDBLT_COLORFILL, &fx);
            m_primarySurface->lpVtbl->Flip(m_primarySurface, 0, 1);
        }
    }
    else
    {
        DDSURFACEDESC2 rdesc;
        memset(&rdesc, 0, sizeof(rdesc));
        rdesc.dwSize = sizeof(DDSURFACEDESC2);
        rdesc.dwFlags = 0x1007;
        rdesc.dwHeight = m_height;
        rdesc.dwWidth = m_width;
        rdesc.ddpfPixelFormat = pf;
        rdesc.ddsCaps.dwCaps = 0x6000;
        hr = m_ddraw->lpVtbl->CreateSurface(m_ddraw, &rdesc, &m_renderSurface, 0);
        if (hr)
            return DirectDrawErrorMessage(hr);
    }

    {
        DDBLTFX fx;
        fx.dwSize = sizeof(DDBLTFX);
        fx.dwFillColor = 0;
        m_renderSurface->lpVtbl->Blt(m_renderSurface, 0, 0, 0,
                                     DDBLT_WAIT | DDBLT_COLORFILL, &fx);
    }

    DDPIXELFORMAT zpf = pf;
    zpf.dwFlags = 0x400;
    zpf.dwRGBBitCount = 0x10;
    zpf.dwRBitMask = 0;
    zpf.dwGBitMask = 0xFFFF;
    zpf.dwBBitMask = 0;
    zpf.dwRGBAlphaBitMask = 0;

    DDSURFACEDESC2 zdesc;
    memset(&zdesc, 0, sizeof(zdesc));
    zdesc.dwSize = sizeof(DDSURFACEDESC2);
    zdesc.dwFlags = 0x1007;
    zdesc.dwHeight = m_height;
    zdesc.dwWidth = m_width;
    zdesc.ddpfPixelFormat = zpf;
    zdesc.ddsCaps.dwCaps = 0x24000;
    hr = m_ddraw->lpVtbl->CreateSurface(m_ddraw, &zdesc, &m_zbufferSurface, 0);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_renderSurface->lpVtbl->AddAttachedSurface(m_renderSurface,
                                                     m_zbufferSurface);
    if (hr)
        return DirectDrawErrorMessage(hr);

    hr = m_d3d->lpVtbl->CreateDevice(m_d3d, g_guidDirect3DHalDevice,
                                     m_renderSurface, &m_device, 0);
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
    vp.dwWidth = m_width;
    vp.dwHeight = m_height;
    double aspect = ((double)m_height + (double)m_height) / (double)m_width;
    vp.dvClipX = -1.0f;
    vp.dvClipWidth = 2.0f;
    vp.dvClipHeight = (float)aspect;
    vp.dvClipY = (float)(aspect * 0.5);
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
        filter = (dword)&m_gamma;

    DDSCAPS2 caps2;
    memset(&caps2, 0, sizeof(caps2));
    caps2.dwCaps = 0x10001000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps2, &total,
                                        &m_vidMemCaps10002000Free);
    caps2.dwCaps = 0x20001000;
    m_ddraw->lpVtbl->GetAvailableVidMem(m_ddraw, &caps2, &total,
                                        &m_vidMemCaps1000Free);

    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ZENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ZWRITEENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ZFUNC, 7);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_SHADEMODE, 2);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_DITHERENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREPERSPECTIVE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREMIN, filter);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREMAG, 2);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_FILLMODE, 3);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_CULLMODE, 1);

    if ((m_flags & 4) != 0)
    {
        if (m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ANTIALIAS, 2) != 0)
            m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ANTIALIAS, 1);
    }
    else
    {
        m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ANTIALIAS, 0);
    }

    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHABLENDENABLE, 0);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHATESTENABLE, 0);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_TEXTUREMAPBLEND, 2);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_SRCBLEND, 5);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_DESTBLEND, 6);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHAFUNC, 3);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHAREF, 0);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_FOGENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_FOGCOLOR, 0xFFFFFF);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_SPECULARENABLE, 1);

    for (int stage = 0; stage < 8; ++stage)
    {
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_TEXCOORDINDEX, 0);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_COLORARG1, 2);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_COLORARG2, 1);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_COLOROP, 1);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_MAGFILTER, 2);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_MINFILTER, 2);
        m_device->lpVtbl->SetTextureStageState(m_device, stage, D3DTSS_MIPFILTER, 3);
    }
    m_device->lpVtbl->SetTextureStageState(m_device, 0, D3DTSS_COLOROP, 4);
    m_device->lpVtbl->SetTextureStageState(m_device, 1, D3DTSS_TEXCOORDINDEX, 1);

    hr = m_primarySurface->lpVtbl->QueryInterface(m_primarySurface,
        g_guidDirectDrawGammaControl, (void **)&m_gamma);
    if (hr)
        return DirectDrawErrorMessage(hr);
    return 0;
}

// ---------------------------------------------------------------------------
// Reference 0x409EF0: release render objects, free caches, uninitialize COM.
// ---------------------------------------------------------------------------
void EngineRenderDevice::ShutdownDirect3D()
{
    ViewAs<ENGINE_CONTEXT>(this)->ReleaseTextures();

    int i;
    for (i = 0; i < 0x800; ++i)
    {
        operator delete(m_texSlots[i].m_ptr);
    }

    for (i = 0; i < 0x400; ++i)
    {
        if (m_modelPtrs[i])
        {
            if ((m_modelFlags[i] & 1) != 0)
            {
                operator delete(m_modelPtrs[i]);
            }
            else
            {
                IUnknown * com = (IUnknown *)m_modelPtrs[i];
                com->lpVtbl->Release(com);
            }
            m_modelPtrs[i] = 0;
        }
    }

    if (m_gamma)
    {
        m_gamma->lpVtbl->Release(m_gamma);
        m_gamma = 0;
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

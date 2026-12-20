#include <windows.h>
#include "g_view.h"
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "g06_interfaces.h"
#include "ENGINE_strings.h"

// ---------------------------------------------------------------------------
// API_BASE_CON: 95-slot engine/module interface implementation.
// Reference vtables: derived 0x4316E8, base 0x431864.
// ---------------------------------------------------------------------------

long API_BASE_CON::v01(long a, long b)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->OpenResourceByName((const char *)a, (const char *)b);
}

long API_BASE_CON::v02(long a)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->InvokeModuleCreate((dword)a);
}

void API_BASE_CON::v03(void *a, void *b)
{
    ViewAs<ENGINE_SERVER>(&g_server)->UnloadByName((const char *)a, (const char *)b);
}

void API_BASE_CON::v04(dword a)
{
    ViewAs<ENGINE_SERVER>(&g_server)->ReleaseResource(a);
}

long API_BASE_CON::v05(long a, char *name)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->FindResourceHandle((const char *)a, name);
}

long API_BASE_CON::v06(long a, long b)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->LoadResourceByName((int)a, (const char *)b);
}

long API_BASE_CON::v07(long a, long b)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->OpenResourceStub((int)a, (dword)b);
}

void API_BASE_CON::v08(dword a)
{
    ViewAs<G04_CACHE>(&g_geometryCache)->DeleteRecord((int)a);
}

void API_BASE_CON::v09(void *a)
{
    ViewAs<ENGINE_SERVER>(&g_server)->ReleaseLoadedResource(a);
}

void API_BASE_CON::v10(dword a)
{
    ViewAs<ENGINE_SERVER>(&g_server)->SetErrorText((const char *)a);
}

long API_BASE_CON::v11(long a, long b, long c)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->GetResourceNames((dword)a, (char **)b, (char **)c);
}

void *API_BASE_CON::v12()
{
    return &g_log;
}

dword API_BASE_CON::v13(dword a)
{
    return (dword)g_fontManager.GetFont((int)a);
}

void *API_BASE_CON::v14()
{
    return &g_global7C87F4;
}

dword API_BASE_CON::v15(dword)
{
    return 0;
}

long API_BASE_CON::v16(long a, long b)
{
    return (long)g_fontManager.LoadFont((const char *)a, (const char *)b);
}

long API_BASE_CON::v17(long a, long b)
{
    return (long)g_fontManager.MeasureText((int)a, (const char *)b);
}

long API_BASE_CON::v18(long a, long b)
{
    return (long)g_fontManager.MeasureWord((int)a, (const char *)b);
}

long API_BASE_CON::v19(long a, long b, long c)
{
    return (long)g_fontManager.WrapText((int)a, (void **)b, (const char *)c);
}

long API_BASE_CON::v20(long a, long b, long c)
{
    return (long)g_fontManager.DrawGlyphQuad((int)a, (float *)b, (unsigned char)c);
}

void API_BASE_CON::v21(dword a, dword b, dword c, float d)
{
    g_fontManager.DrawText((int)a, (float *)b, (const char *)c, reinterpret_cast<int &>(d));
}

void API_BASE_CON::v22(dword a)
{
    ViewAs<FontTextureCache>(&g_dataTable)->SetPose((const dword *)a);
}

void API_BASE_CON::v23(dword a, dword b, dword c, dword d, dword)
{
    g_globalVars1[0] = a;
    g_globalVars1[1] = b;
    g_globalVars1[2] = c;
    g_globalVars1[3] = d;
}

dword API_BASE_CON::v24()
{
    return (dword)g_server.m_hwnd;
}

long API_BASE_CON::v25(long a)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->LoadModule((const char *)a);
}

void API_BASE_CON::v26(dword a)
{
    ViewAs<ENGINE_SERVER>(&g_server)->ReleaseModuleByName((const char *)a);
}

void API_BASE_CON::v27(dword a)
{
    ViewAs<ENGINE_SERVER>(&g_server)->ReleaseModule((int)a);
}

long API_BASE_CON::v28(long a)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->FindModule((const char *)a);
}

void API_BASE_CON::v29(dword *out)
{
    out[0] = lpContext->m_unk_9C3F0;
    out[1] = lpContext->m_unk_9C3F4;
}

void API_BASE_CON::v30(dword a)
{
    g_server.SetFrameFlags(a);
}

void *API_BASE_CON::v31()
{
    return &g_server.m_config;
}

long API_BASE_CON::v32(long a, long b)
{
    ViewAs<ENGINE_SERVER>(&g_server)->ChangeMode((const ENGINE_CONFIG *)a, (int)b);
    return 0;
}

void API_BASE_CON::v33(float value, float *oldValue)
{
    if (oldValue)
        *oldValue = g_server.m_timeScale;
    if (value >= 0.0f)
        g_server.m_timeScale = value;
}

long API_BASE_CON::v34(long, long, long)
{
    if (m_nLayerIndex < 0)
        return -1;
    ThrowObsoleteCreateEntity();
    return -1;
}

long API_BASE_CON::v35(long a, long b, long c)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->CreateEntityDefault((const char *)a, (int)b, (int)c);
}

long API_BASE_CON::v36(long a, long b, long c, long d, long e, long f)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->CreateEntity((const char *)a, (const char *)b, (int)d, (int)c, (int)e, (int)f);
}

dword API_BASE_CON::v37(dword a)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (dword)layer->DeleteEntity((int)a, 1);
}

long API_BASE_CON::v38()
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return layer->m_entityCount;
}

void *API_BASE_CON::v39(dword a)
{
    long index = (long)a;
    if (index < 0)
        return 0;
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    if (index >= layer->m_entityCount)
        return 0;
    return layer->m_entities[index];
}

dword API_BASE_CON::v40(dword a)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (dword)layer->GetEntity((int)a);
}

long API_BASE_CON::v41(long a)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->FindEntityByServiceId((int)a);
}

long API_BASE_CON::v42(long a, long b)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->OpenEntity((const char *)a, (int)b);
}

long API_BASE_CON::v43()
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->SelectNextEntity();
}

long API_BASE_CON::v44(long a, long b)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->MoveToEdge((long)a, (int)b);
}

void __cdecl API_BASE_CON::v45(long a, long b, long c, char *fmt, ...)
{
    ENGINE_MESSAGE_BUFFER *msg;
    if (m_nLayerIndex < 0)
        msg = &g_server.m_defaultMessage;
    else
        msg = &g_server.m_layerPtrs[m_nLayerIndex]->m_message;

    msg->m_message = (dword)a;
    msg->m_destination = (dword)b;
    msg->m_source = (dword)c;

    byte *out = msg->m_data;
    if (fmt && *fmt)
    {
        va_list ap;
        va_start(ap, fmt);
        for (char *p = fmt; *p; ++p)
        {
            switch (*p)
            {
                case 'B':
                case 'b':
                    *out = (byte)va_arg(ap, int);
                    out += 1;
                    break;
                case 'W':
                case 'w':
                {
                    word v = (word)va_arg(ap, int);
                    memcpy(out, &v, 2);
                    out += 2;
                    break;
                }
                case 'L':
                case 'l':
                {
                    dword v = va_arg(ap, dword);
                    memcpy(out, &v, 4);
                    out += 4;
                    break;
                }
                case 'F':
                case 'f':
                {
                    float v = (float)va_arg(ap, double);
                    memcpy(out, &v, 4);
                    out += 4;
                    break;
                }
                case 'S':
                case 's':
                {
                    dword len = va_arg(ap, dword);
                    void *src = va_arg(ap, void *);
                    memcpy(out, &len, 4);
                    out += 4;
                    memcpy(out, src, len);
                    out += len;
                    break;
                }
                default:
                    break;
            }
        }
        va_end(ap);
    }
    msg->m_size = (dword)(out - (byte *)msg);

    if (m_nLayerIndex < 0)
        ViewAs<ENGINE_SERVER>(&g_server)->QueueMessage(msg);
    else
        g_server.m_layerPtrs[m_nLayerIndex]->AppendStream((const ENGINE_STREAM_PACKET *)msg);
}

long __cdecl API_BASE_CON::v46(long a, long b, long c, char *fmt, ...)
{
    ENGINE_MESSAGE_BUFFER *msg;
    if (m_nLayerIndex < 0)
        msg = &g_server.m_defaultMessage;
    else
        msg = &g_server.m_layerPtrs[m_nLayerIndex]->m_message;

    msg->m_message = (dword)a;
    msg->m_destination = (dword)b;
    msg->m_source = (dword)c;

    byte *out = msg->m_data;
    if (fmt && *fmt)
    {
        va_list ap;
        va_start(ap, fmt);
        for (char *p = fmt; *p; ++p)
        {
            switch (*p)
            {
                case 'B':
                case 'b':
                    *out = (byte)va_arg(ap, int);
                    out += 1;
                    break;
                case 'W':
                case 'w':
                {
                    word v = (word)va_arg(ap, int);
                    memcpy(out, &v, 2);
                    out += 2;
                    break;
                }
                case 'L':
                case 'l':
                {
                    dword v = va_arg(ap, dword);
                    memcpy(out, &v, 4);
                    out += 4;
                    break;
                }
                case 'F':
                case 'f':
                {
                    float v = (float)va_arg(ap, double);
                    memcpy(out, &v, 4);
                    out += 4;
                    break;
                }
                case 'S':
                case 's':
                {
                    dword len = va_arg(ap, dword);
                    void *src = va_arg(ap, void *);
                    memcpy(out, &len, 4);
                    out += 4;
                    memcpy(out, src, len);
                    out += len;
                    break;
                }
                default:
                    break;
            }
        }
        va_end(ap);
    }
    msg->m_size = (dword)(out - (byte *)msg);

    long result;
    try
    {
        if (m_nLayerIndex < 0)
            result = (long)ViewAs<ENGINE_SERVER>(&g_server)->TransferMessage((MESSAGE *)msg);
        else
            result = (long)g_server.m_layerPtrs[m_nLayerIndex]->TransferMessage((ENGINE_SERVER_MESSAGE *)msg);
    }
    catch (...)
    {
        g_logPointer->v01(fmt);
        g_logPointer->v01(aApiBaseConSend);
        throw;
    }
    return result;
}

void *__cdecl API_BASE_CON::v47(long a, long b, long c, char *fmt, ...)
{
    ENGINE_MESSAGE_BUFFER *msg;
    if (m_nLayerIndex < 0)
        msg = &g_server.m_defaultMessage;
    else
        msg = &g_server.m_layerPtrs[m_nLayerIndex]->m_message;

    msg->m_message = (dword)a;
    msg->m_destination = (dword)b;
    msg->m_source = (dword)c;

    byte *out = msg->m_data;
    if (fmt && *fmt)
    {
        va_list ap;
        va_start(ap, fmt);
        for (char *p = fmt; *p; ++p)
        {
            switch (*p)
            {
                case 'B':
                case 'b':
                    *out = (byte)va_arg(ap, int);
                    out += 1;
                    break;
                case 'W':
                case 'w':
                {
                    word v = (word)va_arg(ap, int);
                    memcpy(out, &v, 2);
                    out += 2;
                    break;
                }
                case 'L':
                case 'l':
                {
                    dword v = va_arg(ap, dword);
                    memcpy(out, &v, 4);
                    out += 4;
                    break;
                }
                case 'F':
                case 'f':
                {
                    float v = (float)va_arg(ap, double);
                    memcpy(out, &v, 4);
                    out += 4;
                    break;
                }
                case 'S':
                case 's':
                {
                    dword len = va_arg(ap, dword);
                    void *src = va_arg(ap, void *);
                    memcpy(out, &len, 4);
                    out += 4;
                    memcpy(out, src, len);
                    out += len;
                    break;
                }
                default:
                    break;
            }
        }
        va_end(ap);
    }
    msg->m_size = (dword)(out - (byte *)msg);
    return msg;
}

long API_BASE_CON::v48()
{
    return g_server.m_layerCount;
}

void API_BASE_CON::v49(long a, long b, long c)
{
    ViewAs<ENGINE_SERVER>(&g_server)->SetWorldState((int)a, (int)b, (int)c);
}

long API_BASE_CON::v50()
{
    return m_nLayerId;
}

long API_BASE_CON::v51(long a)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->CreateCore((const char *)a);
}

long API_BASE_CON::v52(long a)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->DestroyCore((int)a);
}

long API_BASE_CON::v53(long a, long b, long c, long d)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->SetCoreState((int)a, (int)b, (int)c, (int)d);
}

void API_BASE_CON::v54(dword, dword b)
{
    if (m_nLayerIndex < 0)
        return;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    layer->m_unk_BD98 = b;
}

long API_BASE_CON::v55(long a)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->GetCoreId((int)a);
}

long API_BASE_CON::v56(long a)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->GetCoreIndex((int)a);
}

long API_BASE_CON::v57(long a, long b)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->MoveCoreZOrder((int)a, (int)b);
}

long API_BASE_CON::v58(dword a)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->IsCoreValid((int)a);
}

void *API_BASE_CON::v59(long a, long b)
{
    if (a < 0)
    {
        switch (b)
        {
            case 0:
                return ViewAs<ENGINE_SERVER>(&g_server)->GetCoreVisual((int)a);
            case 1:
                return &g_server.m_api2;
            case 2:
                return &g_server.m_api1;
            case 3:
                return &g_server.m_api3;
            case 4:
                return &g_server.m_api4;
            default:
                return 0;
        }
    }

    switch (b)
    {
        case 0:
            return ViewAs<ENGINE_SERVER>(&g_server)->GetCoreVisual((int)a);
        case 1:
        {
            LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
            return &layer->m_api2;
        }
        case 2:
        {
            LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
            return &layer->m_api3;
        }
        case 3:
        {
            LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
            return &layer->m_api4;
        }
        case 4:
            return &g_server.m_api4;
        default:
            return 0;
    }
}

void *API_BASE_CON::v60(long a)
{
    return ViewAs<ENGINE_SERVER>(&g_server)->GetCoreVisual((int)a);
}

long API_BASE_CON::v61()
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return layer->m_layerMode;
}

long API_BASE_CON::v62(long a, long b, long c)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    if (a)
        return (long)layer->AddWatcher((int)b, (int)c);
    return (long)layer->RemoveWatcher((int)b);
}

void API_BASE_CON::v63(dword a)
{
    if (m_nLayerIndex < 0)
        return;
    if ((long)a < 0)
        g_server.m_messageCount = 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    layer->SetWatcherLimit((int)a);
}

long API_BASE_CON::v64(long a, long b, long c, long d, long e)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    if (a)
        return (long)layer->AddEvent((int)b, (int)c, (int)d, (int)e);
    return (long)layer->RemoveEvent((int)b);
}

long API_BASE_CON::v65(long a)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->SetControlledEntity((int)a);
}

long API_BASE_CON::v66()
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return layer->m_selectedEntityId;
}

long API_BASE_CON::v67()
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return layer->m_cameraCount;
}

long API_BASE_CON::v68(long a)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->AddCamera((const ENGINE_CAMERA_RECORD *)a);
}

long API_BASE_CON::v69(dword a)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->RemoveCamera((int)a);
}

long API_BASE_CON::v70(long a, long b, long c)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->SetCameraVectors((int)a, (const float *)b, (const float *)c);
}

long API_BASE_CON::v71(long a, long b)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->UpdateCamera((int)a, (const ENGINE_CAMERA_RECORD *)b);
}

long API_BASE_CON::v72(long a, long b)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->MoveCamera((int)a, (int)b);
}

long API_BASE_CON::v73(long a)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->GetCameraSlotByIndex((int)a);
}

long API_BASE_CON::v74(long a)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->GetCameraIndexBySlot((int)a);
}

dword API_BASE_CON::v75(dword a)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (dword)layer->GetCamera((int)a);
}

long API_BASE_CON::v76(long a)
{
    return g_server.SetCursorValue((dword)a);
}

void API_BASE_CON::v77(long a, long b)
{
    g_server.SetupCursor((dword)a, (POINT *)b);
}

long API_BASE_CON::v78(dword *out)
{
    if (out)
    {
        if (g_server.m_cursorMode == 1)
        {
            out[0] = (dword)g_server.m_cursorPos.x;
            out[1] = (dword)g_server.m_cursorPos.y;
        }
        else
        {
            out[0] = (dword)g_server.m_cursorCenter.x;
            out[1] = (dword)g_server.m_cursorCenter.y;
        }
    }
    return (long)g_server.m_cursorMode;
}

long API_BASE_CON::v79()
{
    return g_server.GetCursorValue();
}

void *API_BASE_CON::v80()
{
    return g_server.GetCursorPosPtr();
}

long API_BASE_CON::v81(long a, long b)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->Link(a, b);
}

long API_BASE_CON::v82(long a)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->Unlink(a);
}

long API_BASE_CON::v83(long a)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->ExecuteChain(a);
}

long API_BASE_CON::v84(long a, long b, long c, long d)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->SetChainField(a, (int)b, (dword)c, (int)d);
}

void *API_BASE_CON::v85(dword a, dword *out)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    ViewAs<ENGINE_LAYER>(layer)->BuildChainList(a);
    if (out)
        *out = layer->m_chainCount;
    return &layer->m_chain[0];
}

long API_BASE_CON::v86(long a)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->FindRoot(a);
}

long API_BASE_CON::v87(char *name, long height, long style)
{
    return (long)ViewAs<FontTextureCache>(&g_dataTable)->LoadPage(name, (int)height, (int)style);
}

long API_BASE_CON::v88(long a)
{
    return (long)ViewAs<FontTextureCache>(&g_dataTable)->SetCurrentPage((int)a);
}

void API_BASE_CON::v89(long a)
{
    ViewAs<FontTextureCache>(&g_dataTable)->ReleasePage((int)a);
}

void API_BASE_CON::v90(long a, long b, long c)
{
    ViewAs<FontTextureCache>(&g_dataTable)->ApplyColor((byte)a, (byte)b, (byte)c);
}

void API_BASE_CON::v91(long a)
{
    ViewAs<FontTextureCache>(&g_dataTable)->SetPageField3C((dword)a);
}

dword API_BASE_CON::v92()
{
    return ViewAs<FontTextureCache>(&g_dataTable)->GetPageField4C();
}

long API_BASE_CON::v93(long a)
{
    return (long)ViewAs<FontTextureCache>(&g_dataTable)->MeasureCurrentText((byte *)a);
}

long API_BASE_CON::v94(long a, long b, long c)
{
    return (long)ViewAs<FontTextureCache>(&g_dataTable)->DrawCurrentPage((int)a, (int)b, (byte *)c);
}

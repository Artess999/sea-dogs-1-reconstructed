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

long API_BASE_CON::v01(long moduleName, long dataName)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->OpenResourceByName((const char *)moduleName, (const char *)dataName);
}

long API_BASE_CON::v02(long handle)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->InvokeModuleCreate((dword)handle);
}

void API_BASE_CON::v03(void *moduleName, void *dataName)
{
    ViewAs<ENGINE_SERVER>(&g_server)->UnloadByName((const char *)moduleName, (const char *)dataName);
}

void API_BASE_CON::v04(dword handle)
{
    ViewAs<ENGINE_SERVER>(&g_server)->ReleaseResource(handle);
}

long API_BASE_CON::v05(long moduleName, char *dataName)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->FindResourceHandle((const char *)moduleName, dataName);
}

long API_BASE_CON::v06(long type, long name)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->LoadResourceByName((int)type, (const char *)name);
}

long API_BASE_CON::v07(long type, long name)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->OpenResourceStub((int)type, (dword)name);
}

void API_BASE_CON::v08(dword index)
{
    ViewAs<G04_CACHE>(&g_geometryCache)->DeleteRecord((int)index);
}

void API_BASE_CON::v09(void *resource)
{
    ViewAs<ENGINE_SERVER>(&g_server)->ReleaseLoadedResource(resource);
}

void API_BASE_CON::v10(dword text)
{
    ViewAs<ENGINE_SERVER>(&g_server)->SetErrorText((const char *)text);
}

long API_BASE_CON::v11(long handle, long moduleName, long dataName)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->GetResourceNames((dword)handle, (char **)moduleName,
                                                                    (char **)dataName);
}

void *API_BASE_CON::v12()
{
    return &g_log;
}

dword API_BASE_CON::v13(dword index)
{
    return (dword)g_fontManager.GetFont((int)index);
}

void *API_BASE_CON::v14()
{
    return &g_debugLineHeight;
}

dword API_BASE_CON::v15(dword)
{
    return 0;
}

long API_BASE_CON::v16(long name, long fileName)
{
    return (long)g_fontManager.LoadFont((const char *)name, (const char *)fileName);
}

long API_BASE_CON::v17(long fontIndex, long text)
{
    return (long)g_fontManager.MeasureText((int)fontIndex, (const char *)text);
}

long API_BASE_CON::v18(long fontIndex, long text)
{
    return (long)g_fontManager.MeasureWord((int)fontIndex, (const char *)text);
}

long API_BASE_CON::v19(long fontIndex, long lineStarts, long text)
{
    return (long)g_fontManager.WrapText((int)fontIndex, (void **)lineStarts, (const char *)text);
}

long API_BASE_CON::v20(long fontIndex, long position, long ch)
{
    return (long)g_fontManager.DrawGlyphQuad((int)fontIndex, (float *)position, (unsigned char)ch);
}

void API_BASE_CON::v21(dword fontIndex, dword rect, dword text, float flags)
{
    g_fontManager.DrawText((int)fontIndex, (float *)rect, (const char *)text, reinterpret_cast<int &>(flags));
}

void API_BASE_CON::v22(dword state)
{
    ViewAs<FontTextureCache>(&g_dataTable)->SetPose((const dword *)state);
}

void API_BASE_CON::v23(dword value0, dword value1, dword value2, dword value3, dword)
{
    g_globalVars1[0] = value0;
    g_globalVars1[1] = value1;
    g_globalVars1[2] = value2;
    g_globalVars1[3] = value3;
}

dword API_BASE_CON::v24()
{
    return (dword)g_server.m_hwnd;
}

long API_BASE_CON::v25(long name)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->LoadModule((const char *)name);
}

void API_BASE_CON::v26(dword name)
{
    ViewAs<ENGINE_SERVER>(&g_server)->ReleaseModuleByName((const char *)name);
}

void API_BASE_CON::v27(dword index)
{
    ViewAs<ENGINE_SERVER>(&g_server)->ReleaseModule((int)index);
}

long API_BASE_CON::v28(long name)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->FindModule((const char *)name);
}

void API_BASE_CON::v29(dword *screenSize)
{
    screenSize[0] = lpContext->m_unk_9C3F0;
    screenSize[1] = lpContext->m_unk_9C3F4;
}

void API_BASE_CON::v30(dword flags)
{
    g_server.SetFrameFlags(flags);
}

void *API_BASE_CON::v31()
{
    return &g_server.m_config;
}

long API_BASE_CON::v32(long config, long directCopy)
{
    ViewAs<ENGINE_SERVER>(&g_server)->ChangeMode((const ENGINE_CONFIG *)config, (int)directCopy);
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

long API_BASE_CON::v35(long name, long type, long initArg)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->CreateEntityDefault((const char *)name, (int)type, (int)initArg);
}

long API_BASE_CON::v36(long name, long category, long unused, long configId, long type, long initArg)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->CreateEntity((const char *)name, (const char *)category, (int)configId, (int)unused, (int)type,
                                     (int)initArg);
}

dword API_BASE_CON::v37(dword handle)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (dword)layer->DeleteEntity((int)handle, 1);
}

long API_BASE_CON::v38()
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return layer->m_entityCount;
}

void *API_BASE_CON::v39(dword entityIndex)
{
    long index = (long)entityIndex;
    if (index < 0)
        return 0;
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    if (index >= layer->m_entityCount)
        return 0;
    return layer->m_entities[index];
}

dword API_BASE_CON::v40(dword handle)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (dword)layer->GetEntity((int)handle);
}

long API_BASE_CON::v41(long serviceId)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->FindEntityByServiceId((int)serviceId);
}

long API_BASE_CON::v42(long name, long mode)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->OpenEntity((const char *)name, (int)mode);
}

long API_BASE_CON::v43()
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->SelectNextEntity();
}

long API_BASE_CON::v44(long id, long down)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->MoveToEdge((long)id, (int)down);
}

void __cdecl API_BASE_CON::v45(long message, long destination, long source, char *fmt, ...)
{
    ENGINE_MESSAGE_BUFFER *msg;
    if (m_nLayerIndex < 0)
        msg = &g_server.m_defaultMessage;
    else
        msg = &g_server.m_layerPtrs[m_nLayerIndex]->m_message;

    msg->m_message = (dword)message;
    msg->m_destination = (dword)destination;
    msg->m_source = (dword)source;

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

long __cdecl API_BASE_CON::v46(long message, long destination, long source, char *fmt, ...)
{
    ENGINE_MESSAGE_BUFFER *msg;
    if (m_nLayerIndex < 0)
        msg = &g_server.m_defaultMessage;
    else
        msg = &g_server.m_layerPtrs[m_nLayerIndex]->m_message;

    msg->m_message = (dword)message;
    msg->m_destination = (dword)destination;
    msg->m_source = (dword)source;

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
        g_logPointer->AppendTrace(fmt);
        g_logPointer->AppendTrace(g_strTraceApiBaseConSend);
        throw;
    }
    return result;
}

void *__cdecl API_BASE_CON::v47(long message, long destination, long source, char *fmt, ...)
{
    ENGINE_MESSAGE_BUFFER *msg;
    if (m_nLayerIndex < 0)
        msg = &g_server.m_defaultMessage;
    else
        msg = &g_server.m_layerPtrs[m_nLayerIndex]->m_message;

    msg->m_message = (dword)message;
    msg->m_destination = (dword)destination;
    msg->m_source = (dword)source;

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

void API_BASE_CON::v49(long mode, long handle, long value)
{
    ViewAs<ENGINE_SERVER>(&g_server)->SetWorldState((int)mode, (int)handle, (int)value);
}

long API_BASE_CON::v50()
{
    return m_nLayerId;
}

long API_BASE_CON::v51(long fileName)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->CreateCore((const char *)fileName);
}

long API_BASE_CON::v52(long handle)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->DestroyCore((int)handle);
}

long API_BASE_CON::v53(long handle, long shareMode, long paused, long shareLimit)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->SetCoreState((int)handle, (int)shareMode, (int)paused,
                                                                (int)shareLimit);
}

void API_BASE_CON::v54(dword, dword flags)
{
    if (m_nLayerIndex < 0)
        return;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    layer->m_unk_BD98 = flags;
}

long API_BASE_CON::v55(long handle)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->GetCoreId((int)handle);
}

long API_BASE_CON::v56(long handle)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->GetCoreIndex((int)handle);
}

long API_BASE_CON::v57(long handle, long direction)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->MoveCoreZOrder((int)handle, (int)direction);
}

long API_BASE_CON::v58(dword handle)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->IsCoreValid((int)handle);
}

void *API_BASE_CON::v59(long coreHandle, long interfaceType)
{
    if (coreHandle < 0)
    {
        switch (interfaceType)
        {
            case 0:
                return ViewAs<ENGINE_SERVER>(&g_server)->GetCoreVisual((int)coreHandle);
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

    switch (interfaceType)
    {
        case 0:
            return ViewAs<ENGINE_SERVER>(&g_server)->GetCoreVisual((int)coreHandle);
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

void *API_BASE_CON::v60(long handle)
{
    return ViewAs<ENGINE_SERVER>(&g_server)->GetCoreVisual((int)handle);
}

long API_BASE_CON::v61()
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return layer->m_layerMode;
}

long API_BASE_CON::v62(long add, long handle, long limit)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    if (add)
        return (long)layer->AddWatcher((int)handle, (int)limit);
    return (long)layer->RemoveWatcher((int)handle);
}

void API_BASE_CON::v63(dword limit)
{
    if (m_nLayerIndex < 0)
        return;
    if ((long)limit < 0)
        g_server.m_messageCount = 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    layer->SetWatcherLimit((int)limit);
}

long API_BASE_CON::v64(long add, long handle, long eventCode, long fieldIndex, long mask)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    if (add)
        return (long)layer->AddEvent((int)handle, (int)eventCode, (int)fieldIndex, (int)mask);
    return (long)layer->RemoveEvent((int)handle);
}

long API_BASE_CON::v65(long handle)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->SetControlledEntity((int)handle);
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

long API_BASE_CON::v68(long desc)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->AddCamera((const ENGINE_CAMERA_RECORD *)desc);
}

long API_BASE_CON::v69(dword slot)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->RemoveCamera((int)slot);
}

long API_BASE_CON::v70(long slot, long vecA, long vecB)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->SetCameraVectors((int)slot, (const float *)vecA, (const float *)vecB);
}

long API_BASE_CON::v71(long slot, long desc)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->UpdateCamera((int)slot, (const ENGINE_CAMERA_RECORD *)desc);
}

long API_BASE_CON::v72(long slot, long direction)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->MoveCamera((int)slot, (int)direction);
}

long API_BASE_CON::v73(long index)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->GetCameraSlotByIndex((int)index);
}

long API_BASE_CON::v74(long slot)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->GetCameraIndexBySlot((int)slot);
}

dword API_BASE_CON::v75(dword slot)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (dword)layer->GetCamera((int)slot);
}

long API_BASE_CON::v76(long value)
{
    return g_server.SetCursorValue((dword)value);
}

void API_BASE_CON::v77(long mode, long pos)
{
    g_server.SetupCursor((dword)mode, (POINT *)pos);
}

long API_BASE_CON::v78(dword *cursorPos)
{
    if (cursorPos)
    {
        if (g_server.m_cursorMode == 1)
        {
            cursorPos[0] = (dword)g_server.m_cursorPos.x;
            cursorPos[1] = (dword)g_server.m_cursorPos.y;
        }
        else
        {
            cursorPos[0] = (dword)g_server.m_cursorCenter.x;
            cursorPos[1] = (dword)g_server.m_cursorCenter.y;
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

long API_BASE_CON::v81(long childId, long parentId)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->Link(childId, parentId);
}

long API_BASE_CON::v82(long childId)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->Unlink(childId);
}

long API_BASE_CON::v83(long rootId)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->ExecuteChain(rootId);
}

long API_BASE_CON::v84(long rootId, long field, long value, long mode)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->SetChainField(rootId, (int)field, (dword)value, (int)mode);
}

void *API_BASE_CON::v85(dword rootId, dword *outCount)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    ViewAs<ENGINE_LAYER>(layer)->BuildChainList(rootId);
    if (outCount)
        *outCount = layer->m_chainCount;
    return &layer->m_chain[0];
}

long API_BASE_CON::v86(long childId)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->FindRoot(childId);
}

long API_BASE_CON::v87(char *faceName, long height, long style)
{
    return (long)ViewAs<FontTextureCache>(&g_dataTable)->LoadPage(faceName, (int)height, (int)style);
}

long API_BASE_CON::v88(long index)
{
    return (long)ViewAs<FontTextureCache>(&g_dataTable)->SetCurrentPage((int)index);
}

void API_BASE_CON::v89(long index)
{
    ViewAs<FontTextureCache>(&g_dataTable)->ReleasePage((int)index);
}

void API_BASE_CON::v90(long red, long green, long blue)
{
    ViewAs<FontTextureCache>(&g_dataTable)->ApplyColor((byte)red, (byte)green, (byte)blue);
}

void API_BASE_CON::v91(long value)
{
    ViewAs<FontTextureCache>(&g_dataTable)->SetCurrentPageAux((dword)value);
}

dword API_BASE_CON::v92()
{
    return ViewAs<FontTextureCache>(&g_dataTable)->GetCurrentPageFontHeight();
}

long API_BASE_CON::v93(long text)
{
    return (long)ViewAs<FontTextureCache>(&g_dataTable)->MeasureCurrentText((byte *)text);
}

long API_BASE_CON::v94(long x, long y, long text)
{
    return (long)ViewAs<FontTextureCache>(&g_dataTable)->DrawCurrentPage((int)x, (int)y, (byte *)text);
}

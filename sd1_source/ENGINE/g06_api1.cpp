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

long API_BASE_CON::OpenResourceByName(const char *moduleName, const char *dataName)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->OpenResourceByName(moduleName, dataName);
}

long API_BASE_CON::InvokeModuleCreate(long handle)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->InvokeModuleCreate((dword)handle);
}

void API_BASE_CON::UnloadByName(const char *moduleName, const char *dataName)
{
    ViewAs<ENGINE_SERVER>(&g_server)->UnloadByName(moduleName, dataName);
}

void API_BASE_CON::ReleaseResource(dword handle)
{
    ViewAs<ENGINE_SERVER>(&g_server)->ReleaseResource(handle);
}

long API_BASE_CON::FindResourceHandle(const char *moduleName, const char *dataName)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->FindResourceHandle(moduleName, dataName);
}

long API_BASE_CON::LoadResourceByName(long type, const char *name)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->LoadResourceByName((int)type, name);
}

long API_BASE_CON::OpenResourceStub(long type, long name)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->OpenResourceStub((int)type, (dword)name);
}

void API_BASE_CON::ReleaseGeometryRecord(dword index)
{
    ViewAs<G04_CACHE>(&g_geometryCache)->DeleteRecord((int)index);
}

void API_BASE_CON::ReleaseLoadedResource(void *resource)
{
    ViewAs<ENGINE_SERVER>(&g_server)->ReleaseLoadedResource(resource);
}

void API_BASE_CON::SetErrorText(const char *text)
{
    ViewAs<ENGINE_SERVER>(&g_server)->SetErrorText(text);
}

long API_BASE_CON::GetResourceNames(long handle, char **moduleName, char **dataName)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->GetResourceNames((dword)handle, moduleName, dataName);
}

void *API_BASE_CON::GetLog()
{
    return &g_log;
}

void *API_BASE_CON::GetFont(dword index)
{
    return g_fontManager.GetFont((int)index);
}

void *API_BASE_CON::GetFontLineHeightPtr()
{
    return &g_debugLineHeight;
}

dword API_BASE_CON::UnknownStub15(dword unused)
{
    return 0;
}

long API_BASE_CON::LoadFont(const char *name, const char *fileName)
{
    return g_fontManager.LoadFont(name, fileName);
}

long API_BASE_CON::MeasureText(long fontIndex, const char *text)
{
    return g_fontManager.MeasureText((int)fontIndex, text);
}

long API_BASE_CON::MeasureWord(long fontIndex, const char *text)
{
    return g_fontManager.MeasureWord((int)fontIndex, text);
}

long API_BASE_CON::WrapText(long fontIndex, void **lineStarts, const char *text)
{
    return g_fontManager.WrapText((int)fontIndex, lineStarts, text);
}

long API_BASE_CON::DrawGlyphQuad(long fontIndex, float *position, unsigned char ch)
{
    return g_fontManager.DrawGlyphQuad((int)fontIndex, position, ch);
}

void API_BASE_CON::DrawFontText(dword fontIndex, RECT_F *rect, const char *text, dword flags)
{
    g_fontManager.DrawText((int)fontIndex, (float *)rect, text, (int)flags);
}

void API_BASE_CON::SetFontCacheClipRect(const void *state)
{
    ViewAs<FontTextureCache>(&g_dataTable)->SetPose((const dword *)state);
}

void API_BASE_CON::SetFontClipRect(RECT_F rect, dword flag)
{
    memcpy(g_globalVars1, &rect, sizeof(g_globalVars1));
}

dword API_BASE_CON::GetWindowHandle()
{
    return (dword)g_server.m_hwnd;
}

long API_BASE_CON::LoadModule(const char *name)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->LoadModule(name);
}

void API_BASE_CON::ReleaseModuleByName(const char *name)
{
    ViewAs<ENGINE_SERVER>(&g_server)->ReleaseModuleByName(name);
}

void API_BASE_CON::ReleaseModule(dword index)
{
    ViewAs<ENGINE_SERVER>(&g_server)->ReleaseModule((int)index);
}

long API_BASE_CON::FindModule(const char *name)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->FindModule(name);
}

void API_BASE_CON::GetScreenSize(void *screenSize)
{
    dword *size = (dword *)screenSize;
    size[0] = lpContext->m_unk_9C3F0;
    size[1] = lpContext->m_unk_9C3F4;
}

void API_BASE_CON::SetFrameFlags(dword flags)
{
    g_server.SetFrameFlags(flags);
}

void *API_BASE_CON::GetGameConfig()
{
    return &g_server.m_config;
}

long API_BASE_CON::ChangeMode(const void *config, long directCopy)
{
    ViewAs<ENGINE_SERVER>(&g_server)->ChangeMode((const ENGINE_CONFIG *)config, (int)directCopy);
    return 0;
}

void API_BASE_CON::GetSetTimeScale(float value, float *oldValue)
{
    if (oldValue)
        *oldValue = g_server.m_timeScale;
    if (value >= 0.0f)
        g_server.m_timeScale = value;
}

long API_BASE_CON::CreateEntityObsolete(const char *name, long category, long type)
{
    if (m_nLayerIndex < 0)
        return -1;
    ThrowObsoleteCreateEntity();
    return -1;
}

long API_BASE_CON::CreateEntityDefault(const char *name, long type, long initArg)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->CreateEntityDefault(name, (int)type, (int)initArg);
}

long API_BASE_CON::CreateEntity(const char *name, const char *category, long unused, long configId, long type,
                                long initArg)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->CreateEntity(name, category, (int)configId, (int)unused, (int)type, (int)initArg);
}

dword API_BASE_CON::DeleteEntity(dword handle)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (dword)layer->_DeleteEntity((int)handle, 1);
}

long API_BASE_CON::GetEntityCount()
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return layer->m_entityCount;
}

void *API_BASE_CON::GetEntityByIndex(dword entityIndex)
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

dword API_BASE_CON::GetEntity(dword handle)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (dword)layer->GetEntity((int)handle);
}

long API_BASE_CON::FindEntityByServiceId(long serviceId)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->FindEntityByServiceId((int)serviceId);
}

long API_BASE_CON::FindEntityByName(const char *moduleName, const char *dataName)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->FindEntityByName(moduleName, dataName);
}

long API_BASE_CON::SelectNextEntity()
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->SelectNextEntity();
}

long API_BASE_CON::MoveEntityToEdge(long id, long down)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->MoveToEdge((long)id, (int)down);
}

void __cdecl API_BASE_CON::Send_Command(long message, long destination, long source, char *fmt, ...)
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

long __cdecl API_BASE_CON::Send_Message(long _Message, long _Destination, long _Source, char *_Data_Format, ...)
{
    ENGINE_MESSAGE_BUFFER *msg;
    if (m_nLayerIndex < 0)
        msg = &g_server.m_defaultMessage;
    else
        msg = &g_server.m_layerPtrs[m_nLayerIndex]->m_message;

    msg->m_message = (dword)_Message;
    msg->m_destination = (dword)_Destination;
    msg->m_source = (dword)_Source;

    byte *out = msg->m_data;
    if (_Data_Format && *_Data_Format)
    {
        va_list ap;
        va_start(ap, _Data_Format);
        for (char *p = _Data_Format; *p; ++p)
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
            result = (long)ViewAs<ENGINE_SERVER>(&g_server)->Transfer_Message((MESSAGE *)msg);
        else
            result = (long)g_server.m_layerPtrs[m_nLayerIndex]->Transfer_Message((ENGINE_SERVER_MESSAGE *)msg);
    }
    catch (...)
    {
        g_logPointer->AppendTrace(_Data_Format);
        g_logPointer->AppendTrace(g_strTraceApiBaseConSend);
        throw;
    }
    return result;
}

void *__cdecl API_BASE_CON::Send_Event_For_Reply(long message, long destination, long source, char *fmt, ...)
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

long API_BASE_CON::GetLayerCount()
{
    return g_server.m_layerCount;
}

void API_BASE_CON::SetWorldState(long mode, long handle, long value)
{
    ViewAs<ENGINE_SERVER>(&g_server)->SetWorldState((int)mode, (int)handle, (int)value);
}

long API_BASE_CON::GetLayerId()
{
    return m_nLayerId;
}

long API_BASE_CON::CreateCore(const char *fileName)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->CreateCore(fileName);
}

long API_BASE_CON::DestroyCore(long handle)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->DestroyCore((int)handle);
}

long API_BASE_CON::SetCoreState(long handle, long shareMode, long paused, long shareLimit)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->SetCoreState((int)handle, (int)shareMode, (int)paused,
                                                                (int)shareLimit);
}

void API_BASE_CON::UnknownStub54(dword unused, dword flags)
{
    if (m_nLayerIndex < 0)
        return;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    layer->m_unk_BD98 = flags;
}

long API_BASE_CON::GetCoreId(long handle)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->GetCoreId((int)handle);
}

long API_BASE_CON::GetCoreIndex(long handle)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->GetCoreIndex((int)handle);
}

long API_BASE_CON::MoveCoreZOrder(long handle, long direction)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->MoveCoreZOrder((int)handle, (int)direction);
}

long API_BASE_CON::IsCoreValid(dword handle)
{
    return (long)ViewAs<ENGINE_SERVER>(&g_server)->IsCoreValid((int)handle);
}

void *API_BASE_CON::GetService(long coreHandle, long interfaceType)
{
    if (coreHandle < 0)
    {
        switch (interfaceType)
        {
            case 0:
                return ViewAs<ENGINE_SERVER>(&g_server)->GetCoreVisual((int)coreHandle);
            case 1:
                return &g_server.m_render2dApi;
            case 2:
                return &g_server.m_coreApi;
            case 3:
                return &g_server.m_soundApi;
            case 4:
                return &g_server.m_movieApi;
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
            return &layer->m_render2dApi;
        }
        case 2:
        {
            LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
            return &layer->m_coreApi;
        }
        case 3:
        {
            LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
            return &layer->m_soundApi;
        }
        case 4:
            return &g_server.m_movieApi;
        default:
            return 0;
    }
}

void *API_BASE_CON::GetCoreInterface(long handle)
{
    return ViewAs<ENGINE_SERVER>(&g_server)->GetCoreVisual((int)handle);
}

long API_BASE_CON::GetLayerMode()
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return layer->m_layerMode;
}

long API_BASE_CON::SetWatcher(long add, long handle, long limit)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    if (add)
        return (long)layer->AddWatcher((int)handle, (int)limit);
    return (long)layer->RemoveWatcher((int)handle);
}

void API_BASE_CON::SetWatcherLimit(dword limit)
{
    if (m_nLayerIndex < 0)
        return;
    if ((long)limit < 0)
        g_server.m_messageCount = 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    layer->SetWatcherLimit((int)limit);
}

long API_BASE_CON::SetEvent(long add, long handle, long eventCode, long fieldIndex, long mask)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    if (add)
        return (long)layer->AddEvent((int)handle, (int)eventCode, (int)fieldIndex, (int)mask);
    return (long)layer->RemoveEvent((int)handle);
}

long API_BASE_CON::SetControlledEntity(long handle)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->SetControlledEntity((int)handle);
}

long API_BASE_CON::GetSelectedEntityId()
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return layer->m_selectedEntityId;
}

long API_BASE_CON::GetCameraCount()
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return layer->m_cameraCount;
}

long API_BASE_CON::AddCamera(const void *desc)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->AddCamera((const ENGINE_CAMERA_RECORD *)desc);
}

long API_BASE_CON::RemoveCamera(dword slot)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->RemoveCamera((int)slot);
}

long API_BASE_CON::SetCameraVectors(long slot, const void *vecA, const void *vecB)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->SetCameraVectors((int)slot, (const float *)vecA, (const float *)vecB);
}

long API_BASE_CON::UpdateCamera(long slot, const void *desc)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->UpdateCamera((int)slot, (const ENGINE_CAMERA_RECORD *)desc);
}

long API_BASE_CON::MoveCamera(long slot, long direction)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->MoveCamera((int)slot, (int)direction);
}

long API_BASE_CON::GetCameraSlotByIndex(long index)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->GetCameraSlotByIndex((int)index);
}

long API_BASE_CON::GetCameraIndexBySlot(long slot)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)layer->GetCameraIndexBySlot((int)slot);
}

void *API_BASE_CON::GetCamera(dword slot)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return layer->GetCamera((int)slot);
}

long API_BASE_CON::SetCursorTexture(long value)
{
    return g_server.SetCursorValue((dword)value);
}

void API_BASE_CON::SetupCursor(long mode, void *pos)
{
    g_server.SetupCursor((dword)mode, (POINT *)pos);
}

long API_BASE_CON::GetCursorState(void *cursorPos)
{
    if (cursorPos)
    {
        dword *pos = (dword *)cursorPos;
        if (g_server.m_cursorMode == 1)
        {
            pos[0] = (dword)g_server.m_cursorPos.x;
            pos[1] = (dword)g_server.m_cursorPos.y;
        }
        else
        {
            pos[0] = (dword)g_server.m_cursorCenter.x;
            pos[1] = (dword)g_server.m_cursorCenter.y;
        }
    }
    return (long)g_server.m_cursorMode;
}

long API_BASE_CON::GetCursorTexture()
{
    return g_server.GetCursorValue();
}

void *API_BASE_CON::GetCursorPosPtr()
{
    return g_server.GetCursorPosPtr();
}

long API_BASE_CON::LinkEntity(long childId, long parentId)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->Link(childId, parentId);
}

long API_BASE_CON::UnlinkEntity(long childId)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->Unlink(childId);
}

long API_BASE_CON::ExecuteChain(long rootId)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->ExecuteChain(rootId);
}

long API_BASE_CON::SetChainField(long rootId, long field, long value, long mode)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->SetChainField(rootId, (int)field, (dword)value, (int)mode);
}

void *API_BASE_CON::BuildChainList(dword rootId, void *outCount)
{
    if (m_nLayerIndex < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    ViewAs<ENGINE_LAYER>(layer)->Build_ChainList(rootId);
    if (outCount)
        *(dword *)outCount = layer->m_chainCount;
    return &layer->m_chain[0];
}

long API_BASE_CON::FindRoot(long childId)
{
    if (m_nLayerIndex < 0)
        return -1;
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    return (long)ViewAs<ENGINE_LAYER>(layer)->FindRoot(childId);
}

long API_BASE_CON::LoadFontPage(const char *faceName, long height, long style)
{
    return (long)ViewAs<FontTextureCache>(&g_dataTable)->LoadPage(faceName, (int)height, (int)style);
}

long API_BASE_CON::SetCurrentFontPage(long index)
{
    return (long)ViewAs<FontTextureCache>(&g_dataTable)->SetCurrentPage((int)index);
}

void API_BASE_CON::ReleaseFontPage(long index)
{
    ViewAs<FontTextureCache>(&g_dataTable)->ReleasePage((int)index);
}

void API_BASE_CON::SetFontColor(long red, long green, long blue)
{
    ViewAs<FontTextureCache>(&g_dataTable)->ApplyColor((byte)red, (byte)green, (byte)blue);
}

void API_BASE_CON::SetCurrentPageAux(long value)
{
    ViewAs<FontTextureCache>(&g_dataTable)->SetCurrentPageAux((dword)value);
}

dword API_BASE_CON::GetFontHeight()
{
    return ViewAs<FontTextureCache>(&g_dataTable)->GetCurrentPageFontHeight();
}

long API_BASE_CON::MeasureCurrentText(char *text)
{
    return (long)ViewAs<FontTextureCache>(&g_dataTable)->MeasureCurrentText((byte *)text);
}

long API_BASE_CON::DrawCurrentPageText(long x, long y, char *text)
{
    return (long)ViewAs<FontTextureCache>(&g_dataTable)->DrawCurrentPage((int)x, (int)y, (byte *)text);
}

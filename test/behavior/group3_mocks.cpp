#include "group3_mocks.h"
#include <stdlib.h>
#include <stdio.h>

SOUND_API::~SOUND_API()
{
}

long SOUND_API::PlaySoundByName(const char *, dword, dword)
{
    return 0;
}

long SOUND_API::SetSoundParam(dword, dword, dword)
{
    return 0;
}

void SOUND_API::ControlSound(dword, void *)
{
}

void SOUND_API::PlayMusic(char *, dword)
{
}

void SOUND_API::SetSoundParams(CVECTOR, CVECTOR)
{
}

void SOUND_API::ControlMusic(dword)
{
}

float SOUND_API::GetMusicProgress(dword)
{
    return 0.0f;
}

void SOUND_API::ReleaseSound(dword)
{
}

void SOUND_API::SetMasterVolume(float)
{
}

dword SOUND_API::IsMusicEnabled()
{
    return 0;
}

dword SOUND_API::IsSoundEnabled()
{
    return 0;
}

dword SOUND_API::IsSoundPlayingById(dword)
{
    return 0;
}

dword SOUND_API::IsSoundPlaying(char *)
{
    return 0;
}

Group3Service::Group3Service()
{
    m_texture = 1000;
    m_loadTextureCount = 0;
    m_lastTextureName[0] = 0;
    m_textureDescHook = 0;
    m_contextSlotHook = 0;
    m_trackHook = 0;
    m_frameCountHook = 0;
    m_queryCollisionHook = 0;
    m_traceModelHook = 0;
    m_renderStateHook = 0;
    m_setRenderStateCount = 0;
    m_drawProjectedCount = 0;
    m_setAnimIndexCount = 0;
    m_setAnimIndexResult = 0;
}

long Group3Service::LoadTextureResource(dword fileName)
{
    ++m_loadTextureCount;
    const char *name = reinterpret_cast<const char *>(fileName);
    if (name)
    {
        strncpy(m_lastTextureName, name, sizeof(m_lastTextureName) - 1);
        m_lastTextureName[sizeof(m_lastTextureName) - 1] = 0;
    }
    else
    {
        m_lastTextureName[0] = 0;
    }
    return m_texture;
}

long Group3Service::GetTextureDesc(dword index)
{
    if (m_textureDescHook)
        return m_textureDescHook(index);
    return 0;
}

ENGINE_CONTEXT_SLOT *Group3Service::GetContextSlot(dword index)
{
    if (m_contextSlotHook)
        return m_contextSlotHook(index);
    return 0;
}

long Group3Service::GetTrack(dword outVertices, dword outTriangles, dword index, dword subIndex)
{
    if (m_trackHook)
        return m_trackHook(outVertices, outTriangles, index, subIndex);
    return 0;
}

long Group3Service::GetFrameCount(dword index)
{
    if (m_frameCountHook)
        return m_frameCountHook(index);
    return 0;
}

long Group3Service::QueryCollision(dword origin, dword angles, dword extents, dword outCount, dword flags,
                                   dword handles)
{
    if (m_queryCollisionHook)
        return m_queryCollisionHook(origin, angles, extents, outCount, flags, handles);
    return 0;
}

float Group3Service::TraceModel(dword start, dword end, dword objectIdOut, dword groupOut, dword triangleOut,
                                dword normalOut, dword flags, dword idList)
{
    if (m_traceModelHook)
        return m_traceModelHook(start, end, objectIdOut, groupOut, triangleOut, normalOut, flags, idList);
    return 0.0f;
}

long Group3Service::GetRenderState(dword state, dword outValue)
{
    if (m_renderStateHook)
        return m_renderStateHook(state, outValue);
    if (outValue)
        *reinterpret_cast<dword *>(outValue) = 0;
    return 0;
}

void Group3Service::SetRenderState(dword state, dword value)
{
    ++m_setRenderStateCount;
}

long Group3Service::SetAnimIndex(dword index, dword newIndex)
{
    ++m_setAnimIndexCount;
    return m_setAnimIndexResult;
}

void Group3Service::DrawProjectedTriangles(dword verts, dword textureId)
{
    ++m_drawProjectedCount;
}

Group3Vapi::Group3Vapi()
{
    for (int i = 0; i < 8; ++i)
        m_services[i] = 0;
    m_font = 0;
    m_screen[0] = 1024;
    m_screen[1] = 768;
    m_layerId = 5;
    m_measureScale = 7;
    m_measureFixed = -1;
    m_camera = 0;
    m_cameraSlot = 0;
    m_gameConfig = 0;
    m_coreInterface = 0;
    m_getEntityHook = 0;
    m_findEntityHook = 0;
    m_findResourceHook = 0;
    m_buildChainHook = 0;
    m_selectNextHook = 0;
    m_createDefaultHook = 0;
    m_defaultEntityHandle = 0;
    ResetMessages();
    m_deleteEntityCount = 0;
    m_setupCursorCount = 0;
    m_lastDeletedEntity = 0;
}

void Group3Vapi::ResetMessages()
{
    m_messageCount = 0;
    m_commandCount = 0;
    m_eventCount = 0;
    m_lastMessage = 0;
    m_lastDestination = 0;
    m_lastSource = 0;
    m_lastLongCount = 0;
    m_lastBytesLength = 0;
    m_lastText[0] = 0;
    memset(m_lastBytes, 0, sizeof(m_lastBytes));
    for (int i = 0; i < 8; ++i)
        m_lastLongs[i] = 0;
    m_messageLogCount = 0;
}

void Group3Vapi::CaptureMessage(long message, long destination, long source, char *fmt, va_list args)
{
    m_lastMessage = message;
    m_lastDestination = destination;
    m_lastSource = source;
    m_lastLongCount = 0;
    m_lastBytesLength = 0;
    m_lastText[0] = 0;
    if (!fmt)
        return;

    for (const char *p = fmt; *p; ++p)
    {
        if (*p == 'l' || *p == 'd')
        {
            long value = va_arg(args, long);
            if (m_lastLongCount < 8)
                m_lastLongs[m_lastLongCount++] = value;
        }
        else if (*p == 'f')
        {
            double value = va_arg(args, double);
            if (m_lastLongCount < 8)
                m_lastLongs[m_lastLongCount++] = (long)value;
        }
        else if (*p == 'p')
        {
            void *value = va_arg(args, void *);
            if (m_lastLongCount < 8)
                m_lastLongs[m_lastLongCount++] = (long)value;
        }
        else if (*p == 's')
        {
            long length = va_arg(args, long);
            const char *text = va_arg(args, const char *);
            int copyLength = (int)length;
            if (copyLength < 0)
                copyLength = 0;
            if (copyLength > (int)sizeof(m_lastBytes) - 1)
                copyLength = (int)sizeof(m_lastBytes) - 1;
            if (text && copyLength > 0)
                memcpy(m_lastBytes, text, (size_t)copyLength);
            m_lastBytesLength = copyLength;
            int textLength = copyLength;
            if (textLength > (int)sizeof(m_lastText) - 1)
                textLength = (int)sizeof(m_lastText) - 1;
            if (text && textLength > 0)
                memcpy(m_lastText, text, (size_t)textLength);
            m_lastText[textLength] = 0;
        }
    }

    if (m_messageLogCount < 32)
    {
        GROUP3_MESSAGE_LOG *entry = &m_messages[m_messageLogCount++];
        entry->m_message = message;
        entry->m_destination = destination;
        entry->m_source = source;
        entry->m_longCount = m_lastLongCount;
        for (int index = 0; index < 4; ++index)
            entry->m_longs[index] = index < m_lastLongCount ? m_lastLongs[index] : 0;
        entry->m_bytesLength = m_lastBytesLength;
        memset(entry->m_bytes, 0, sizeof(entry->m_bytes));
        if (m_lastBytesLength > 0)
            memcpy(entry->m_bytes, m_lastBytes, (size_t)m_lastBytesLength);
        strncpy(entry->m_text, m_lastText, sizeof(entry->m_text) - 1);
        entry->m_text[sizeof(entry->m_text) - 1] = 0;
    }
}

void *Group3Vapi::GetFont(dword index)
{
    return m_font;
}

long Group3Vapi::MeasureText(long fontIndex, const char *text)
{
    if (m_measureFixed >= 0)
        return m_measureFixed;
    if (!text)
        return 0;
    return (long)strlen(text) * m_measureScale;
}

void Group3Vapi::GetScreenSize(void *screenSize)
{
    long *size = reinterpret_cast<long *>(screenSize);
    size[0] = m_screen[0];
    size[1] = m_screen[1];
}

void *Group3Vapi::GetService(long coreHandle, long interfaceType)
{
    if (interfaceType >= 0 && interfaceType < 8)
        return m_services[interfaceType];
    return 0;
}

void *Group3Vapi::GetGameConfig()
{
    return m_gameConfig;
}

dword Group3Vapi::GetEntity(dword handle)
{
    if (m_getEntityHook)
        return (dword)m_getEntityHook(handle);
    return 0;
}

long Group3Vapi::FindEntityByName(const char *moduleName, const char *dataName)
{
    if (m_findEntityHook)
        return m_findEntityHook(moduleName, dataName);
    return -1;
}

long Group3Vapi::FindResourceHandle(const char *moduleName, const char *dataName)
{
    if (m_findResourceHook)
        return m_findResourceHook(moduleName, dataName);
    return -1;
}

long Group3Vapi::SelectNextEntity()
{
    if (m_selectNextHook)
        return m_selectNextHook();
    return 0;
}

long Group3Vapi::CreateEntityDefault(const char *name, long type, long initArg)
{
    if (m_createDefaultHook)
        return m_createDefaultHook(name, type, initArg);
    return m_defaultEntityHandle;
}

void *Group3Vapi::BuildChainList(dword rootId, void *outCount)
{
    if (m_buildChainHook)
        return m_buildChainHook(rootId, outCount);
    return 0;
}

long Group3Vapi::GetLayerId()
{
    return m_layerId;
}

void *Group3Vapi::GetCamera(dword slot)
{
    return m_camera;
}

long Group3Vapi::GetCameraSlotByIndex(long index)
{
    return m_cameraSlot;
}

void *Group3Vapi::GetCoreInterface(long handle)
{
    return m_coreInterface;
}

void Group3Vapi::SetupCursor(long mode, void *pos)
{
    ++m_setupCursorCount;
}

long Group3Vapi::GetCursorState(void *cursorPos)
{
    if (cursorPos)
        *reinterpret_cast<dword *>(cursorPos) = 0;
    return 0;
}

dword __cdecl Group3Vapi::Send_Command(long message, long destination, long source, char *fmt, ...)
{
    ++m_commandCount;
    va_list args;
    va_start(args, fmt);
    CaptureMessage(message, destination, source, fmt, args);
    va_end(args);
    return 0;
}

long __cdecl Group3Vapi::Send_Message(long message, long destination, long source, char *fmt, ...)
{
    ++m_messageCount;
    va_list args;
    va_start(args, fmt);
    CaptureMessage(message, destination, source, fmt, args);
    va_end(args);
    return 1;
}

void *__cdecl Group3Vapi::Send_Event_For_Reply(long message, long destination, long source, char *fmt, ...)
{
    ++m_eventCount;
    va_list args;
    va_start(args, fmt);
    CaptureMessage(message, destination, source, fmt, args);
    va_end(args);
    return 0;
}

dword Group3Vapi::DeleteEntity(dword handle)
{
    ++m_deleteEntityCount;
    m_lastDeletedEntity = handle;
    return 0;
}

long Group3Vapi::SetWatcher(long add, long handle, long limit)
{
    return 1;
}

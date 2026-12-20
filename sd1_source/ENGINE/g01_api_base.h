#ifndef _G01_API_BASE_H_
#define _G01_API_BASE_H_

// Compatible local view of the G06 interface classes (owner G06).
// Declarations match g06_interfaces.h so mangled method/vtable symbols align;
// the API_BASE_CON constructor 0x41e470 is a G01 addition.

struct ENGINE_FLOAT3
{
    float x;
    float y;
    float z;
};

struct ENGINE_CONTEXT_SLOT
{
    byte m_unk[0x120];
};

extern const float g_f_zero;
extern float g_f_negOne;

class IEngineApi
{
public:
    virtual ~IEngineApi();

    virtual long v01(long moduleName, long dataName)
    {
        return -1;
    }

    virtual long v02(long handle)
    {
        return 0;
    }

    virtual void v03(void *moduleName, void *dataName)
    {
    }

    virtual void v04(dword handle)
    {
    }

    virtual long v05(long moduleName, char *dataName)
    {
        return -1;
    }

    virtual long v06(long type, long name)
    {
        return -1;
    }

    virtual long v07(long type, long name)
    {
        return -1;
    }

    virtual void v08(dword index)
    {
    }

    virtual void v09(void *resource)
    {
    }

    virtual void v10(dword text)
    {
    }

    virtual long v11(long handle, long moduleName, long dataName)
    {
        return 0;
    }

    virtual void *v12()
    {
        return 0;
    }

    virtual dword v13(dword index)
    {
        return 0;
    }

    virtual void *v14()
    {
        return 0;
    }

    virtual dword v15(dword)
    {
        return 0;
    }

    virtual long v16(long name, long fileName)
    {
        return -1;
    }

    virtual long v17(long fontIndex, long text)
    {
        return 0;
    }

    virtual long v18(long fontIndex, long text)
    {
        return 0;
    }

    virtual long v19(long fontIndex, long lineStarts, long text)
    {
        return 0;
    }

    virtual long v20(long fontIndex, long position, long ch)
    {
        return -1;
    }

    virtual void v21(dword fontIndex, dword rect, dword text, float flags)
    {
    }

    virtual void v22(dword state)
    {
    }

    virtual void v23(dword value0, dword value1, dword value2, dword value3, dword)
    {
    }

    virtual dword v24()
    {
        return 0;
    }

    virtual long v25(long name)
    {
        return -1;
    }

    virtual void v26(dword name)
    {
    }

    virtual void v27(dword index)
    {
    }

    virtual long v28(long name)
    {
        return -1;
    }

    virtual void v29(dword *screenSize)
    {
    }

    virtual void v30(dword flags)
    {
    }

    virtual void *v31()
    {
        return 0;
    }

    virtual long v32(long config, long directCopy)
    {
        return 0;
    }

    virtual void v33(float value, float *oldValue)
    {
    }

    virtual long v34(long name, long category, long type)
    {
        return -1;
    }

    virtual long v35(long name, long type, long initArg)
    {
        return -1;
    }

    virtual long v36(long name, long category, long unused, long configId, long type, long initArg)
    {
        return -1;
    }

    virtual dword v37(dword handle)
    {
        return 0;
    }

    virtual long v38()
    {
        return -1;
    }

    virtual void *v39(dword entityIndex)
    {
        return 0;
    }

    virtual dword v40(dword handle)
    {
        return 0;
    }

    virtual long v41(long serviceId)
    {
        return -1;
    }

    virtual long v42(long name, long mode)
    {
        return -1;
    }

    virtual long v43()
    {
        return -1;
    }

    virtual long v44(long id, long down)
    {
        return 0;
    }

    virtual void __cdecl v45(long message, long destination, long source, char *fmt, ...)
    {
    }

    virtual long __cdecl v46(long message, long destination, long source, char *fmt, ...)
    {
        return -1;
    }

    virtual void *__cdecl v47(long message, long destination, long source, char *fmt, ...)
    {
        return 0;
    }

    virtual long v48()
    {
        return -1;
    }

    virtual void v49(long mode, long handle, long value)
    {
    }

    virtual long v50()
    {
        return -1;
    }

    virtual long v51(long fileName)
    {
        return -1;
    }

    virtual long v52(long handle)
    {
        return 0;
    }

    virtual long v53(long handle, long shareMode, long paused, long shareLimit)
    {
        return 0;
    }

    virtual void v54(dword, dword flags)
    {
    }

    virtual long v55(long handle)
    {
        return -1;
    }

    virtual long v56(long handle)
    {
        return -1;
    }

    virtual long v57(long handle, long direction)
    {
        return 0;
    }

    virtual long v58(dword handle)
    {
        return 0;
    }

    virtual void *v59(long coreHandle, long interfaceType)
    {
        return 0;
    }

    virtual void *v60(long handle)
    {
        return 0;
    }

    virtual long v61()
    {
        return -1;
    }

    virtual long v62(long add, long handle, long limit)
    {
        return 0;
    }

    virtual void v63(dword limit)
    {
    }

    virtual long v64(long add, long handle, long eventCode, long fieldIndex, long mask)
    {
        return 0;
    }

    virtual long v65(long handle)
    {
        return -1;
    }

    virtual long v66()
    {
        return -1;
    }

    virtual long v67()
    {
        return -1;
    }

    virtual long v68(long desc)
    {
        return -1;
    }

    virtual long v69(dword slot)
    {
        return 0;
    }

    virtual long v70(long slot, long vecA, long vecB)
    {
        return 0;
    }

    virtual long v71(long slot, long desc)
    {
        return 0;
    }

    virtual long v72(long slot, long direction)
    {
        return 0;
    }

    virtual long v73(long index)
    {
        return -1;
    }

    virtual long v74(long slot)
    {
        return -1;
    }

    virtual dword v75(dword slot)
    {
        return 0;
    }

    virtual long v76(long value)
    {
        return 0;
    }

    virtual void v77(long mode, long pos)
    {
    }

    virtual long v78(dword *cursorPos)
    {
        return 0;
    }

    virtual long v79()
    {
        return -1;
    }

    virtual void *v80()
    {
        return 0;
    }

    virtual long v81(long childId, long parentId)
    {
        return 0;
    }

    virtual long v82(long childId)
    {
        return 0;
    }

    virtual long v83(long rootId)
    {
        return 0;
    }

    virtual long v84(long rootId, long field, long value, long mode)
    {
        return 0;
    }

    virtual void *v85(dword rootId, dword *outCount)
    {
        return 0;
    }

    virtual long v86(long childId)
    {
        return -1;
    }

    virtual long v87(char *faceName, long height, long style)
    {
        return -1;
    }

    virtual long v88(long index)
    {
        return -1;
    }

    virtual void v89(long index)
    {
    }

    virtual void v90(long red, long green, long blue)
    {
    }

    virtual void v91(long value)
    {
    }

    virtual dword v92()
    {
        return 0;
    }

    virtual long v93(long text)
    {
        return 0;
    }

    virtual long v94(long x, long y, long text)
    {
        return 0;
    }

    long m_nLayerIndex;  // +0x04
    long m_nLayerId;     // +0x08
};

class API_BASE_CON : public IEngineApi
{
public:
    API_BASE_CON()
    {
    }

    virtual ~API_BASE_CON()
    {
    }

    long v01(long moduleName, long dataName);
    long v02(long handle);
    void v03(void *moduleName, void *dataName);
    void v04(dword handle);
    long v05(long moduleName, char *dataName);
    long v06(long type, long name);
    long v07(long type, long name);
    void v08(dword index);
    void v09(void *resource);
    void v10(dword text);
    long v11(long handle, long moduleName, long dataName);
    void *v12();
    dword v13(dword index);
    void *v14();
    dword v15(dword);
    long v16(long name, long fileName);
    long v17(long fontIndex, long text);
    long v18(long fontIndex, long text);
    long v19(long fontIndex, long lineStarts, long text);
    long v20(long fontIndex, long position, long ch);
    void v21(dword fontIndex, dword rect, dword text, float flags);
    void v22(dword state);
    void v23(dword value0, dword value1, dword value2, dword value3, dword);
    dword v24();
    long v25(long name);
    void v26(dword name);
    void v27(dword index);
    long v28(long name);
    void v29(dword *screenSize);
    void v30(dword flags);
    void *v31();
    long v32(long config, long directCopy);
    void v33(float value, float *oldValue);
    long v34(long name, long category, long type);
    long v35(long name, long type, long initArg);
    long v36(long name, long category, long unused, long configId, long type, long initArg);
    dword v37(dword handle);
    long v38();
    void *v39(dword entityIndex);
    dword v40(dword handle);
    long v41(long serviceId);
    long v42(long name, long mode);
    long v43();
    long v44(long id, long down);
    void __cdecl v45(long message, long destination, long source, char *fmt, ...);
    long __cdecl v46(long message, long destination, long source, char *fmt, ...);
    void *__cdecl v47(long message, long destination, long source, char *fmt, ...);
    long v48();
    void v49(long mode, long handle, long value);
    long v50();
    long v51(long fileName);
    long v52(long handle);
    long v53(long handle, long shareMode, long paused, long shareLimit);
    void v54(dword, dword flags);
    long v55(long handle);
    long v56(long handle);
    long v57(long handle, long direction);
    long v58(dword handle);
    void *v59(long coreHandle, long interfaceType);
    void *v60(long handle);
    long v61();
    long v62(long add, long handle, long limit);
    void v63(dword limit);
    long v64(long add, long handle, long eventCode, long fieldIndex, long mask);
    long v65(long handle);
    long v66();
    long v67();
    long v68(long desc);
    long v69(dword slot);
    long v70(long slot, long vecA, long vecB);
    long v71(long slot, long desc);
    long v72(long slot, long direction);
    long v73(long index);
    long v74(long slot);
    dword v75(dword slot);
    long v76(long value);
    void v77(long mode, long pos);
    long v78(dword *cursorPos);
    long v79();
    void *v80();
    long v81(long childId, long parentId);
    long v82(long childId);
    long v83(long rootId);
    long v84(long rootId, long field, long value, long mode);
    void *v85(dword rootId, dword *outCount);
    long v86(long childId);
    long v87(char *faceName, long height, long style);
    long v88(long index);
    void v89(long index);
    void v90(long red, long green, long blue);
    void v91(long value);
    dword v92();
    long v93(long text);
    long v94(long x, long y, long text);
};

class IRenderApi
{
public:
    virtual ~IRenderApi();

    virtual void BeginFrame()
    {
    }

    virtual long CreateSprite(RECT *rect)
    {
        return -1;
    }

    virtual long LoadSprite(const char *name)
    {
        return -1;
    }

    virtual void DrawSpriteProjected(dword layer, dword spriteIndex, dword leftFrac, dword topFrac, dword rightFrac,
                                     float flags)
    {
    }

    virtual void DrawSpriteBlend(dword layer, dword destId, dword srcId, dword destRect, dword srcRect, dword flags)
    {
    }

    virtual void DrawSpriteClipped(dword cameraSlot, dword srcId, RECT *rect, dword srcRect, dword flags)
    {
    }

    virtual long GetSpriteRect(long id, RECT *out)
    {
        return -1;
    }

    virtual void ReleaseSprite(dword spriteId)
    {
    }

    virtual void UnlockSprite(dword spriteId, void *data)
    {
    }

    virtual void FillSprite(dword spriteId, dword color)
    {
    }

    virtual byte *LockSprite(dword spriteId)
    {
        return 0;
    }

    virtual void ReleaseSpriteDC(dword spriteId, HDC hdc)
    {
    }

    virtual HDC GetSpriteDC(dword spriteId)
    {
        return 0;
    }

    virtual dword IsScreenFlipped()
    {
        return 1;
    }

    virtual long SaveScreenTga(long id, const char *fileName)
    {
        return -1;
    }

    long m_nLayerIndex;
    long m_nLayerId;
};

class ENGINE_2D_API : public IRenderApi
{
public:
    virtual ~ENGINE_2D_API()
    {
    }

    void BeginFrame();
    long CreateSprite(RECT *rect);
    long LoadSprite(const char *name);
    void DrawSpriteProjected(dword layer, dword spriteIndex, dword leftFrac, dword topFrac, dword rightFrac,
                             float flags);
    void DrawSpriteBlend(dword layer, dword destId, dword srcId, dword destRect, dword srcRect, dword flags);
    void DrawSpriteClipped(dword cameraSlot, dword srcId, RECT *rect, dword srcRect, dword flags);
    long GetSpriteRect(long id, RECT *out);
    void ReleaseSprite(dword spriteId);
    void UnlockSprite(dword spriteId, void *data);
    void FillSprite(dword spriteId, dword color);
    byte *LockSprite(dword spriteId);
    void ReleaseSpriteDC(dword spriteId, HDC hdc);
    HDC GetSpriteDC(dword spriteId);
    dword IsScreenFlipped();
    long SaveScreenTga(long id, const char *fileName);
};

class ICoreApi
{
public:
    virtual ~ICoreApi();

    virtual long LoadTexture(dword fileName, dword outIndex)
    {
        return 0;
    }

    virtual void FreeTexture(dword index)
    {
    }

    virtual long GetTextureInfo(dword index, dword outA, dword outB, dword outC)
    {
        return 0;
    }

    virtual void TextureSlotUnused(dword slot)
    {
    }

    virtual long BindTextureSlot(dword slot, dword textureIndex)
    {
        return 0;
    }

    virtual long LoadTextureResource(dword fileName)
    {
        return -1;
    }

    virtual ENGINE_CONTEXT_SLOT *GetContextSlot(dword index)
    {
        return 0;
    }

    virtual long GetTextureDesc(dword index)
    {
        return 0;
    }

    virtual void SetRenderStateBlock(dword, dword, dword, dword, dword, dword, dword, dword)
    {
    }

    virtual void DrawClippedPolygon(dword textureId, dword verts, dword mode)
    {
    }

    virtual void DrawGridSprite(float x, dword y, float z, float size, dword layer, float alpha, dword columns,
                                dword rows, dword frame)
    {
    }

    virtual void DrawProjectedTriangles(dword verts, dword textureId)
    {
    }

    virtual void DrawMesh(dword mesh)
    {
    }

    virtual void AnimateInstance(dword index)
    {
    }

    virtual void SetGamma(float value)
    {
    }

    virtual dword IsInstanceVisible(dword coreItemId)
    {
        return 0;
    }

    virtual float GetInstanceDistance(dword coreItemId, float)
    {
        return g_f_zero;
    }

    virtual long CheckObjectState(dword, dword, dword)
    {
        return 0;
    }

    virtual float GetBounds(float indexArg, float outAArg, float outBArg)
    {
        return g_f_zero;
    }

    virtual long GetFrameCount(dword index)
    {
        return -1;
    }

    virtual long GetTrack(dword outKeyBase, dword outKeyBase2, dword index, dword subIndex)
    {
        return 0;
    }

    virtual float GetAnimTime(float indexArg)
    {
        return g_f_negOne;
    }

    virtual float ComputeAnimation(dword index, float time)
    {
        return g_f_negOne;
    }

    virtual long GetAnimIndex(dword index)
    {
        return -1;
    }

    virtual long SetAnimIndex(dword index, dword newIndex)
    {
        return -1;
    }

    virtual void RenderCoreItem(dword itemIndex)
    {
    }

    virtual void SetRenderState(dword state, dword value)
    {
    }

    virtual long GetRenderState(dword state, dword outValue)
    {
        return 0;
    }

    virtual void *GetLayerData()
    {
        return 0;
    }

    virtual void ResetLayerLights()
    {
    }

    virtual long QueryCollision(dword origin, dword angles, dword extents, dword outCount, dword flags, dword handles)
    {
        return 0;
    }

    virtual float TraceModel(dword start, dword end, dword objectIdOut, dword groupOut, dword triangleOut,
                             dword normalOut, dword flags, dword idList)
    {
        return g_f_zero;
    }

    virtual void ProjectToScreen(dword, dword world, dword screen)
    {
    }

    virtual void UnprojectFromScreen(dword, dword screen, dword world)
    {
    }

    virtual void ApplyTransform(dword matrix)
    {
    }

    virtual void UpdateCamera(const ENGINE_FLOAT3 *position, const ENGINE_FLOAT3 *angles)
    {
    }

    virtual void UpdateEntityTransform(dword handle)
    {
    }

    virtual long AddLight()
    {
        return -1;
    }

    virtual void RemoveLight(dword slot)
    {
    }

    virtual long GetLight(dword slot)
    {
        return 0;
    }

    virtual void RealizeLightNode(dword entityHandle, dword, dword)
    {
    }

    virtual bool SetGlobalParam(dword index, dword value, dword param)
    {
        return false;
    }

    virtual void SetTextureStageState(dword stage, dword type, dword value)
    {
    }

    virtual void DrawSpriteQuads(dword reserved, dword textureId, dword gridWidth, dword gridHeight, dword count,
                                 dword sprites)
    {
    }

    long m_nLayerIndex;
    long m_nLayerId;
};

class ENGINE_CORE_API : public ICoreApi
{
public:
    virtual ~ENGINE_CORE_API()
    {
    }

    long LoadTexture(dword fileName, dword outIndex);
    void FreeTexture(dword index);
    long GetTextureInfo(dword index, dword outA, dword outB, dword outC);
    void TextureSlotUnused(dword slot);
    long BindTextureSlot(dword slot, dword textureIndex);
    long LoadTextureResource(dword fileName);
    ENGINE_CONTEXT_SLOT *GetContextSlot(dword index);
    long GetTextureDesc(dword index);
    void SetRenderStateBlock(dword, dword, dword, dword, dword, dword, dword, dword);
    void DrawClippedPolygon(dword textureId, dword verts, dword mode);
    void DrawGridSprite(float x, dword y, float z, float size, dword layer, float alpha, dword columns, dword rows,
                        dword frame);
    void DrawProjectedTriangles(dword verts, dword textureId);
    void DrawMesh(dword mesh);
    void AnimateInstance(dword index);
    void SetGamma(float value);
    dword IsInstanceVisible(dword coreItemId);
    float GetInstanceDistance(dword coreItemId, float);
    long CheckObjectState(dword, dword, dword);
    float GetBounds(float indexArg, float outAArg, float outBArg);
    long GetFrameCount(dword index);
    long GetTrack(dword outKeyBase, dword outKeyBase2, dword index, dword subIndex);
    float GetAnimTime(float indexArg);
    float ComputeAnimation(dword index, float time);
    long GetAnimIndex(dword index);
    long SetAnimIndex(dword index, dword newIndex);
    void RenderCoreItem(dword itemIndex);
    void SetRenderState(dword state, dword value);
    long GetRenderState(dword state, dword outValue);
    void *GetLayerData();
    void ResetLayerLights();
    long QueryCollision(dword origin, dword angles, dword extents, dword outCount, dword flags, dword handles);
    float TraceModel(dword start, dword end, dword objectIdOut, dword groupOut, dword triangleOut, dword normalOut,
                     dword flags, dword idList);
    void ProjectToScreen(dword, dword world, dword screen);
    void UnprojectFromScreen(dword, dword screen, dword world);
    void ApplyTransform(dword matrix);
    void UpdateCamera(const ENGINE_FLOAT3 *position, const ENGINE_FLOAT3 *angles);
    void UpdateEntityTransform(dword handle);
    long AddLight();
    void RemoveLight(dword slot);
    long GetLight(dword slot);
    void RealizeLightNode(dword entityHandle, dword, dword);
    bool SetGlobalParam(dword index, dword value, dword param);
    void SetTextureStageState(dword stage, dword type, dword value);
    void DrawSpriteQuads(dword reserved, dword textureId, dword gridWidth, dword gridHeight, dword count,
                         dword sprites);
};

class ISoundApi
{
public:
    virtual ~ISoundApi();

    virtual long PlaySoundByName(const char *name, dword position, dword flags)
    {
        return -1;
    }

    virtual long SetSoundParam(dword id, dword type, dword value)
    {
        return 0;
    }

    virtual void ControlSound(dword id, void *active)
    {
    }

    virtual void PlayMusic(char *name, void *fromStart)
    {
    }

    virtual void SetSoundParams(dword soundParam0, dword soundParam1, dword soundParam2, dword soundParam3,
                                dword soundParam4, dword soundParam5)
    {
    }

    virtual void ControlMusic(dword value)
    {
    }

    virtual float GetMusicProgress(dword name)
    {
        return g_f_negOne;
    }

    virtual void ReleaseSound(dword id)
    {
    }

    virtual void SetMasterVolume(float volume)
    {
    }

    virtual dword IsMusicEnabled()
    {
        return 0;
    }

    virtual dword IsSoundEnabled()
    {
        return 0;
    }

    virtual dword IsSoundPlayingById(dword id)
    {
        return 0;
    }

    virtual dword IsSoundPlaying(char *name)
    {
        return 0;
    }

    long m_nLayerIndex;
    long m_nLayerId;
};

class ENGINE_SOUND_API : public ISoundApi
{
public:
    virtual ~ENGINE_SOUND_API()
    {
    }

    long PlaySoundByName(const char *name, dword position, dword flags);
    long SetSoundParam(dword id, dword type, dword value);
    void ControlSound(dword id, void *active);
    void PlayMusic(char *name, void *fromStart);
    void SetSoundParams(dword soundParam0, dword soundParam1, dword soundParam2, dword soundParam3, dword soundParam4,
                        dword soundParam5);
    void ControlMusic(dword value);
    float GetMusicProgress(dword name);
    void ReleaseSound(dword id);
    void SetMasterVolume(float volume);
    dword IsMusicEnabled();
    dword IsSoundEnabled();
    dword IsSoundPlayingById(dword id);
    dword IsSoundPlaying(char *name);
};

#endif

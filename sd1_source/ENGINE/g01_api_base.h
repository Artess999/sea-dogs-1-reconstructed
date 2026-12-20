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
extern float flt_4312A4;

class IEngineApi
{
public:
    virtual ~IEngineApi();

    virtual long v01(long a, long b)
    {
        return -1;
    }

    virtual long v02(long a)
    {
        return 0;
    }

    virtual void v03(void *a, void *b)
    {
    }

    virtual void v04(dword a)
    {
    }

    virtual long v05(long a, char *name)
    {
        return -1;
    }

    virtual long v06(long a, long b)
    {
        return -1;
    }

    virtual long v07(long a, long b)
    {
        return -1;
    }

    virtual void v08(dword a)
    {
    }

    virtual void v09(void *a)
    {
    }

    virtual void v10(dword a)
    {
    }

    virtual long v11(long a, long b, long c)
    {
        return 0;
    }

    virtual void *v12()
    {
        return 0;
    }

    virtual dword v13(dword a)
    {
        return 0;
    }

    virtual void *v14()
    {
        return 0;
    }

    virtual dword v15(dword a)
    {
        return 0;
    }

    virtual long v16(long a, long b)
    {
        return -1;
    }

    virtual long v17(long a, long b)
    {
        return 0;
    }

    virtual long v18(long a, long b)
    {
        return 0;
    }

    virtual long v19(long a, long b, long c)
    {
        return 0;
    }

    virtual long v20(long a, long b, long c)
    {
        return -1;
    }

    virtual void v21(dword a, dword b, dword c, float d)
    {
    }

    virtual void v22(dword a)
    {
    }

    virtual void v23(dword a, dword b, dword c, dword d, dword e)
    {
    }

    virtual dword v24()
    {
        return 0;
    }

    virtual long v25(long a)
    {
        return -1;
    }

    virtual void v26(dword a)
    {
    }

    virtual void v27(dword a)
    {
    }

    virtual long v28(long a)
    {
        return -1;
    }

    virtual void v29(dword *out)
    {
    }

    virtual void v30(dword a)
    {
    }

    virtual void *v31()
    {
        return 0;
    }

    virtual long v32(long a, long b)
    {
        return 0;
    }

    virtual void v33(float value, float *oldValue)
    {
    }

    virtual long v34(long a, long b, long c)
    {
        return -1;
    }

    virtual long v35(long a, long b, long c)
    {
        return -1;
    }

    virtual long v36(long a, long b, long c, long d, long e, long f)
    {
        return -1;
    }

    virtual dword v37(dword a)
    {
        return 0;
    }

    virtual long v38()
    {
        return -1;
    }

    virtual void *v39(dword a)
    {
        return 0;
    }

    virtual dword v40(dword a)
    {
        return 0;
    }

    virtual long v41(long a)
    {
        return -1;
    }

    virtual long v42(long a, long b)
    {
        return -1;
    }

    virtual long v43()
    {
        return -1;
    }

    virtual long v44(long a, long b)
    {
        return 0;
    }

    virtual void __cdecl v45(long a, long b, long c, char *fmt, ...)
    {
    }

    virtual long __cdecl v46(long a, long b, long c, char *fmt, ...)
    {
        return -1;
    }

    virtual void *__cdecl v47(long a, long b, long c, char *fmt, ...)
    {
        return 0;
    }

    virtual long v48()
    {
        return -1;
    }

    virtual void v49(long a, long b, long c)
    {
    }

    virtual long v50()
    {
        return -1;
    }

    virtual long v51(long a)
    {
        return -1;
    }

    virtual long v52(long a)
    {
        return 0;
    }

    virtual long v53(long a, long b, long c, long d)
    {
        return 0;
    }

    virtual void v54(dword a, dword b)
    {
    }

    virtual long v55(long a)
    {
        return -1;
    }

    virtual long v56(long a)
    {
        return -1;
    }

    virtual long v57(long a, long b)
    {
        return 0;
    }

    virtual long v58(dword a)
    {
        return 0;
    }

    virtual void *v59(long a, long b)
    {
        return 0;
    }

    virtual void *v60(long a)
    {
        return 0;
    }

    virtual long v61()
    {
        return -1;
    }

    virtual long v62(long a, long b, long c)
    {
        return 0;
    }

    virtual void v63(dword a)
    {
    }

    virtual long v64(long a, long b, long c, long d, long e)
    {
        return 0;
    }

    virtual long v65(long a)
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

    virtual long v68(long a)
    {
        return -1;
    }

    virtual long v69(dword a)
    {
        return 0;
    }

    virtual long v70(long a, long b, long c)
    {
        return 0;
    }

    virtual long v71(long a, long b)
    {
        return 0;
    }

    virtual long v72(long a, long b)
    {
        return 0;
    }

    virtual long v73(long a)
    {
        return -1;
    }

    virtual long v74(long a)
    {
        return -1;
    }

    virtual dword v75(dword a)
    {
        return 0;
    }

    virtual long v76(long a)
    {
        return 0;
    }

    virtual void v77(long a, long b)
    {
    }

    virtual long v78(dword *out)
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

    virtual long v81(long a, long b)
    {
        return 0;
    }

    virtual long v82(long a)
    {
        return 0;
    }

    virtual long v83(long a)
    {
        return 0;
    }

    virtual long v84(long a, long b, long c, long d)
    {
        return 0;
    }

    virtual void *v85(dword a, dword *out)
    {
        return 0;
    }

    virtual long v86(long a)
    {
        return -1;
    }

    virtual long v87(char *name, long height, long style)
    {
        return -1;
    }

    virtual long v88(long a)
    {
        return -1;
    }

    virtual void v89(long a)
    {
    }

    virtual void v90(long a, long b, long c)
    {
    }

    virtual void v91(long a)
    {
    }

    virtual dword v92()
    {
        return 0;
    }

    virtual long v93(long a)
    {
        return 0;
    }

    virtual long v94(long a, long b, long c)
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

    long v01(long a, long b);
    long v02(long a);
    void v03(void *a, void *b);
    void v04(dword a);
    long v05(long a, char *name);
    long v06(long a, long b);
    long v07(long a, long b);
    void v08(dword a);
    void v09(void *a);
    void v10(dword a);
    long v11(long a, long b, long c);
    void *v12();
    dword v13(dword a);
    void *v14();
    dword v15(dword a);
    long v16(long a, long b);
    long v17(long a, long b);
    long v18(long a, long b);
    long v19(long a, long b, long c);
    long v20(long a, long b, long c);
    void v21(dword a, dword b, dword c, float d);
    void v22(dword a);
    void v23(dword a, dword b, dword c, dword d, dword e);
    dword v24();
    long v25(long a);
    void v26(dword a);
    void v27(dword a);
    long v28(long a);
    void v29(dword *out);
    void v30(dword a);
    void *v31();
    long v32(long a, long b);
    void v33(float value, float *oldValue);
    long v34(long a, long b, long c);
    long v35(long a, long b, long c);
    long v36(long a, long b, long c, long d, long e, long f);
    dword v37(dword a);
    long v38();
    void *v39(dword a);
    dword v40(dword a);
    long v41(long a);
    long v42(long a, long b);
    long v43();
    long v44(long a, long b);
    void __cdecl v45(long a, long b, long c, char *fmt, ...);
    long __cdecl v46(long a, long b, long c, char *fmt, ...);
    void *__cdecl v47(long a, long b, long c, char *fmt, ...);
    long v48();
    void v49(long a, long b, long c);
    long v50();
    long v51(long a);
    long v52(long a);
    long v53(long a, long b, long c, long d);
    void v54(dword a, dword b);
    long v55(long a);
    long v56(long a);
    long v57(long a, long b);
    long v58(dword a);
    void *v59(long a, long b);
    void *v60(long a);
    long v61();
    long v62(long a, long b, long c);
    void v63(dword a);
    long v64(long a, long b, long c, long d, long e);
    long v65(long a);
    long v66();
    long v67();
    long v68(long a);
    long v69(dword a);
    long v70(long a, long b, long c);
    long v71(long a, long b);
    long v72(long a, long b);
    long v73(long a);
    long v74(long a);
    dword v75(dword a);
    long v76(long a);
    void v77(long a, long b);
    long v78(dword *out);
    long v79();
    void *v80();
    long v81(long a, long b);
    long v82(long a);
    long v83(long a);
    long v84(long a, long b, long c, long d);
    void *v85(dword a, dword *out);
    long v86(long a);
    long v87(char *name, long height, long style);
    long v88(long a);
    void v89(long a);
    void v90(long a, long b, long c);
    void v91(long a);
    dword v92();
    long v93(long a);
    long v94(long a, long b, long c);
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

    virtual void DrawImage(dword a0, dword a1, dword a2, dword a3, dword a4, float a5)
    {
    }

    virtual void FillRect(dword a0, dword a1, dword a2, dword a3, dword a4, dword a5)
    {
    }

    virtual void DrawSprite(dword a, dword b, RECT *rc, dword d, dword e)
    {
    }

    virtual long GetSpriteRect(long id, RECT *out)
    {
        return -1;
    }

    virtual void SetException(void *exception)
    {
    }

    virtual void UnlockSurface(dword a, void *b)
    {
    }

    virtual void LockSurfaceRect(dword a, dword b)
    {
    }

    virtual byte *LockSurface(dword a)
    {
        return 0;
    }

    virtual void DrawLine(dword a, dword b)
    {
    }

    virtual dword SetClip(dword a)
    {
        return 0;
    }

    virtual dword GetFrame()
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
    void DrawImage(dword a0, dword a1, dword a2, dword a3, dword a4, float a5);
    void FillRect(dword a0, dword a1, dword a2, dword a3, dword a4, dword a5);
    void DrawSprite(dword a, dword b, RECT *rc, dword d, dword e);
    long GetSpriteRect(long id, RECT *out);
    void SetException(void *exception);
    void UnlockSurface(dword a, void *b);
    void LockSurfaceRect(dword a, dword b);
    byte *LockSurface(dword a);
    void DrawLine(dword a, dword b);
    dword SetClip(dword a);
    dword GetFrame();
    long SaveScreenTga(long id, const char *fileName);
};

class ICoreApi
{
public:
    virtual ~ICoreApi();

    virtual long Is40B650(dword a, dword b)
    {
        return 0;
    }

    virtual void Call40B820(dword a)
    {
    }

    virtual long Call40B850(dword a, dword b, dword c, dword d)
    {
        return 0;
    }

    virtual void Call40B8A0(dword a)
    {
    }

    virtual long Is40B8B0(dword a, dword b)
    {
        return 0;
    }

    virtual long Find424E90(dword a)
    {
        return -1;
    }

    virtual ENGINE_CONTEXT_SLOT *GetContextSlot(dword index)
    {
        return 0;
    }

    virtual long Call426220(dword a)
    {
        return 0;
    }

    virtual void RenderState8(dword a, dword b, dword c, dword d, dword e, dword f, dword g, dword h)
    {
    }

    virtual void DrawSprite3D(dword a, dword b, dword c)
    {
    }

    virtual void DrawGeneral9(float a0, dword a1, float a2, float a3, dword a4, float a5, dword a6, dword a7, dword a8)
    {
    }

    virtual void Call41D160(dword a, dword b)
    {
    }

    virtual void Call41D5A0(dword a)
    {
    }

    virtual void RemoveLayerObjects(dword a)
    {
    }

    virtual void SetGamma(float value)
    {
    }

    virtual dword CacheCall16(dword a)
    {
        return 0;
    }

    virtual float CacheCall17(dword a, float b)
    {
        return g_f_zero;
    }

    virtual long Check18(dword a, dword b, dword c)
    {
        return 0;
    }

    virtual float CacheCall19(float a, float b, float c)
    {
        return g_f_zero;
    }

    virtual long CacheCall20(dword a)
    {
        return -1;
    }

    virtual long CacheCall21(dword a, dword b, dword c, dword d)
    {
        return 0;
    }

    virtual float CacheCall22(float a)
    {
        return flt_4312A4;
    }

    virtual float CacheCall23(dword a, float b)
    {
        return flt_4312A4;
    }

    virtual long CacheCall24(dword a)
    {
        return -1;
    }

    virtual long CacheCall25(dword a, dword b)
    {
        return -1;
    }

    virtual void ServerCall26(dword a)
    {
    }

    virtual void Call40C030(dword a, dword b)
    {
    }

    virtual long Call40C050(dword a, dword b)
    {
        return 0;
    }

    virtual void *GetLayerData29()
    {
        return 0;
    }

    virtual void ReleaseModels30()
    {
    }

    virtual long CacheCall31(dword a, dword b, dword c, dword d, dword e, dword f)
    {
        return 0;
    }

    virtual float CacheCall32(dword a, dword b, dword c, dword d, dword e, dword f, dword g, dword h)
    {
        return g_f_zero;
    }

    virtual void Call40C070(dword a, dword b, dword c)
    {
    }

    virtual void Call40C110(dword a, dword b, dword c)
    {
    }

    virtual void Call41DF50(dword a)
    {
    }

    virtual void TransformVector2(const ENGINE_FLOAT3 *a, const ENGINE_FLOAT3 *b)
    {
    }

    virtual void LayerCall37(dword a)
    {
    }

    virtual long ModelCall38()
    {
        return -1;
    }

    virtual void ModelCall39(dword a)
    {
    }

    virtual long ModelCall40(dword a)
    {
        return 0;
    }

    virtual void ModelCall41(dword a, dword b, dword c)
    {
    }

    virtual bool Call40C2A0(dword a, dword b, dword c)
    {
        return false;
    }

    virtual void Call40C2C0(dword a, dword b, dword c)
    {
    }

    virtual void Call40C2F0(dword a, dword b, dword c, dword d, dword e, dword f)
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

    long Is40B650(dword a, dword b);
    void Call40B820(dword a);
    long Call40B850(dword a, dword b, dword c, dword d);
    void Call40B8A0(dword a);
    long Is40B8B0(dword a, dword b);
    long Find424E90(dword a);
    ENGINE_CONTEXT_SLOT *GetContextSlot(dword index);
    long Call426220(dword a);
    void RenderState8(dword a, dword b, dword c, dword d, dword e, dword f, dword g, dword h);
    void DrawSprite3D(dword a, dword b, dword c);
    void DrawGeneral9(float a0, dword a1, float a2, float a3, dword a4, float a5, dword a6, dword a7, dword a8);
    void Call41D160(dword a, dword b);
    void Call41D5A0(dword a);
    void RemoveLayerObjects(dword a);
    void SetGamma(float value);
    dword CacheCall16(dword a);
    float CacheCall17(dword a, float b);
    long Check18(dword a, dword b, dword c);
    float CacheCall19(float a, float b, float c);
    long CacheCall20(dword a);
    long CacheCall21(dword a, dword b, dword c, dword d);
    float CacheCall22(float a);
    float CacheCall23(dword a, float b);
    long CacheCall24(dword a);
    long CacheCall25(dword a, dword b);
    void ServerCall26(dword a);
    void Call40C030(dword a, dword b);
    long Call40C050(dword a, dword b);
    void *GetLayerData29();
    void ReleaseModels30();
    long CacheCall31(dword a, dword b, dword c, dword d, dword e, dword f);
    float CacheCall32(dword a, dword b, dword c, dword d, dword e, dword f, dword g, dword h);
    void Call40C070(dword a, dword b, dword c);
    void Call40C110(dword a, dword b, dword c);
    void Call41DF50(dword a);
    void TransformVector2(const ENGINE_FLOAT3 *a, const ENGINE_FLOAT3 *b);
    void LayerCall37(dword a);
    long ModelCall38();
    void ModelCall39(dword a);
    long ModelCall40(dword a);
    void ModelCall41(dword a, dword b, dword c);
    bool Call40C2A0(dword a, dword b, dword c);
    void Call40C2C0(dword a, dword b, dword c);
    void Call40C2F0(dword a, dword b, dword c, dword d, dword e, dword f);
};

class ISoundApi
{
public:
    virtual ~ISoundApi();

    virtual long PlaySound(char *name, dword a, dword b)
    {
        return -1;
    }

    virtual long SoundMethod2(dword a, dword b, dword c)
    {
        return 0;
    }

    virtual void SoundMethod3(dword a, void *b)
    {
    }

    virtual void LoadMusic(char *name, void *flag)
    {
    }

    virtual void SetSoundParams(dword a, dword b, dword c, dword d, dword e, dword f)
    {
    }

    virtual void SoundMethod6(dword a)
    {
    }

    virtual float GetSoundFloat7(dword a)
    {
        return flt_4312A4;
    }

    virtual void SoundMethod8(dword a)
    {
    }

    virtual void SoundMethod9(float a)
    {
    }

    virtual dword IsSoundFlag10()
    {
        return 0;
    }

    virtual dword IsSoundFlag11()
    {
        return 0;
    }

    virtual dword SoundMethod12(dword a)
    {
        return 0;
    }

    virtual dword SoundMethod13(char *name)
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

    long PlaySound(char *name, dword a, dword b);
    long SoundMethod2(dword a, dword b, dword c);
    void SoundMethod3(dword a, void *b);
    void LoadMusic(char *name, void *flag);
    void SetSoundParams(dword a, dword b, dword c, dword d, dword e, dword f);
    void SoundMethod6(dword a);
    float GetSoundFloat7(dword a);
    void SoundMethod8(dword a);
    void SoundMethod9(float a);
    dword IsSoundFlag10();
    dword IsSoundFlag11();
    dword SoundMethod12(dword a);
    dword SoundMethod13(char *name);
};

#endif

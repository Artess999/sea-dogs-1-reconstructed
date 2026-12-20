#include <windows.h>
#include "vec3.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fstream.h>
#include "CINEMA.h"

static int g_1000D040 = -1;
static int g_1000D044 = 1000;
static char g_l_048[] = "l";
static char g_l_04c[] = "l";
static char g_l_050[] = "l";
static char g_shader_054[] = "shader";
static char g_lll_05c[] = "lll";
static char g_l_060[] = "l";
static char g_shader_064[] = "shader";
static char g_lll_06c[] = "lll";
static char g_desc_070[] = "Resource\\Desc\\";
static char g_ani_080[] = ".ani";
static char g_desc_088[] = "Resource\\Desc\\";
static char g_ani_098[] = ".ani";
static char g_desc_0a0[] = "Resource\\Desc\\";
static char g_ani_0b0[] = ".ani";
static char g_desc_0b8[] = "Resource\\Desc\\";
static char g_ani_0c8[] = ".ani";
static char g_shader_0d0[] = "shader";
static char g_lll_0d8[] = "lll";
static char g_model_0dc[] = "model";
static char g_alpha_0e4[] = "alphablender";
static char g_sky_0f4[] = "sky";
static char g_cinema_0f8[] = "cinemasun";
static char g_sea_104[] = "sea";
static char g_coord_108[] = "coordinator";
static char g_bino_114[] = "binokular";
static char g_shader_120[] = "shader";
static char g_alpha_128[] = "alphablender";
static char g_fireplace_138[] = "FirePlace2";
static char g_ffffff_144[] = "ffffff";
static char g_ffl_14c[] = "ffl";
static char g_coord_150[] = "coordinator";
static char g_coord_15c[] = "coordinator";
static char g_sky_168[] = "sky";
static char g_sky_16c[] = "sky";
static char g_cinema_170[] = "cinemasun";
static char g_cinema_17c[] = "cinemasun";
static char g_coord_188[] = "coordinator";
static char g_coord_194[] = "coordinator";
static char g_cinema_1a0[] = "cinemasun";
static char g_cinema_1ac[] = "cinemasun";
static char g_sea_1b8[] = "sea";
static char g_sea_1bc[] = "sea";
static char g_sky_1c0[] = "sky";
static char g_sky_1c4[] = "sky";
static char g_shader_1c8[] = "shader";
static char g_lll_1d0[] = "lll";
static char g_bino_1d4[] = "binokular";
static char g_shader_1e0[] = "shader";
static char g_lll_1e8[] = "lll";
static char g_shader_1ec[] = "shader";
static char g_lll_1f4[] = "lll";
static char g_flag_1f8[] = "flag";
static char g_bw_200[] = "bw";
static char g_b_204[] = "b";
static char g_coord_208[] = "coordinator";
static char g_coord_214[] = "coordinator";
static char g_bf_220[] = "bf";
static char g_linker_224[] = "Linker";
static char g_llfff_22c[] = "llfff";
static char g_fakels_234[] = "Fakels_Group";
static char g_fire1_244[] = "fire1.tga";
static char g_fire1_250[] = "fire1.tga";
static char g_lml_25c[] = "lml";
static char g_fmt_260[] = "ss_ff_fff_l_f";
static char g_firecandle_270[] = "Fire_Candle2";
static char g_fffl_280[] = "fffl";
static char g_fakels_288[] = "Fakels_Group";
static char g_fire1_298[] = "fire1.tga";
static char g_fire1_2a4[] = "fire1.tga";
static char g_fkl_2b0[] = "fkl";
static char g_fmt_2b4[] = "ss_ff_fff_l_f";
static char g_fakels_2c4[] = "Fakels_Group";
static char g_fmt_2d4[] = "ss_ff_fff_l_f";
static char g_coord_2e4[] = "coordinator";
static char g_coord_2f0[] = "coordinator";
static char g_cinema_2fc[] = "cinemasun";
static char g_cinema_308[] = "cinemasun";
static char g_s_314[] = "s";
static char g_cinema_318[] = "cinemasun";
static char g_s_324[] = "s";
static char g_coord_328[] = "coordinator";
static char g_coord_334[] = "coordinator";
static char g_cinema_340[] = "cinemasun";
static char g_cinema_34c[] = "cinemasun";
static char g_ffl_358[] = "ffl";
static char g_cinema_35c[] = "cinemasun";
static char g_f_368[] = "f";
static char g_f_36c[] = "f";
static char g_blood_370[] = "blood";
static char g_canclouds_378[] = "canclouds";
static char g_ffffff_384[] = "ffffff";
static char g_explosion_38c[] = "explosion_x";
static char g_s_398[] = "s";
static char g_model_39c[] = "model";
static char g_alpha_3a4[] = "alphablender";
static char g_l_3b4[] = "l";
static char g_alpha_3b8[] = "alphablender";
static char g_l_3c8[] = "l";

static dword g_bss_DFFC;
static dword g_bss_E000;
static dword g_bss_E004;

// ---------------------------------------------------------------------------
// CINEMA

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    (void)name;
    return new CINEMA;
}

CINEMA::~CINEMA()
{
    for (int i = 0; i < m_frameCount; ++i)
    {
        if (m_frames[i])
            delete m_frames[i];
    }

    if (m_1D0)
        m_service3->v08((dword)-1);

    if (m_data)
        operator delete(m_data);

    VAPI *view = m_api->v60((dword)-1);
    if (m_firstId >= 0)
        view->v52((dword)m_firstId);

    for (int j = 0; j < m_frameCount; ++j)
    {
        if (m_ids[j] >= 0)
            view->v52((dword)m_ids[j]);
    }

    view->v46(3021, 5, 0, g_l_04c, 0);
}

dword CINEMA::Init(void *api)
{
    m_api = (VAPI *)api;
    m_service2 = (CINEMA_SERVICE *)m_api->v59(m_api->v50(), 2);
    m_service3 = (CINEMA_SERVICE *)m_api->v59(m_api->v50(), 3);

    memset(m_frames, 0, 0x80);
    m_frameCount = 0;
    m_data = 0;
    m_128 = -1;
    m_124 = -1;
    m_cursor = 0;
    m_recordCount = 0;
    m_recordIndex = 0;
    m_firstId = -1;
    m_1B8 = 0;
    m_currentFrame = 0;
    m_120 = 0;
    m_1C0 = 0;
    m_state = 0;
    m_1C8 = 0;
    m_1CC = 0;
    m_1D4 = 0;
    m_1D0 = 0;

    for (int i = 0; i < 32; ++i)
        m_ids[i] = -1;

    int count = (int)m_api->v67();
    if (count > 0)
    {
        for (int j = 0; j < count; ++j)
            m_api->v69(j);
    }

    VAPI *view = m_api->v60((dword)-1);
    view->v46(3021, 5, 0, g_l_048, 1);
    return 1;
}

dword CINEMA::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

dword CINEMA::f5(dword a, dword b, dword c)
{
    (void)c;
    if (a != 0x100)
    {
        if (a == 0x201)
            StartEffect(2);
    }
    else if (b == 0x1B)
    {
        StartEffect(2);
    }
    return 1;
}

dword CINEMA::ProcessMessage(MESSAGE *message)
{
    MESSAGE_HEAD head = message->head;
    if (head.type == 0x0E)
    {
        int count = (int)message->reserved;
        if (count > 0 && count < 0x80)
        {
            char buffer[0x80];
            memcpy(buffer, &message->argument, count);
            Load(buffer);
            m_service2->v15(0.1f);
        }
    }
    return 1;
}

// 0x10001910
void CINEMA::Load(const char *name)
{
    VAPI *view = m_api->v60((dword)-1);
    view->v53(m_api->v50(), 0, 1, 0);

    char Str[256];
    memset(Str, 0, sizeof(Str));
    strcpy(Str, g_desc_070);
    strcat(Str, name);
    if (!strrchr(Str, '.'))
        strcat(Str, ".ani");

    ifstream f(Str, 0xA0, filebuf::openprot);
    if (!f)
        return;

    CINEMA_HEADER header;
    f.read((char *)&header, sizeof(header));

    if (header.trackCount > 0)
    {
        f.close();
        CreateFrameA(Str);
        m_state = 2;
    }
    else
    {
        dword size = header.dataEnd - f.tellg();
        m_data = (CINEMA_RECORD *)operator new(size);
        memset(m_data, 0, size);
        f.read((char *)m_data, size);
        m_cursor = m_data;
        m_128 = 0;
        m_124 = 0;
        m_recordIndex = 0;
        m_recordCount = header.recordCount;
        m_state = 1;
        f.close();
    }
}

// 0x100012e0
dword CINEMA::Realize(dword delta)
{
    if (m_state == 0)
        return 1;
    if (m_state == 1)
    {
        if (!Seek(m_1CC))
            return 1;
        m_state++;
        if (g_1000D044 < 0)
            g_1000D044 = 1000;

        VAPI *view = m_api->v60((dword)-1);
        for (int i = m_currentFrame; i < m_frameCount; ++i)
        {
            CINEMA_FRAME *frame = m_frames[i];
            if (frame)
                frame->m_state = 1;
            if (i == 0)
                view->v53(m_api->v50(), 0, 0, 0);
            else
                view->v53((dword)m_ids[i], 0, 0, 0);
        }
    }

    if (g_1000D044 > 0 && !m_1D4)
    {
        g_1000D044 -= delta;
        return 1;
    }

    if (m_1D4 == 1)
    {
        m_1D4 = 2;
        g_1000D044 = 900;
    }

    if (m_1D4)
        g_1000D044 -= delta;

    if (m_state == 2)
    {
        m_state = 3;
        VAPI *view = m_api->v60((dword)-1);
        for (int i = m_currentFrame; i < m_frameCount; ++i)
        {
            CINEMA_FRAME *frame = m_frames[i];
            if (frame)
                frame->m_state = 1;
            if (i == 0)
                view->v53(m_api->v50(), 0, 0, 0);
            else if (i == m_currentFrame)
                view->v53((dword)m_ids[i], 0, 0, 0);
            else
                view->v53((dword)m_ids[i], 1, 1, 0);
        }
    }

    if (!m_1C0)
    {
        m_120 += delta;
        CINEMA_FRAME *frame = m_frames[m_currentFrame];
        int result = 0;
        if (frame)
            result = frame->Realize(delta);
        int oldFrame = m_currentFrame;
        if (result)
        {
            if (result > 0)
                Dispatch(result, 0);
            if (m_currentFrame != oldFrame)
                m_frames[m_currentFrame]->Realize(delta);
            if (result < 0)
            {
                m_1CC = -result;
                Next(-result);
                return 1;
            }
        }
        if (m_frames[m_currentFrame]->m_done || (m_1D4 && g_1000D044 < 0))
        {
            StartEffect(1);
        }
    }
    return 1;
}

// 0x10001670
void CINEMA::StartEffect(int mode)
{
    VAPI *api;

    // Forward cleanup exit: both state-1 and low-ratio paths restore the view.
    if (mode == 1)
        goto finish;

    while (true)
    {
        int cur = m_currentFrame;
        float ratio = 0.0f;
        api = (cur == 0) ? m_api : m_frames[cur]->m_api;

        if (mode == 2)
        {
            if (m_1D4)
                return;
            m_1D4 = 1;
            CINEMA_FRAME *frame = m_frames[cur];
            if (!frame)
                return;
            if (!frame->GetRatio(&ratio))
                break;
            if (ratio < 0.1f)
                goto finish;
            if (ratio <= 0.9f)
            {
                int timeout = (int)(1000.0f / ratio);
                dword shaderId = api->v42(g_shader_054, 0);
                api->v46(0x0D, shaderId, 0, g_lll_05c, -1, 1, timeout);
                api->v46(16454, shaderId, 0, g_l_060, timeout - 1000);
                return;
            }
            mode = 4;
            continue;
        }
        if (mode != 4)
            return;
        break;
    }

    {
        dword shaderId = api->v35(g_shader_064, 0x200, 0);
        api->v46(0x0D, shaderId, 0, g_lll_06c, -1, 1, 1000);
        return;
    }

finish:
    VAPI *view = m_api->v60((dword)-1);
    m_api->v69((dword)m_frames[m_currentFrame]->m_view);
    m_frames[m_currentFrame]->m_view = -1;
    view->v46(3021, 5, 0, g_l_050, 0);
    view->v45(3025, 5, 0, &g_bss_DFFC);
    m_api->v45(0x0C, 0, m_04, 0);
}

// 0x10001af0
dword CINEMA::Seek(int time)
{
    if (m_128 < 0)
        return 1;
    if (!m_cursor)
        return 1;
    CINEMA_RECORD *p = m_cursor;
    CINEMA_RECORD rec = *p;
    if (rec.time > time)
    {
        m_128 = rec.time;
        return 1;
    }
    m_cursor = m_cursor->AfterHeader();
    if ((int)rec.size > 0)
    {
        Dispatch(rec.type, m_cursor->Bytes());
        m_cursor = m_cursor->Advance(rec.size);
    }
    else
    {
        Dispatch(rec.type, 0);
    }
    m_recordIndex++;
    if (m_recordIndex >= m_recordCount)
    {
        m_128 = -1;
        return 1;
    }
    m_128 = m_cursor->time;
    return 0;
}

// 0x10001860
dword CINEMA::Next(int time)
{
    if (m_128 < 0)
        return 0;
    if (time < m_128)
        return 0;
    CINEMA_RECORD rec = *m_cursor;
    m_cursor = m_cursor->AfterHeader();
    if ((int)rec.size > 0)
    {
        Dispatch(rec.type, m_cursor->Bytes());
        m_cursor = m_cursor->Advance(rec.size);
    }
    else
    {
        Dispatch(rec.type, 0);
    }
    m_recordIndex++;
    if (m_recordIndex >= m_recordCount)
    {
        m_128 = -1;
        return 1;
    }
    m_128 = m_cursor->time;
    return 1;
}

// 0x10001bb0
struct CINEMA_DISPATCH_LOCALS
{
    long size[2];
    CINEMA_VIEW view;
    char Str[256];
};

void CINEMA::Dispatch(dword a2, const void *a3)
{
    CINEMA_DISPATCH_LOCALS local;

    switch (a2)
    {
        case 0:
            if (!a3)
                break;
            memset(local.Str, 0, sizeof(local.Str));
            strcpy(local.Str, g_desc_088);
            strcat(local.Str, (const char *)a3);
            if (!strrchr(local.Str, '.'))
                strcat(local.Str, ".ani");
            CreateFrameA(local.Str);
            break;

        case 8:
            if (!a3)
                break;
            memset(local.Str, 0, sizeof(local.Str));
            strcpy(local.Str, g_desc_0a0);
            strcat(local.Str, (const char *)a3);
            if (!strrchr(local.Str, '.'))
                strcat(local.Str, ".ani");
            CreateFrameB(local.Str);
            break;

        case 19:
            if (!a3)
                break;
            memset(local.Str, 0, sizeof(local.Str));
            strcpy(local.Str, g_desc_0b8);
            strcat(local.Str, (const char *)a3);
            if (!strrchr(local.Str, '.'))
                strcat(local.Str, ".ani");
            CreateFrameC(local.Str);
            break;

        case 9:
        {
            const CINEMA_INT_PAYLOAD *mode = (const CINEMA_INT_PAYLOAD *)a3;
            switch (mode->value)
            {
                case 0:
                {
                    m_1B8 = 10;
                    m_api->v29(local.size);
                    VAPI *ev = m_api->v60((dword)-1);
                    local.view.mode = 1;
                    if (m_currentFrame == 0)
                    {
                        CINEMA_FRAME *frame = m_frames[1];
                        frame->m_rect.left = local.size[0];
                        frame->m_rect.right = local.size[0] * 2;
                        local.view.rect = frame->m_rect;
                        m_viewObj->v71((dword)frame->m_view, &local.view);
                        ev->v53((dword)m_firstId, 0, 0, 0);
                    }
                    else
                    {
                        CINEMA_FRAME *frame = m_frames[0];
                        frame->m_rect.left = local.size[0];
                        frame->m_rect.right = local.size[0] * 2;
                        local.view.rect = frame->m_rect;
                        m_api->v71((dword)frame->m_view, &local.view);
                        ev->v53(m_api->v50(), 0, 0, 0);
                    }
                    break;
                }
                case 1:
                    m_1B8 = 11;
                    break;
                default:
                    break;
            }
            break;
        }

        case 15:
        {
            m_currentFrame = 1;
            VAPI *ev = m_api->v60((dword)-1);
            ev->v53(m_api->v50(), 0, 1, 0);
            ev->v53((dword)m_firstId, 0, 0, 0);
            break;
        }

        case 16:
        {
            m_currentFrame = 0;
            VAPI *ev = m_api->v60((dword)-1);
            ev->v53(m_api->v50(), 0, 0, 0);
            ev->v53((dword)m_firstId, 1, 1, 0);
            break;
        }

        case 17:
        {
            int idx = m_currentFrame + 1;
            if (!m_frames[idx])
                break;
            VAPI *ev = m_api->v60((dword)-1);
            if (m_currentFrame == 0)
                ev->v53(m_api->v50(), 0, 1, 0);
            else
                ev->v53((dword)m_ids[m_currentFrame], 1, 1, 0);
            ev->v53((dword)m_ids[idx], 0, 0, 0);
            g_1000D040 = m_currentFrame;
            m_currentFrame = idx;
            break;
        }

        case 18:
        {
            int idx = m_currentFrame - 1;
            if (idx < 0)
                break;
            if (!m_frames[idx])
                break;
            VAPI *ev = m_api->v60((dword)-1);
            ev->v53((dword)m_ids[m_currentFrame], 1, 1, 0);
            if (idx == 0)
                ev->v53(m_api->v50(), 0, 0, 0);
            else
                ev->v53((dword)m_ids[idx], 0, 0, 0);
            m_currentFrame = idx;
            break;
        }

        case 22:
        {
            int idx = m_currentFrame + 2;
            if (!m_frames[idx])
                break;
            VAPI *ev = m_api->v60((dword)-1);
            if (m_currentFrame == 0)
                ev->v53(m_api->v50(), 0, 1, 0);
            else
                ev->v53((dword)m_ids[m_currentFrame], 1, 1, 0);
            ev->v53((dword)m_ids[idx], 0, 0, 0);
            m_currentFrame = idx;
            break;
        }

        case 23:
        {
            VAPI *ev = m_api->v60((dword)-1);
            for (int i = 1; i < m_frameCount; ++i)
            {
                if (m_frames[i])
                    delete m_frames[i];
                m_frames[i] = 0;
                if (m_ids[i] >= 0)
                    ev->v52((dword)m_ids[i]);
                m_ids[i] = -1;
            }
            ev->v53(m_api->v50(), 0, 1, 0);
            m_frameCount = 1;
            m_state = 1;
            m_currentFrame = 1;
            break;
        }

        case 39:
            m_1D0 = 1;
            break;

        default:
            break;
    }
}

// 0x10002310
void CINEMA::CreateFrameA(const char *FileName)
{
    m_frames[0] = new CINEMA_FRAME;
    m_frames[0]->Init(m_api);
    m_frames[0]->OpenFile(FileName);
    m_frames[0]->m_keepFlag = m_1D0;

    long size[2];
    m_api->v29(size);
    int band = 17 * size[1] / 100;
    m_frames[0]->m_rect.left = 0;
    m_frames[0]->m_rect.right = size[0];
    m_frames[0]->m_rect.top = band;
    m_frames[0]->m_rect.bottom = size[1] - band;

    CINEMA_VIEW view;
    view.mode = 5;
    view.rect.top = size[1] - 3;
    view.rect.left = view.rect.top;
    view.rect.bottom = size[1] - 1;
    view.rect.right = view.rect.bottom;
    view.handle = m_frames[0]->m_modelId;
    view.flag = -1;
    m_frames[0]->m_view = m_api->v68(&view);

    VAPI *ev = m_api->v60((dword)-1);
    ev->v53(m_api->v50(), 0, 1, 0);
    m_service2->v30();
    m_frameCount++;
    dword shaderId = m_api->v35(g_shader_0d0, 0x200, 0);
    m_api->v46(0x0D, shaderId, 0, g_lll_0d8, 1, 1, 1000);
}

// 0x100024d0
void CINEMA::CreateFrameB(const char *FileName)
{
    VAPI *ev = m_api->v60((dword)-1);
    dword id = ev->v51(0);
    m_firstId = id;
    m_ids[m_frameCount] = id;
    if ((long)m_firstId < 0)
        return;
    m_viewObj = ev->v60(m_firstId);

    m_frames[1] = new CINEMA_FRAME;
    m_frames[1]->Init(m_viewObj);
    m_frames[1]->m_service3 = m_service3;
    m_frames[1]->OpenFile(FileName);
    m_frames[1]->m_keepFlag = m_1D0;

    long size[2];
    m_api->v29(size);
    int band = 17 * size[1] / 100;
    m_frames[1]->m_rect.left = 0;
    m_frames[1]->m_rect.right = size[0];
    m_frames[1]->m_rect.top = band;
    m_frames[1]->m_rect.bottom = size[1] - band;

    CINEMA_VIEW frameView;
    frameView.mode = 5;
    frameView.rect.top = 10;
    frameView.rect.bottom = 12;
    frameView.rect.left = 50 * m_frameCount + 10;
    frameView.rect.right = frameView.rect.left + 2;
    frameView.handle = m_frames[1]->m_modelId;
    frameView.flag = -1;
    m_frames[1]->m_view = m_viewObj->v68(&frameView);
    ev->v53((dword)m_firstId, 1, 1, 0);
    m_frames[1]->m_service2->v30();
    m_frameCount++;
}

// 0x10002680
void CINEMA::CreateFrameC(const char *FileName)
{
    if (m_frameCount >= 32)
        return;

    VAPI *ev = m_api->v60((dword)-1);
    dword id = ev->v51(0);
    m_ids[m_frameCount] = id;
    if ((long)m_ids[m_frameCount] < 0)
        return;

    VAPI *viewObj = ev->v60(m_ids[m_frameCount]);
    m_frames[m_frameCount] = new CINEMA_FRAME;
    m_frames[m_frameCount]->Init(viewObj);
    m_frames[m_frameCount]->OpenFile(FileName);
    m_frames[m_frameCount]->m_keepFlag = m_1D0;

    long size[2];
    m_api->v29(size);
    int band = 17 * size[1] / 100;
    m_frames[m_frameCount]->m_rect.left = 0;
    m_frames[m_frameCount]->m_rect.right = size[0];
    m_frames[m_frameCount]->m_rect.top = band;
    m_frames[m_frameCount]->m_rect.bottom = size[1] - band;

    CINEMA_VIEW frameView;
    frameView.mode = 5;
    frameView.rect.left = 50 * m_frameCount + 10;
    frameView.rect.top = size[1] - 3;
    frameView.rect.right = frameView.rect.left + 2;
    frameView.rect.bottom = size[1] - 1;
    frameView.handle = m_frames[m_frameCount]->m_modelId;
    frameView.flag = -1;
    m_frames[m_frameCount]->m_view = viewObj->v68(&frameView);
    ev->v53(m_ids[m_frameCount], 1, 1, 0);
    m_frames[m_frameCount]->m_service2->v30();
    m_frameCount++;
}

// ---------------------------------------------------------------------------
// CINEMA_FRAME

CINEMA_FRAME::~CINEMA_FRAME()
{
    if (!m_keepFlag)
        Cleanup();

    long id;
    id = m_api->v42(g_sky_0f4, 0);
    if (id >= 0)
        m_api->v37(id);
    id = m_api->v42(g_cinema_0f8, 0);
    if (id >= 0)
        m_api->v37(id);
    id = m_api->v42(g_sea_104, 0);
    if (id >= 0)
        m_api->v37(id);
    id = m_api->v42(g_coord_108, 0);
    if (id >= 0)
        m_api->v37(id);
    id = m_api->v42(g_bino_114, 0);
    if (id >= 0)
        m_api->v37(id);
    id = m_api->v42(g_shader_120, 0);
    if (id >= 0)
        m_api->v37(id);
    id = m_api->v42(g_alpha_128, 0);
    if (id >= 0)
        m_api->v37(id);

    m_api->v37(m_modelId);
    if (m_view >= 0)
        m_api->v69((dword)m_view);

    if (m_tracks)
        operator delete(m_tracks);
    if (m_records)
        operator delete(m_records);
}

dword CINEMA_FRAME::Init(void *api)
{
    m_api = (VAPI *)api;
    m_service2 = (CINEMA_SERVICE *)m_api->v59(m_api->v50(), 2);
    m_service3 = (CINEMA_SERVICE *)m_api->v59(m_api->v50(), 3);
    m_api->v54(m_api->v50(), 1);

    m_view = -1;
    m_modelId = (dword)-1;
    m_nextTime = -1;
    m_unkD4 = -1;
    m_modelTexB = -1;
    m_modelTexA = -1;
    m_trackCount = 0;
    m_tracks = 0;
    m_records = 0;
    m_time = 0;
    m_state = 0;
    m_done = 0;
    m_flagB0 = 0;
    m_E8 = 0.0f;
    m_offsetY = 0.0f;
    m_F0 = 12.0f;
    m_flicker = 0;
    m_keepFlag = 0;

    m_modelId = m_api->v35(g_model_0dc, 0x200, 0);
    CINEMA_MODEL_OBJ *model = (CINEMA_MODEL_OBJ *)m_api->v40(m_modelId);
    if (model)
    {
        model->m_11C.z = 1.0f;
        model->m_11C.y = 1.0f;
        model->m_11C.x = 1.0f;
    }

    m_api->v35(g_alpha_0e4, 0x200, 0);
    VEC3 a = {5.0f, 5.0f, 5.0f};
    VEC3 b = {0.0f, 0.0f, 0.0f};
    m_service3->v05(a, b);
    return 1;
}

// 0x10002bb0
void CINEMA_FRAME::OpenFile(const char *FileName)
{
    ifstream f(FileName, 0xA0, filebuf::openprot);
    if (!f)
        return;

    CINEMA_HEADER h;
    f.read((char *)&h, 16);

    if (h.unk_00 == 0x10)
    {
        m_trackCount = h.trackCount;
        m_tracks = new CINEMA_TRACK_FRAME[m_trackCount];
        memset(m_tracks, 0, m_trackCount * sizeof(CINEMA_TRACK_FRAME));
        if (!m_tracks)
            m_trackCount = 0;
    }
    else
    {
        h.dataEnd = 0;
        h.trackCount = 0;
        f.seekg(h.unk_00);
    }

    long pos = f.tellg();
    dword size = h.dataEnd - pos;
    byte *data = (byte *)operator new(size);
    memset(data, 0, size);
    f.read((char *)data, size);
    ParseRecords(data, h.recordCount);
    operator delete(data);

    if (m_trackCount > 0)
    {
        f.seekg(h.dataEnd);
        f.read((char *)m_tracks, m_trackCount * sizeof(CINEMA_TRACK_FRAME));
    }

    CINEMA_MODEL_OBJ *model = (CINEMA_MODEL_OBJ *)m_api->v40(m_modelId);
    if (model)
    {
        model->x = m_tracks[0].x;
        model->y = m_tracks[0].y;
        model->z = m_tracks[0].z;
        model->m_14C = m_tracks[0].rotX;
        model->m_150 = m_tracks[0].rotY;
        model->m_154 = m_tracks[0].rotZ;
    }
    f.close();
}

// 0x10002d90
void CINEMA_FRAME::ParseRecords(void *data, int count)
{
    CINEMA_RECORD *rec;
    CINEMA_RECORD *src;
    CINEMA_RECORD *dst;
    byte *payload;
    int total = 0;

    m_recordCount = count;
    src = (CINEMA_RECORD *)data;

    for (int i = count; i > 0; --i)
    {
        rec = src;
        src = rec->AfterHeader();
        if (rec->size == 0)
        {
            payload = 0;
        }
        else
        {
            payload = src->Bytes();
            src = src->Advance(rec->size);
        }
        if (rec->time == 0)
        {
            --m_recordCount;
            ApplyEvent(*rec, payload);
        }
        total += sizeof(CINEMA_RECORD);
        if (rec->type == 10 || rec->type == 13)
            total += 4;
        else
            total += rec->size;
    }

    m_records = (CINEMA_RECORD *)operator new(total);
    memset(m_records, 0, total);

    dst = m_records;
    src = (CINEMA_RECORD *)data;
    for (int j = count; j > 0; --j)
    {
        rec = src;
        src = rec->AfterHeader();
        if (rec->size == 0)
        {
            payload = 0;
        }
        else
        {
            payload = src->Bytes();
            src = src->Advance(rec->size);
        }
        if (rec->time != 0)
        {
            if (rec->type == 10 || rec->type == 13)
            {
                dword id = CreateEvent(*rec, payload);
                rec->size = 4;
                CINEMA_EVENT_RECORD *nr = (CINEMA_EVENT_RECORD *)dst;
                nr->record = *rec;
                dst = dst->AfterHeader();
                nr->eventId = id;
                dst = dst->Advance(sizeof(dword));
            }
            else
            {
                CINEMA_RECORD *nr = dst;
                *nr = *rec;
                dst = dst->AfterHeader();
                memcpy(dst->Bytes(), payload, rec->size);
                dst = dst->Advance(rec->size);
            }
        }
    }

    m_recordIndex = 0;
    m_cursor = m_records;
    int first = m_records->time;
    m_nextTime = first;
    m_startTime = first;
}

// 0x10002f50
dword CINEMA_FRAME::CreateEvent(CINEMA_RECORD rec, void *data)
{
    CINEMA_PAYLOAD_36 *p = (CINEMA_PAYLOAD_36 *)data;

    switch (rec.type)
    {
        case 10:
        {
            dword id = m_api->v35(g_fireplace_138, 10, 0);
            m_api->v46(0x0E, id, 0, g_ffffff_144, (double)p->unk_00, (double)p->unk_04, (double)p->unk_08,
                       (double)p->unk_0C, (double)p->unk_10, (double)p->unk_14);
            m_api->v46(0x0D, id, 0, g_ffl_14c, (double)p->unk_18, (double)p->unk_1C, 1000 * (int)p->unk_20);
            CINEMA_MODEL_OBJ *obj = (CINEMA_MODEL_OBJ *)m_api->v40(id);
            if (obj)
                obj->m_18 = 0;
            return id;
        }
        case 13:
            return m_service3->v01(data, 0, p->unk_20 | 2);
        default:
            return (dword)-1;
    }
}

// 0x10003060
dword CINEMA_FRAME::Advance(float *time)
{
    dword result = 0;
    int cur = m_nextTime;
    if (cur < 0)
        return 0;
    if ((int)*time < cur)
        return 0;

    CINEMA_RECORD rec = *m_cursor;
    m_cursor = m_cursor->AfterHeader();

    if (rec.type == 5)
    {
        *time = *time + 1.0f;
        m_time += 66;
    }
    else if ((int)rec.size > 0)
    {
        result = ApplyEvent(rec, m_cursor->Bytes());
        m_cursor = m_cursor->Advance(rec.size);
    }
    else
    {
        result = ApplyEvent(rec, 0);
    }

    m_recordIndex++;
    if (m_recordIndex >= m_recordCount)
        m_nextTime = -1;
    else
        m_nextTime = m_cursor->time;
    return result;
}

// 0x10003150
dword CINEMA_FRAME::ApplyEvent(CINEMA_RECORD rec, void *data)
{
    // Case 25 copies the payload position through a typed snapshot before
    // passing its address to the engine event dispatcher.
    VEC3 srcPos;
    VEC3 pos;
    switch (rec.type)
    {
        case 5:
            m_time += 66;
            break;
        case 0:
            LoadModel(data);
            return 0;
        case 2:
            if ((long)m_api->v42(g_coord_150, 0) < 0)
                m_api->v35(g_coord_15c, 0, 0);
            if ((long)m_api->v42(g_sky_168, 0) < 0)
                m_api->v35(g_sky_16c, 4, 0);
            if ((long)m_api->v42(g_cinema_170, 0) < 0)
                m_api->v35(g_cinema_17c, 5, 0);
            return 0;
        case 3:
        {
            if ((long)m_api->v42(g_coord_188, 0) < 0)
                m_api->v35(g_coord_194, 0, 0);
            long cinId = ((long)m_api->v42(g_cinema_1a0, 0) < 0);
            if (cinId)
                cinId = (long)m_api->v35(g_cinema_1ac, 5, 0);
            if ((long)m_api->v42(g_sea_1b8, 0) < 0)
                m_api->v35(g_sea_1bc, 30, 0);
            if ((long)m_api->v42(g_sky_1c0, 0) < 0)
                m_api->v35(g_sky_1c4, 4, 0);
            m_api->v46(0x0E, (dword)cinId, 0, (char *)&g_bss_E000);
            CINEMA_MODEL_OBJ *obj = (CINEMA_MODEL_OBJ *)m_api->v40((dword)cinId);
            if (obj)
                obj->f4(50, (dword)m_view);
            return 0;
        }
        case 4:
        {
            if (rec.size != 4)
                return 0;
            const CINEMA_INT_PAYLOAD *p = (const CINEMA_INT_PAYLOAD *)data;
            int v = p->value;
            dword shaderId = m_api->v35(g_shader_1c8, 0x200, 0);
            int sign = (v > 0) ? -1 : 1;
            m_api->v46(0x0D, shaderId, 0, g_lll_1d0, sign, 1, 1000 * abs(v));
            return 0;
        }
        case 30:
            m_api->v35(g_bino_1d4, 0x200, 0);
            return 0;
        case 29:
        {
            dword shaderId = m_api->v35(g_shader_1e0, 0x200, 0);
            const CINEMA_SPEED_PAYLOAD *p = (const CINEMA_SPEED_PAYLOAD *)data;
            int v = p->value;
            int sign = (v > 0) ? -1 : 1;
            m_api->v46(0x0D, shaderId, 0, g_lll_1e8, sign, p->unk_04, 1000 * abs(v));
            return 0;
        }
        case 31:
        {
            dword shaderId = m_api->v35(g_shader_1ec, 0x200, 0);
            const CINEMA_SPEED_PAYLOAD *p = (const CINEMA_SPEED_PAYLOAD *)data;
            int v = p->value;
            int sign = (v > 0) ? -1 : 1;
            m_api->v46(0x0D, shaderId, 0, g_lll_1f4, sign, p->unk_04, abs(v));
            return 0;
        }
        case 6:
        {
            CINEMA_EVENT6_PAYLOAD *p = (CINEMA_EVENT6_PAYLOAD *)data;
            dword flagId = m_api->v35(g_flag_1f8, 10, 0);
            CINEMA_MODEL_OBJ *flag = (CINEMA_MODEL_OBJ *)m_api->v40(flagId);
            if (!flag)
                return 0;
            dword w = m_api->v06(2, p->name);
            m_api->v46(0x0D, flagId, 0, g_bw_200, 75, w & 0xFFFF);
            m_api->v46(0x0D, flagId, 0, g_b_204, 79);
            long coordId = (long)m_api->v42(g_coord_214, g_coord_208);
            if (coordId >= 0)
            {
                CINEMA_COORD_OBJ *coord = (CINEMA_COORD_OBJ *)m_api->v40((dword)coordId);
                if (coord)
                    coord->s12(1, p->unk_10.d);
            }
            m_api->v46(0x0D, flagId, 0, g_bf_220, 76, (double)p->unk_10.f);
            if (p->unk_14 < 0)
            {
                flag->x = p->position.x;
                flag->y = p->position.y;
                flag->z = p->position.z;
                flag->m_134 *= 10.0f;
            }
            else
            {
                flag->m_134 *= 30.0f;
                dword linkerId = m_api->v35(g_linker_224, 9, 0);
                m_api->v46(0x0E, linkerId, 0, g_llfff_22c, m_modelIdA, (dword)p->unk_14, (double)p->position.x,
                           (double)p->position.y, (double)p->position.z);
                m_api->v81(flagId, linkerId);
            }
            return 0;
        }
        case 10:
        {
            const CINEMA_ID_PAYLOAD *p = (const CINEMA_ID_PAYLOAD *)data;
            CINEMA_MODEL_OBJ *obj = (CINEMA_MODEL_OBJ *)m_api->v40(p->id);
            if (!obj)
                return 0;
            obj->m_18 = 1;
            return 0;
        }
        case 12:
        {
            if (m_F0 <= 19.0f && m_F0 >= 6.0f)
                return 0;
            dword groupId = m_api->v35(g_fakels_234, 32, 0);
            m_api->v46(0x0E, groupId, 0, g_fmt_260, 3, g_lml_25c, strlen(g_fire1_250), g_fire1_244, 3.0f, 0.01f, 0.9f,
                       0.36f, 0.1f, m_modelTexB, 0.2f);
            dword candleId = m_api->v35(g_firecandle_270, 32, 0);
            m_api->v46(0x0E, candleId, 0, g_fffl_280, 0.0f, 0.0f, 0.0f, m_modelTexB);
            return 0;
        }
        case 11:
        {
            if (m_F0 <= 19.0f && m_F0 >= 6.0f)
                return 0;
            dword groupId = m_api->v35(g_fakels_288, 32, 0);
            m_api->v46(0x0E, groupId, 0, g_fmt_2b4, 3, g_fkl_2b0, strlen(g_fire1_2a4), g_fire1_298, 3.0f, 0.01f, 0.9f,
                       0.36f, 0.1f, m_modelTexA, 0.2f);
            return 0;
        }
        case 27:
        {
            if (m_F0 <= 19.0f && m_F0 >= 6.0f)
                return 0;
            dword groupId = m_api->v35(g_fakels_2c4, 32, 0);
            CINEMA_EVENT27_PAYLOAD *p = (CINEMA_EVENT27_PAYLOAD *)data;
            dword model = p->unk_4C ? m_modelTexA : m_modelTexB;
            m_api->v46(0x0E, groupId, 0, g_fmt_2d4, 3, p->unk_00, strlen(p->unk_04), p->unk_04, (double)p->unk_34,
                       (double)p->unk_38, (double)p->unk_3C, (double)p->unk_40, (double)p->unk_44, model,
                       (double)p->unk_48);
            return 0;
        }
        case 26:
        {
            if ((long)m_api->v42(g_coord_2e4, 0) < 0)
                m_api->v35(g_coord_2f0, 0, 0);
            long id = (long)m_api->v42(g_cinema_2fc, 0);
            if (id < 0)
                id = (long)m_api->v35(g_cinema_308, 5, 0);
            m_api->v46(0x0E, (dword)id, 0, g_s_314, 0x128, (char *)data);
            m_F0 = 0.0f;
            return 0;
        }
        case 33:
        {
            long id = (long)m_api->v42(g_cinema_318, 0);
            m_api->v46(0x0E, (dword)id, 0, g_s_324, 0x44, (char *)data);
            return 0;
        }
        case 7:
        {
            if ((long)m_api->v42(g_coord_328, 0) < 0)
                m_api->v35(g_coord_334, 0, 0);
            long id = (long)m_api->v42(g_cinema_340, 0);
            if (id < 0)
                id = (long)m_api->v35(g_cinema_34c, 5, 0);
            const CINEMA_FLOAT_PAYLOAD *p = (const CINEMA_FLOAT_PAYLOAD *)data;
            float v = p->value;
            m_api->v46(0x0D, (dword)id, 0, g_ffl_358, (double)v, 0.0f, -1);
            m_F0 = v;
            return 0;
        }
        case 32:
        {
            long id = (long)m_api->v42(g_cinema_35c, 0);
            VAPI *ev = m_api->v60((dword)-1);
            if (ev)
            {
                CINEMA_EVENT_OBJ *obj = (CINEMA_EVENT_OBJ *)ev->v46(0xBC5, 5, 0, 0);
                if (obj)
                {
                    unsigned int a = obj->m_E8;
                    int b = obj->m_EC;
                    float t = (float)a * 0.016666668f + b;
                    m_F0 = t;
                    if (id < 0)
                        return 0;
                    m_api->v46(0x0D, (dword)id, 0, g_f_368, (double)t);
                    return 0;
                }
            }
            if (id < 0)
                return 0;
            m_api->v46(0x0D, (dword)id, 0, g_f_36c, 12.0f);
            return 0;
        }
        case 1:
            m_E8 = ((const CINEMA_FLOAT_PAYLOAD *)data)->value;
            return 0;
        case 13:
            if ((int)rec.size == 36)
            {
                const CINEMA_PAYLOAD_36 *p = (const CINEMA_PAYLOAD_36 *)data;
                m_service3->v01(data, 0, p->unk_20);
            }
            else if ((int)rec.size == 4)
            {
                const CINEMA_INT_PAYLOAD *p = (const CINEMA_INT_PAYLOAD *)data;
                int v = p->value;
                if (v < 0)
                    return 0;
                m_service3->v01(0, 0, (dword)(-v));
            }
            return 0;
        case 14:
        {
            const CINEMA_PAYLOAD_36 *p = (const CINEMA_PAYLOAD_36 *)data;
            m_service3->v04(data, p->unk_20);
        }
            return 0;
        case 34:
        {
            dword id = m_api->v35(g_blood_370, 40, 0);
            m_api->v46(0x1000, id, m_modelIdA, (char *)&g_bss_E004);
            return 0;
        }
        case 20:
        {
            const CINEMA_EVENT20_PAYLOAD *p = (const CINEMA_EVENT20_PAYLOAD *)data;
            dword id = m_api->v35(g_canclouds_378, 40, 0);
            m_api->v46(0x0E, id, 0, g_ffffff_384, (double)p->unk_00, (double)p->unk_04, (double)p->unk_08,
                       (double)p->unk_0C, (double)p->unk_10, (double)p->unk_14);
            return 0;
        }
        case 25:
        {
            const VEC3 *src = (const VEC3 *)data;
            srcPos.x = src->x;
            srcPos.y = src->y;
            srcPos.z = src->z;
            pos = srcPos;
            dword id = m_api->v35(g_explosion_38c, 45, 0);
            m_api->v46(0x0E, id, 0, g_s_398, 12, (char *)&pos);
            return 0;
        }
        case 28:
            m_offsetY = ((const CINEMA_FLOAT_PAYLOAD *)data)->value;
            return 0;
        case 35:
            m_done = 1;
            return 0;
        case 36:
            m_service2->v15(((const CINEMA_FLOAT_PAYLOAD *)data)->value);
            return 0;
        case 37:
            m_flicker = 1;
            return 0;
        case 38:
            m_flicker = 0;
            return 0;
        default:
            break;
    }
    return rec.type;
}

// 0x10003e90
void CINEMA_FRAME::LoadModel(void *data)
{
    if (!data)
        return;

    const CINEMA_MODEL_RECORD *recordPtr = (const CINEMA_MODEL_RECORD *)data;
    CINEMA_MODEL_RECORD record = *recordPtr;

    char Filename[256];
    char Ext[256];
    float a, b, c;
    int suffix = 0;
    memset(Filename, 0, sizeof(Filename));
    memset(Ext, 0, sizeof(Ext));
    _splitpath(record.path, 0, 0, Filename, Ext);

    int len = (int)strlen(Filename);
    if (Filename[len - 1] == 'a' && Filename[len - 2] == '_')
        suffix = 1;

    long modelId = (long)m_api->v35(g_model_39c, 3, 0);
    if (modelId < 0)
        return;
    CINEMA_MODEL_OBJ *model = (CINEMA_MODEL_OBJ *)m_api->v40((dword)modelId);
    if (!model)
        return;

    dword flags = model->m_flags;
    if (suffix)
    {
        flags &= ~0x400;
        flags |= 0x802;
    }
    else
    {
        flags |= 0x402;
    }
    model->m_flags = flags;

    dword tex = m_api->v06(1, record.path);
    model->m_handle = tex;
    if (suffix)
    {
        m_modelTexA = tex;
        m_modelIdA = modelId;
    }
    else
    {
        m_modelTexB = tex;
    }

    CINEMA_SERVICE *service = m_service2;
    a = model->m_110.z;
    b = model->m_110.y;
    c = model->m_110.x;
    double d = service->v19(tex, &model->m_11C.x, &model->m_110.x);
    model->m_134 = (float)(d + sqrt(c * c + b * b + a * a)) * 15.0f;
    memset(&model->m_128, 0, sizeof(model->m_128));
    model->x = record.x;
    model->y = record.y;
    model->z = record.z;
    model->m_14C = record.rotX;
    model->m_150 = record.rotY;
    model->m_154 = record.rotZ;

    if (suffix)
    {
        m_service2->v21(&b, &a, m_modelTexA, 109);
        m_service2->v23(m_modelTexA, 0.0f);
        long id = (long)m_api->v42(g_alpha_3a4, 0);
        if (id < 0)
            return;
        CINEMA_EVENT_OBJ *alpha = (CINEMA_EVENT_OBJ *)m_api->v46(0x10001, (dword)id, 0, g_l_3b4, 0);
        alpha->a00(model->m_handle);
        alpha->a07(model->m_matrix);
    }
    else
    {
        long id = (long)m_api->v42(g_alpha_3b8, 0);
        if (id < 0)
            return;
        CINEMA_EVENT_OBJ *alpha = (CINEMA_EVENT_OBJ *)m_api->v46(0x10001, (dword)id, 0, g_l_3c8, 0);
        alpha->a00(model->m_handle);
        alpha->a07(model->m_matrix);
    }
}

// 0x10004260
void CINEMA_FRAME::UpdateModel()
{
    if (!m_tracks)
        return;

    int idx = m_time / 66;
    if (idx >= m_trackCount - 1)
        return;

    int rem = m_time % 66;
    float k = (float)rem * 0.015151516f;
    float v0, v1, v2, v3, v4;

    v0 = Lerp(k, m_tracks[idx].x, m_tracks[idx + 1].x);
    v1 = Lerp(k, m_tracks[idx].y, m_tracks[idx + 1].y);
    v2 = Lerp(k, m_tracks[idx].z, m_tracks[idx + 1].z);
    v3 = LerpAngle(k, m_tracks[idx].rotX, m_tracks[idx + 1].rotX);
    v4 = LerpAngle(k, m_tracks[idx].rotY, m_tracks[idx + 1].rotY);

    CINEMA_MODEL_OBJ *obj = (CINEMA_MODEL_OBJ *)m_api->v40(m_modelId);
    if (!obj)
        return;

    obj->x = v0;
    obj->y = v1 + m_offsetY;
    obj->z = v2;
    obj->m_14C = v3;
    obj->m_150 = v4;
}

// 0x100043c0
int CINEMA_FRAME::GetRatio(float *out)
{
    *out = 0.0f;
    int now = m_time / 66;
    CINEMA_RECORD *rec = m_records;
    if (!rec)
        return 0;
    if (m_recordCount <= 0)
        return 0;

    for (int i = 0; i < m_recordCount; ++i)
    {
        if (rec->time > now)
            return 0;
        if (rec->type == 4)
        {
            int speed = ((const CINEMA_SPEED_PAYLOAD *)rec->Payload())->value;
            int duration = 15 * abs(speed);
            if (rec->time + duration > now)
            {
                *out = (float)(now - rec->time) / (float)duration;
                if (speed > 0)
                    *out = 1.0f - *out;
                return 1;
            }
        }
        else if (rec->type == 29)
        {
            int speed = ((const CINEMA_SPEED_PAYLOAD *)rec->Payload())->value;
            int duration = 15 * abs(speed);
            if (rec->time + duration > now)
            {
                *out = (float)(now - rec->time) / (float)duration;
                if (speed > 0)
                    *out = 1.0f - *out;
                return 1;
            }
        }
        if ((int)rec->size > 0)
            rec = rec->Next();
        else
            rec = rec->AfterHeader();
    }
    return 0;
}

// 0x100044d0
void CINEMA_FRAME::Cleanup()
{
    if (!m_records)
        return;
    if (m_recordCount <= 0)
        return;

    CINEMA_RECORD *p = m_records;
    for (int i = 0; i < m_recordCount; ++i)
    {
        CINEMA_RECORD *rec = p;
        if (rec->type == 13)
            m_service3->v08(((CINEMA_EVENT_RECORD *)rec)->eventId);
        if ((int)rec->size > 0)
            p = rec->Next();
        else
            p = rec->AfterHeader();
    }
}

// 0x10004530
float CINEMA_FRAME::Lerp(float t, float a, float b)
{
    return (b - a) * t + a;
}

// 0x10004550
float CINEMA_FRAME::LerpAngle(float t, float a, float b)
{
    float d = b - a;
    if (d < -3.1415f)
        d = d + 6.283f;
    if (d > 3.1415f)
        d = d - 6.283f;
    return d * t + a;
}

// 0x10004110
dword CINEMA_FRAME::Realize(dword delta)
{
    if (!m_state || m_done)
        return 0;

    if (m_state == 1)
    {
        m_state = 2;
        CINEMA_VIEW view;
        view.mode = 9;
        view.rect = m_rect;
        view.fov = m_E8 * 0.017452778f;
        m_api->v71((dword)m_view, &view);
    }

    m_time += (int)delta;
    float ft = (float)m_time * 0.015151516f;
    dword result = Advance(&ft);
    UpdateModel();

    if ((float)m_trackCount > ft)
    {
        m_service2->v23(m_modelTexA, ft);
    }
    else if (m_nextTime < 0 && !m_flagB0)
    {
        m_done = 1;
    }

    if (m_flicker)
    {
        CINEMA_MODEL_OBJ *obj = (CINEMA_MODEL_OBJ *)m_api->v40(m_modelIdA);
        obj->m_E4 = 100.0f;
    }
    return result;
}

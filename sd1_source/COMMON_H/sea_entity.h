#ifndef _SEA_ENTITY_H_
#define _SEA_ENTITY_H_

#include <windows.h>
#include "d_types.h"
#include "cvector.h"
#include "game_entity.h"

#define SEA_BLOCK_CAPACITY 4096
#define SEA_VERTEX_CAPACITY 4096
#define SEA_ANGLE_COUNT 7
class VAPI;
class SERVICE;

struct SEA_BLOCK
{
    dword m_vertexA;
    dword m_vertexB;
    dword m_vertexC;
    long texture;
};

struct SEA_VERTEX
{
    float x;
    float y;
    float z;
    float m_normalX;
    float m_normalY;
    float m_normalZ;
    float texU;
    float texV;
    dword diffuse;
    dword specular;
};

class SEA : public GAME_ENTITY
{
public:
    virtual ~SEA()
    {
        if (m_pMap)
            delete[] m_pMap;
        delete[] m_pPhaseOffsets;
        delete[] m_pSteps;
        delete[] m_pCounts;
        delete[] m_pRadial;
        delete[] m_pRingCounts;
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long viewIndex);
    virtual long ProcessMessage(LPBYTE pData);
    virtual float WaveHeight(float x, float z);
    virtual dword SetSaved(dword value);
    virtual void f9(dword, dword, dword, dword, dword);
    virtual dword GetSaved();

    inline float CalcWaveHeight(float x, float z);
    void GenerateCosTable();
    void BuildWaveTables();

    CVECTOR m_directColor;
    CVECTOR m_skySpecular;
    CVECTOR m_skyColor;
    float m_skyBrightArea;

    SEA_BLOCK m_blocks[SEA_BLOCK_CAPACITY];
    SEA_VERTEX m_vertices[SEA_VERTEX_CAPACITY];

    dword m_meshFlags;
    SEA_VERTEX *m_pVertices;
    SEA_BLOCK *m_pBlocks;
    dword m_meshVertexCount;
    dword m_meshBlockCount;
    dword unk_38194;
    dword unk_38198;
    long m_textureHandle;
    dword unk_381A0;
    dword unk_381A4;
    dword unk_381A8;
    dword unk_381AC;
    float unk_381B0;
    byte pad_381B4[0x0C];

    VAPI *m_api;
    SERVICE *m_service;
    int m_vertexCount;
    dword m_blockCount;
    float m_textureScale;
    float m_waterTransparency;
    float m_ambient;
    dword m_time;
    dword unk_381E0;
    float unk_381E4;
    dword m_waveDirectionCount;
    dword m_waveLayerCount;
    float m_spectrumScale;
    float unk_381F4;
    float unk_381F8;
    float m_amplitudeExponent;
    float m_decayExponent;
    dword unk_38204;
    float m_waveFrequency;
    float unk_3820C;
    float m_waveAmplitude;
    float unk_38214;
    dword pad_38218[4];
    dword unk_38228;
    dword unk_3822C;
    dword pad_38230;
    dword unk_38234;
    dword pad_38238[2];
    float unk_38240;
    byte pad_38244[0x0C];
    dword m_islandHandle;
    dword m_islandRow;
    int m_mapWidth;
    int m_mapHeight;
    char *m_pMap;
    dword pad_38264;
    float m_originX;
    float m_originZ;
    float m_gridStep;
    float m_density;
    CVECTOR m_sunDir;
    float m_angles[SEA_ANGLE_COUNT];
    float m_seaSpeed;
    int m_seaFrequency;
    float m_seaAmplitude;
    dword pad_382AC;
    dword unk_382B0;
    byte pad_382B4[0x0C];
    int m_ringCount;
    float m_baseStep;
    float m_startOffset;
    float m_angleStep;
    dword m_sliceCount;
    float m_lastPosX;
    float m_lastPosZ;
    float *m_pPhaseOffsets;
    float *m_pSteps;
    dword *m_pCounts;
    dword m_radialCount;
    int m_firstSlice;
    int m_lastSlice;
    float *m_pRadial;
    dword *m_pRingCounts;
};

#endif

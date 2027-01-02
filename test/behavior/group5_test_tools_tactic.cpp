#include "test_framework.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "message_cursor.h"
#include "TOOLS_TACTIC.h"
#include "idf_test_writer.h"

static const int GROUP5_TACTIC_TEXTURE_BUFFER_BYTES = 174720;

class Group5TacticService : public FakeService
{
public:
    Group5TacticService()
    {
        textureIndex = 1;
        textureWidth = 4;
        textureHeight = 4;
        textureMipCount = 1;
        pixels = pixelBuffer;
        unusedCount = 0;
        bindCount = 0;
        memset(pixelBuffer, 0, sizeof(pixelBuffer));
    }

    virtual long LoadTexture(dword, dword outIndex)
    {
        *(dword *)outIndex = (dword)textureIndex;
        return 0;
    }
    virtual long GetTextureInfo(dword, dword outA, dword outB, dword outC)
    {
        *(dword *)outA = textureWidth;
        *(dword *)outB = textureHeight;
        *(dword *)outC = textureMipCount;
        return (long)pixels;
    }
    virtual void TextureSlotUnused(dword) { ++unusedCount; }
    virtual long BindTextureSlot(dword, dword) { ++bindCount; return 0; }
    virtual long LoadTextureResource(dword) { return 1; }

    dword textureIndex;
    dword textureWidth;
    dword textureHeight;
    dword textureMipCount;
    void *pixels;
    byte pixelBuffer[GROUP5_TACTIC_TEXTURE_BUFFER_BYTES];
    int unusedCount;
    int bindCount;
};

class Group5TacticApi : public FakeVapi
{
public:
    Group5TacticApi()
    {
        service = 0;
        memset(editText, 0, sizeof(editText));
        memset(captureText, 0, sizeof(captureText));
        nextHandle = 100;
        sendCount = 0;
        valueCount = 0;
    }

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType) { return interfaceType == 2 ? service : 0; }
    virtual long CreateEntityDefault(const char *, long, long) { return nextHandle++; }
    virtual long SetWatcher(long, long, long) { return 0; }
    virtual dword __cdecl Send_Command(long, long, long, char *, ...) { return 0; }
    virtual long __cdecl Send_Message(long message, long destination, long, char *fmt, ...)
    {
        ++sendCount;
        va_list args;
        va_start(args, fmt);
        if (message == MSG_XWINDOWS_GET_TEXT)
        {
            va_end(args);
            return (long)editText;
        }
        if (message == MSG_XWINDOWS_GET_VALUE)
        {
            va_end(args);
            for (int i = 0; i < valueCount; ++i)
            {
                if ((long)destination == valueHandles[i])
                    return valueResults[i];
            }
            return 0;
        }
        if (message == MSG_XWINDOWS_SET_STRING && fmt && fmt[0] == 's')
        {
            va_arg(args, int);
            const char *text = va_arg(args, const char *);
            if (text)
            {
                strncpy(captureText, text, sizeof(captureText) - 1);
                captureText[sizeof(captureText) - 1] = 0;
            }
        }
        va_end(args);
        return 0;
    }

    void setValue(long handle, long value)
    {
        if (valueCount < 16)
        {
            valueHandles[valueCount] = handle;
            valueResults[valueCount] = value;
            ++valueCount;
        }
    }

    Group5TacticService *service;
    char editText[512];
    char captureText[1024];
    long nextHandle;
    int sendCount;
    long valueHandles[16];
    long valueResults[16];
    int valueCount;
};

static char g_tacticOldDirectory[MAX_PATH];
static const char *g_tacticTempDirectory = "C:\\Users\\Artem\\AppData\\Local\\Temp\\g5tactic";

static void enterTacticDirectory()
{
    GetCurrentDirectoryA(sizeof(g_tacticOldDirectory), g_tacticOldDirectory);
    CreateDirectoryA(g_tacticTempDirectory, 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5tactic\\RESOURCE", 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5tactic\\RESOURCE\\TACTICS", 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5tactic\\RESOURCE\\WORLDS", 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5tactic\\RESOURCE\\DGLMAPS", 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5tactic\\RESOURCE\\SHIPS", 0);
    SetCurrentDirectoryA(g_tacticTempDirectory);
}

static void leaveTacticDirectory()
{
    SetCurrentDirectoryA(g_tacticOldDirectory);
}

SD1_TEST(tactic_build_save_block_bounds_names)
{
    Group5TacticApi api;
    Group5TacticService service;
    api.service = &service;
    g_api = &api;
    TACTIC *tactic = new TACTIC;
    memset(tactic->m_ourShipNames, 0, sizeof(tactic->m_ourShipNames));
    memset(tactic->m_enemyShipNames, 0, sizeof(tactic->m_enemyShipNames));
    tactic->m_fortCount = 1;
    tactic->m_forts[0].className[0] = 0;
    strcpy(tactic->m_forts[0].className, "castle");
    tactic->m_nationCount = 1;
    memset(tactic->m_ourShipNames[0], 'N', sizeof(tactic->m_ourShipNames[0]) - 1);
    tactic->m_ourShipNames[0][sizeof(tactic->m_ourShipNames[0]) - 1] = 0;
    strcpy(tactic->m_ourShipNames[1], "second");
    memset(tactic->m_enemyShipNames[0], 'N', sizeof(tactic->m_enemyShipNames[0]) - 1);
    tactic->m_enemyShipNames[0][sizeof(tactic->m_enemyShipNames[0]) - 1] = 0;
    strcpy(tactic->m_enemyShipNames[1], "enemy");
    api.setValue(tactic->m_weatherSlider, 1);
    api.setValue(tactic->m_fogSlider, 2);
    api.setValue(tactic->m_windSlider, 3);
    api.setValue(tactic->m_timeSlider, 4);
    api.setValue(tactic->m_mapRadio, 1);
    api.setValue(tactic->m_fortSpin, 100);
    api.setValue(tactic->m_nationSpin1, 0);
    api.setValue(tactic->m_nationSpin2, 0);
    api.setValue(tactic->m_nationSpin3, 1);
    api.setValue(tactic->m_ourCountSpin, 1);
    api.setValue(tactic->m_enemyCountSpin, 1);
    api.setValue(tactic->m_taskRadio, 0);
    tactic->BuildSaveBlock();
    SD1_CHECK_INT(strlen(tactic->m_save.ourNames[0]), TACTIC_SHIP_NAME_CAPACITY - 1);
    SD1_CHECK_STR(tactic->m_save.ourNames[1], "second");
    SD1_CHECK_STR(tactic->m_save.enemyNames[1], "enemy");
    SD1_CHECK_STR(tactic->m_save.islandClass, "");
    delete tactic;
}

SD1_TEST(tactic_save_tactic_bounds_profile_name)
{
    enterTacticDirectory();
    Group5TacticApi api;
    Group5TacticService service;
    api.service = &service;
    g_api = &api;
    TACTIC *tactic = new TACTIC;
    memset(tactic->m_ourShipNames, 0, sizeof(tactic->m_ourShipNames));
    memset(tactic->m_enemyShipNames, 0, sizeof(tactic->m_enemyShipNames));
    tactic->m_fortCount = 0;
    tactic->m_nationCount = 0;
    tactic->m_profileEdit = 10;
    tactic->m_fileList = 11;
    strcpy(tactic->m_tacticName, "sentinel");
    memset(api.editText, 'Q', 400);
    api.editText[400] = 0;
    tactic->SaveTactic();
    SD1_CHECK_STR(tactic->m_tacticName, "sentinel");
    strcpy(api.editText, "validtactic");
    tactic->SaveTactic();
    SD1_CHECK_STR(tactic->m_tacticName, "validtactic");
    FILE *file = fopen("RESOURCE\\TACTICS\\validtactic.tct", "rb");
    SD1_CHECK(file != 0);
    if (file)
        fclose(file);
    DeleteFileA("RESOURCE\\TACTICS\\validtactic.tct");
    delete tactic;
    leaveTacticDirectory();
}

SD1_TEST(tactic_load_tactic_short_missing_extension_and_long_name)
{
    enterTacticDirectory();
    Group5TacticApi api;
    Group5TacticService service;
    api.service = &service;
    g_api = &api;
    TACTIC *tactic = new TACTIC;
    memset(tactic->m_ourShipNames, 0, sizeof(tactic->m_ourShipNames));
    memset(tactic->m_enemyShipNames, 0, sizeof(tactic->m_enemyShipNames));
    tactic->m_fortCount = 0;
    tactic->m_nationCount = 0;
    tactic->m_profileEdit = 10;
    tactic->m_weatherSlider = 20;
    tactic->m_fogSlider = 21;
    tactic->m_windSlider = 22;
    tactic->m_timeSlider = 23;
    tactic->m_mapRadio = 24;
    tactic->m_fortSpin = 25;
    tactic->m_nationSpin1 = 26;
    tactic->m_nationSpin2 = 27;
    tactic->m_nationSpin3 = 28;
    tactic->m_ourCountSpin = 29;
    tactic->m_enemyCountSpin = 30;
    tactic->m_taskRadio = 31;
    tactic->m_ourMenu = 32;
    tactic->m_enemyMenu = 33;

    TACTIC_SAVE_BLOCK block;
    memset(&block, 0, sizeof(block));
    block.weather = 7;
    FILE *file = fopen("RESOURCE\\TACTICS\\valid.tct", "wb");
    fwrite(&block, sizeof(block), 1, file);
    fclose(file);
    tactic->LoadTactic("valid.tct");
    SD1_CHECK_INT(tactic->m_save.weather, 7);
    SD1_CHECK_STR(tactic->m_tacticName, "valid");

    file = fopen("RESOURCE\\TACTICS\\noext", "wb");
    fwrite(&block, sizeof(block), 1, file);
    fclose(file);
    tactic->LoadTactic("noext");
    SD1_CHECK_STR(tactic->m_tacticName, "");

    file = fopen("RESOURCE\\TACTICS\\short.tct", "wb");
    dword shortValue = 123;
    fwrite(&shortValue, sizeof(shortValue), 1, file);
    fclose(file);
    tactic->m_save.weather = 77;
    tactic->LoadTactic("short.tct");
    SD1_CHECK_INT(tactic->m_save.weather, 0);

    char longName[400];
    memset(longName, 'L', sizeof(longName) - 1);
    longName[sizeof(longName) - 1] = 0;
    tactic->LoadTactic(longName);
    SD1_CHECK_STR(tactic->m_tacticName, "");

    DeleteFileA("RESOURCE\\TACTICS\\valid.tct");
    DeleteFileA("RESOURCE\\TACTICS\\noext");
    DeleteFileA("RESOURCE\\TACTICS\\short.tct");
    delete tactic;
    leaveTacticDirectory();
}

SD1_TEST(tactic_load_islands_and_nations_caps)
{
    enterTacticDirectory();
    static Sd1IdfRecord islandRecords[70];
    memset(islandRecords, 0, sizeof(islandRecords));
    static char islandNames[70][16];
    static char islandClasses[70][16];
    for (int i = 0; i < 70; ++i)
    {
        sprintf(islandNames[i], "island%d", i);
        sprintf(islandClasses[i], "class%d", i);
        islandRecords[i].fieldCount = 2;
        islandRecords[i].names[0] = "name";
        islandRecords[i].values[0] = islandNames[i];
        islandRecords[i].names[1] = "class";
        islandRecords[i].values[1] = islandClasses[i];
    }
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\islands.idf", islandRecords, 70), 1);

    static Sd1IdfRecord nationRecords[20];
    memset(nationRecords, 0, sizeof(nationRecords));
    static char nationNames[20][16];
    for (int nationIndex = 0; nationIndex < 20; ++nationIndex)
    {
        sprintf(nationNames[nationIndex], "nation%d", nationIndex);
        nationRecords[nationIndex].fieldCount = 1;
        nationRecords[nationIndex].names[0] = "name";
        nationRecords[nationIndex].values[0] = nationNames[nationIndex];
    }
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\nations.idf", nationRecords, 20), 1);

    Group5TacticService service;
    Group5TacticApi api;
    api.service = &service;
    g_api = &api;
    g_screenWidth = 800;
    g_screenHeight = 600;

    TACTIC *tactic = new TACTIC;
    tactic->m_id = 1;
    tactic->m_service = &service;
    tactic->BuildUI();
    SD1_CHECK_INT(tactic->m_fortCount, TACTIC_FORT_COUNT);
    SD1_CHECK_STR(tactic->m_forts[0].className, "island0");
    SD1_CHECK_STR(tactic->m_forts[0].name, "class0");
    SD1_CHECK_INT(tactic->m_nationCount, TACTIC_NATION_CAPACITY);
    SD1_CHECK_STR(tactic->m_nations[15], "nation15");
    delete tactic;
    leaveTacticDirectory();
}

SD1_TEST(tactic_process_message_out_of_range_indices)
{
    Group5TacticService service;
    Group5TacticApi api;
    api.service = &service;
    g_api = &api;
    TACTIC *tactic = new TACTIC;
    tactic->m_weatherSlider = 10;
    tactic->m_fortSpin = 11;
    tactic->m_nationSpin1 = 12;
    tactic->m_ourMenu = 13;
    tactic->m_enemyMenu = 14;
    tactic->m_fortCount = 1;
    tactic->m_nationCount = 1;
    memset(tactic->m_ourShipNames, 0, sizeof(tactic->m_ourShipNames));
    memset(tactic->m_enemyShipNames, 0, sizeof(tactic->m_enemyShipNames));
    int commands[4] = {10, 11, 12, 13};
    for (int i = 0; i < 4; ++i)
    {
        unsigned char message[64];
        memset(message, 0, sizeof(message));
        MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
        cursor->head.type = MSG_XWINDOWS_NOTIFY_ACTION;
        cursor->head.command = commands[i];
        cursor->payload.word.firstWord = 99;
        SD1_CHECK_INT(tactic->ProcessMessage((LPBYTE)message), 0);
    }
    delete tactic;
}

static void writeMapFile(const char *name, const TACTIC_MAP_FILE_HEADER &header, int pixelBytes)
{
    char path[256];
    sprintf(path, "RESOURCE\\DGLMAPS\\%s.dlt", name);
    FILE *file = fopen(path, "wb");
    if (!file)
        return;
    fwrite(&header, sizeof(header), 1, file);
    if (pixelBytes > 0)
    {
        byte *pixels = (byte *)calloc(pixelBytes, 1);
        if (pixels)
        {
            fwrite(pixels, 1, pixelBytes, file);
            free(pixels);
        }
    }
    fclose(file);
}

SD1_TEST(tactic_load_map_cleanup_and_bounds)
{
    enterTacticDirectory();
    Group5TacticService service;
    Group5TacticApi api;
    api.service = &service;
    TACTIC *tactic = new TACTIC;
    tactic->m_service = &service;
    tactic->m_mapTexture = 3;

    TACTIC_MAP_FILE_HEADER header;
    memset(&header, 0, sizeof(header));
    header.size = 16;
    header.width = 2;
    header.height = 2;

    writeMapFile("valid", header, 16);
    service.textureIndex = 1;
    SD1_CHECK_INT(tactic->LoadMap("valid"), 1);
    SD1_CHECK_INT(service.unusedCount, 1);
    SD1_CHECK_INT(service.bindCount, 1);
    DeleteFileA("RESOURCE\\DGLMAPS\\valid.dlt");

    service.unusedCount = 0;
    service.bindCount = 0;
    service.textureIndex = INVALID_TEXTURE;
    writeMapFile("notex", header, 16);
    SD1_CHECK_INT(tactic->LoadMap("notex"), 0);
    SD1_CHECK_INT(service.unusedCount, 0);
    SD1_CHECK(DeleteFileA("RESOURCE\\DGLMAPS\\notex.dlt") != 0);

    service.textureIndex = 1;
    service.pixels = 0;
    writeMapFile("nopixels", header, 16);
    SD1_CHECK_INT(tactic->LoadMap("nopixels"), 0);
    SD1_CHECK_INT(service.unusedCount, 1);
    SD1_CHECK(DeleteFileA("RESOURCE\\DGLMAPS\\nopixels.dlt") != 0);
    service.pixels = service.pixelBuffer;

    service.unusedCount = 0;
    header.size = 100000;
    writeMapFile("oversize", header, 16);
    SD1_CHECK_INT(tactic->LoadMap("oversize"), 0);
    SD1_CHECK_INT(service.unusedCount, 1);
    SD1_CHECK(DeleteFileA("RESOURCE\\DGLMAPS\\oversize.dlt") != 0);

    header.size = 16;
    writeMapFile("shortpixels", header, 4);
    SD1_CHECK_INT(tactic->LoadMap("shortpixels"), 0);
    SD1_CHECK(DeleteFileA("RESOURCE\\DGLMAPS\\shortpixels.dlt") != 0);

    writeMapFile("shortheader", header, 0);
    char path[256];
    strcpy(path, "RESOURCE\\DGLMAPS\\shortheader.dlt");
    FILE *shortFile = fopen(path, "wb");
    dword partial = 1;
    fwrite(&partial, sizeof(partial), 1, shortFile);
    fclose(shortFile);
    SD1_CHECK_INT(tactic->LoadMap("shortheader"), 0);
    SD1_CHECK(DeleteFileA("RESOURCE\\DGLMAPS\\shortheader.dlt") != 0);

    service.textureWidth = 256;
    service.textureHeight = 256;
    service.textureMipCount = 6;
    header.width = 256;
    header.height = 256;
    header.size = GROUP5_TACTIC_TEXTURE_BUFFER_BYTES;
    writeMapFile("mipchain", header, GROUP5_TACTIC_TEXTURE_BUFFER_BYTES);
    SD1_CHECK_INT(tactic->LoadMap("mipchain"), 1);
    SD1_CHECK(DeleteFileA("RESOURCE\\DGLMAPS\\mipchain.dlt") != 0);

    service.unusedCount = 0;
    header.size = GROUP5_TACTIC_TEXTURE_BUFFER_BYTES + 1;
    writeMapFile("mipoverflow", header, GROUP5_TACTIC_TEXTURE_BUFFER_BYTES);
    SD1_CHECK_INT(tactic->LoadMap("mipoverflow"), 0);
    SD1_CHECK_INT(service.unusedCount, 1);
    SD1_CHECK(DeleteFileA("RESOURCE\\DGLMAPS\\mipoverflow.dlt") != 0);

    delete tactic;
    leaveTacticDirectory();
}

SD1_TEST(tactic_idf_failure_and_cache)
{
    const char *badPath = "sd1_source\\BUILD\\behavior\\group5_tactic_bad.idf";
    FILE *bad = fopen(badPath, "wb");
    SD1_CHECK(bad != 0);
    if (bad)
    {
        dword header0 = 0;
        int recordCount = 0x7FFFFFFF;
        dword header2 = 0;
        fwrite(&header0, sizeof(header0), 1, bad);
        fwrite(&recordCount, sizeof(recordCount), 1, bad);
        fwrite(&header2, sizeof(header2), 1, bad);
        fclose(bad);
        IDF idf;
        SD1_CHECK_INT(idf.Open(badPath), 0);
        SD1_CHECK(idf.m_hFile == 0);
        SD1_CHECK(DeleteFileA(badPath) != 0);
    }

    const char *truncatedPath = "sd1_source\\BUILD\\behavior\\group5_tactic_truncated.idf";
    FILE *truncated = fopen(truncatedPath, "wb");
    SD1_CHECK(truncated != 0);
    if (truncated)
    {
        dword header0 = 0;
        int recordCount = 1;
        dword header2 = 0;
        fwrite(&header0, sizeof(header0), 1, truncated);
        fwrite(&recordCount, sizeof(recordCount), 1, truncated);
        fwrite(&header2, sizeof(header2), 1, truncated);
        fclose(truncated);
        IDF idf;
        SD1_CHECK_INT(idf.Open(truncatedPath), 0);
        SD1_CHECK(idf.m_hFile == 0);
        SD1_CHECK(idf.m_offsets == 0);
        SD1_CHECK(idf.m_keys == 0);
        SD1_CHECK(DeleteFileA(truncatedPath) != 0);
    }

    const char *emptyRecordPath = "sd1_source\\BUILD\\behavior\\group5_tactic_empty_record.idf";
    FILE *emptyRecord = fopen(emptyRecordPath, "wb");
    SD1_CHECK(emptyRecord != 0);
    if (emptyRecord)
    {
        dword header0 = 0;
        int recordCount = 1;
        dword header2 = 0;
        dword fieldCount = 0;
        fwrite(&header0, sizeof(header0), 1, emptyRecord);
        fwrite(&recordCount, sizeof(recordCount), 1, emptyRecord);
        fwrite(&header2, sizeof(header2), 1, emptyRecord);
        fwrite(&fieldCount, sizeof(fieldCount), 1, emptyRecord);
        fclose(emptyRecord);
        IDF idf;
        SD1_CHECK_INT(idf.Open(emptyRecordPath), 0);
        SD1_CHECK(idf.m_hFile == 0);
        SD1_CHECK(idf.m_offsets == 0);
        SD1_CHECK(idf.m_keys == 0);
        SD1_CHECK(DeleteFileA(emptyRecordPath) != 0);
    }

    const char *path = "sd1_source\\BUILD\\behavior\\group5_tactic_ok.idf";
    Sd1IdfRecord records[2];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 1;
    records[0].names[0] = "name";
    records[0].values[0] = "first";
    records[1].fieldCount = 1;
    records[1].names[0] = "name";
    records[1].values[0] = "second";
    SD1_CHECK_INT(Sd1WriteIdfFile(path, records, 2), 1);
    IDF idf;
    SD1_CHECK_INT(idf.Open(path), 1);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    idf.Close();
    DeleteFileA(path);
}

#ifndef SD1_IDF_TEST_WRITER_H
#define SD1_IDF_TEST_WRITER_H

#include <stdio.h>
#include <string.h>
#include "idf.h"

struct Sd1IdfRecord
{
    int fieldCount;
    const char *names[6];
    const char *values[6];
};

static int Sd1WriteIdfFile(const char *path, const Sd1IdfRecord *records, int recordCount)
{
    FILE *stream = fopen(path, "wb");
    if (!stream)
        return 0;
    dword header0 = 0;
    dword header2 = 0;
    fwrite(&header0, sizeof(header0), 1, stream);
    fwrite(&recordCount, sizeof(recordCount), 1, stream);
    fwrite(&header2, sizeof(header2), 1, stream);
    for (int recordIndex = 0; recordIndex < recordCount; ++recordIndex)
    {
        dword fieldCount = (dword)records[recordIndex].fieldCount;
        fwrite(&fieldCount, sizeof(fieldCount), 1, stream);
        for (int fieldIndex = 0; fieldIndex < records[recordIndex].fieldCount; ++fieldIndex)
        {
            IDF_FIELD field;
            memset(&field, 0, sizeof(field));
            field.id = (dword)(fieldIndex + 1);
            strncpy(field.name, records[recordIndex].names[fieldIndex], sizeof(field.name) - 1);
            strncpy(field.value, records[recordIndex].values[fieldIndex], sizeof(field.value) - 1);
            fwrite(&field, sizeof(field), 1, stream);
        }
    }
    fclose(stream);
    return 1;
}

#endif

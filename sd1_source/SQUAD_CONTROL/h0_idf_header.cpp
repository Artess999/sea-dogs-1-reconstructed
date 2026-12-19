#include <windows.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

SQC_IDF::~SQC_IDF()
{
    Close();
}

BOOL SQC_IDF::ReadHeader()
{
    if (!m_hFile)
        return 0;
    DWORD bytesRead;
    SetFilePointer(m_hFile, 0, 0, FILE_BEGIN);
    return ReadFile(m_hFile, &m_header0, 0xC, &bytesRead, 0);
}


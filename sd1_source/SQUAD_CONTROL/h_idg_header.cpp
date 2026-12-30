#include <windows.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

IDF::~IDF()
{
    Close();
}

BOOL IDF::ReadHeader()
{
    if (!m_hFile)
        return 0;
    DWORD bytesRead;
    SetFilePointer(m_hFile, 0, 0, FILE_BEGIN);
    return ReadFile(m_hFile, &m_header0, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), &bytesRead, 0);
}

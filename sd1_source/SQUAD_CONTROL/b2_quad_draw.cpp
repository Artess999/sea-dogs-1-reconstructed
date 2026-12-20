#include <windows.h>
#include "SQUAD_CONTROL.h"

void SQC_QUAD::Draw()
{
    if (!m_service)
        return;
    m_service->DrawProjectedTriangles((dword)&m_faces[0], m_texture);
    m_service->DrawProjectedTriangles((dword)&m_faces[3], m_texture);
}

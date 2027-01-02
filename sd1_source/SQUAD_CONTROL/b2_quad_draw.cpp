#include <windows.h>
#include "SQUAD_CONTROL.h"

void SQC_QUAD::Draw()
{
    if (!m_service || m_texture < 0)
    {
        return;
    }
    m_service->DrawProjectedTriangles((dword)&m_faces[0], m_texture);
    m_service->DrawProjectedTriangles((dword)&m_faces[3], m_texture);
}

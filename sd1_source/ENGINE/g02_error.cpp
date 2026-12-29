#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g02_server.h"

void ENGINE_ERROR_STRING::Clear()
{
    if (data)
        free(data);
    data = 0;
    capacity = 0;
}

void ENGINE_ERROR_STRING::Append(const char *text)
{
    AppendErrorMessage(this, text);
}

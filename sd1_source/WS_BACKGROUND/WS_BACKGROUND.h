#ifndef _WS_BACKGROUND_H_
#define _WS_BACKGROUND_H_

#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the message payload starting at message->reserved.
union WS_BACKGROUND_MESSAGE_CURSOR
{
    dword *words;
    char *text;
};

#include "ws_background_types.h"

typedef WS_BACKGROUND_QUAD WS_QUAD;

#endif

#include "decompdecomp_sync_fe0aa1772bb8f0f70446.h"
#line 1 "func.c"
extern char D_80045930[];
extern char D_80045C68[];
void func_80272830(void *, void *, s32, s32, s32, s32);
typedef struct { s32 pad; s32 type; char params[1]; } Request;
typedef struct { char pad[8]; void *actor; char tail[8]; } Entry;
#define FIELD(T, p, off) (*(T *)((char *)(p) + (off)))
void *func_802D52D8(Request *request)
{
    void *actor;
    void *record;
    s32 flags;
    switch (request->type) {
        case 3: func_80272830(D_80045C68,D_80045C68,0x1D,0,0,0); break;
        case 5: func_80272830(D_80045C68,D_80045C68,0x1E,0,0,0); break;
        case 18: func_80272830(D_80045C68,D_80045C68,0x39,0,0,0); break;
        case 13: func_80272830(D_80045C68,D_80045C68,0x35,0,0,0); break;
        case 15: func_80272830(D_80045C68,D_80045C68,7,0,0,0); break;
        case 6: func_80272830(D_80045C68,D_80045C68,0x1F,0,0,0); break;
    }
    actor = ((Entry *)D_80045930)[request->type].actor;
    if (actor && FIELD(s32, FIELD(void *, actor, 0x88), 0x18) == 1) {
        record = FIELD(void *, actor, 0x6C);
        flags = FIELD(s32, record, 0x44);
        if (flags & 0x10) {
            FIELD(s32, record, 0x44) = flags ^ 0x10;
        }
    }
    return request->params;
}

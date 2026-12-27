#include "common.h"

typedef struct Node { struct Node *source; s32 unk4; s32 (*setParam)(struct Node *, s32, void *); } Node;
typedef struct { Node *source; u8 pad4[0x14]; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; } S0;

s32 func_80112470(void *filter, s32 paramID, void *param) {
    S0 *r = (S0 *)filter;
    Node *f = (Node *)filter;

    switch (paramID) {
    case 1:
        f->source = (Node *)param;
        break;
    case 4:
        r->unk20 = 0;
        r->unk24 = 1;
        r->unk30 = 0;
        r->unk1C = 0;
        if (f->source) {
            (*f->source->setParam)(f->source, 4, 0);
        }
        break;
    case 9:
        r->unk30 = 1;
        if (f->source) {
            (*f->source->setParam)(f->source, 9, 0);
        }
        break;
    case 7:
        r->unk18 = (s32)param;
        break;
    case 8:
        r->unk1C = 1;
        break;
    default:
        if (f->source) {
            (*f->source->setParam)(f->source, paramID, param);
        }
        break;
    }
    return 0;
}

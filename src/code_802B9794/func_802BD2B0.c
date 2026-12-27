#include "common_code_802B9794.h"

typedef struct Item Item;
typedef struct { u8 pad0[0x24]; void (*draw)(Item *); } ItemOps;
struct Item { u8 pad0[0xC]; ItemOps *ops; u8 pad10[8]; s32 kind; };
typedef struct { u8 pad0[0x1C]; s32 base; } Bank;
typedef struct { u8 pad0[0x88]; Item *item; } Holder;
typedef struct { u8 pad0[8]; u16 index; } Ref;
typedef struct { Bank *bank; Holder *holder; Ref *ref; } Slot;
typedef struct { s32 active; u8 pad4[0x12]; s16 count; s32 pad18; Slot slots[5]; } Group;
extern Group D_80044EB0[];
extern s32 D_8007BE5C;
extern s32 D_8007BE60;

void func_802BD2B0(void) {
    s32 i;
    s32 j;
    Group *g;
    Bank *bank;
    Holder *holder;
    Item *item;
    ItemOps *ops;

    for (i = 0; i < 15; i++) {
        g = &D_80044EB0[i];
        if (g->active != 0 && g->count != 0) {
            for (j = 0; j < 5; j++) {
                bank = g->slots[j].bank;
                if (bank == (Bank *) -1) {
                    break;
                }
                holder = g->slots[j].holder;
                if (holder != NULL) {
                    item = holder->item;
                    if (item != NULL && item->kind == 2) {
                        ops = item->ops;
                      if (ops->draw != NULL) {
                        D_8007BE60 = bank->base + g->slots[j].ref->index * 0x10;
                        D_8007BE5C = i;
                        ops->draw(holder->item);
                      }
                    }
                }
            }
        }
    }
}

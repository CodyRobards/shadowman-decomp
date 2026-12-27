#include "common.h"

typedef struct { s16 id; s16 w; u8 h; u8 x; u8 y; u8 pad; } Entry;
typedef struct { u8 pad0[0x36]; u16 flags; } Obj;
extern const Entry D_2D70B0[];
extern f32 D_8002D200;
extern f32 D_8002D204;
extern s32 D_8000030C;
extern u32 D_80000318;
extern s8 D_80046390;
extern u8 D_80046391;
extern u16 D_80046392;
extern s32 D_80046394;
extern u8 D_8004AE08[];
extern s32 D_800590C0;
s32 func_80236450(void *, s32);
void func_80103B98(s32);
void func_8022953C(void *);
void func_8021FB8C(s16, s16, s16, s16, s16, s16, s32, s32, u16, u16, u8, u8, u8, u8);

void func_802DAF40(Obj *obj) {
    u8 alpha;

    if (!(obj->flags & 0x80)) {
        if (D_80046394 == 0) {
            D_80046394 = func_80236450(D_8004AE08, D_2D70B0[D_80046391].id);
            D_80046392 = 0;
        }
        if (++D_80046392 < 30) {
            alpha = D_80046392 * 8.5f;
        } else if (D_80046392 > 210.0f) {
            alpha = 255.0f - (D_80046392 - 210.0f) * 8.5f;
        } else {
            if (D_8000030C == 1 && (D_800590C0 & 0x9000)) {
                D_80046392 = 0xD1;
            }
            alpha = 0xFF;
        }
        func_8021FB8C(D_2D70B0[D_80046391].x, D_2D70B0[D_80046391].y,
                      D_2D70B0[D_80046391].w * D_8002D200, D_2D70B0[D_80046391].h * D_8002D204,
                      D_2D70B0[D_80046391].w, D_2D70B0[D_80046391].h, D_80046394, 0, 0, 2, 0xFF, 0xFF, 0xFF, alpha);
        if (D_80046392 >= 240.0f) {
            func_80103B98(D_80046394);
            D_80046394 = 0;
            D_80046391++;
            if (D_2D70B0[D_80046391].id == -1) {
                D_80046390 = 0;
                func_8022953C(obj);
            } else if (D_80046391 == 1 && D_80000318 <= 0x400000) {
                D_80046391++;
            }
        }
    }
}

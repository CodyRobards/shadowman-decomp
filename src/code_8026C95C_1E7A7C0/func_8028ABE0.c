#include "common.h"

typedef struct { u8 pad0[0x44]; s32 flags; s32 flags2; u8 pad4C[8]; u8 b54; u8 pad55[0x17]; f32 f6C; u8 pad70[0x44]; s32 fB4; s32 fB8; s32 padBC; s32 fC0; s32 padC4; s32 fC8; } P8ABE0;
extern P8ABE0 *D_8007AFF8;
void func_80270E0C(f32);
void func_8028ABE0(void) {
 D_8007AFF8->flags &= ~0x400;
 D_8007AFF8->fB4 = 0; D_8007AFF8->fB8 = 0; D_8007AFF8->fC0 = 0; D_8007AFF8->fC8 = 0;
 D_8007AFF8->f6C = -1.0f;
 D_8007AFF8->b54 = 0;
 D_8007AFF8->flags |= 0x80;
 D_8007AFF8->flags &= ~0x10000;
 D_8007AFF8->flags &= ~0x10;
 D_8007AFF8->flags |= 0x8000002;
 D_8007AFF8->flags &= ~0x40000;
 D_8007AFF8->flags2 |= 0x1000;
 D_8007AFF8->flags &= ~0x1000000;
 func_80270E0C(180.0f);
}

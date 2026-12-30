typedef struct { u16 unk0; u16 unk2; u16 flags4; u8 pad6[0x32]; } Item296C;
typedef struct { s16 unk0; s16 unk2; s16 unk4; u8 pad6[0x16]; s32 flags; u8 pad20[0x10]; Item296C *items; } G296C;
typedef struct { u8 pad0[8]; s32 unk8; u8 padC[0xA]; s16 unk16; } Obj296C;
typedef struct { u8 pad0[0x88]; Obj296C *unk88; } Ent296C;
typedef struct { Ent296C *a; Ent296C *b; Ent296C *cur; } Sel296C;
typedef struct { s32 unk0; s32 unk4; } BE70_296C;
extern G296C gCameraMotion;
extern Sel296C gAimTargets;
extern BE70_296C D_8007BE70;
extern s32 D_002C1E7C;
extern s32 D_80030E34;
extern f32 gAimConeHalfAngle;
extern s32 gAimSlot;
extern s32 D_800458F0;
extern s32 gCameraModeIndex;
extern s32 gAimTargetPos;
extern f32 gAimMaxDistSq;
extern u8 D_8007DB9B;
void for_each_flagged_object(s32 *);
void for_each_object(s32 *);
void evaluateTargetCandidate(Obj296C *, s32);

void func_802C296C(void) {
    G296C *g = &gCameraMotion;
    Ent296C *ent;
    Obj296C *obj;

    if ((g->flags & 0x01040000) || D_800458F0 != 0 || (*(u16 *)&g->flags & 0x400) || D_8007DB9B != 0 || (g->items[g->unk4].flags4 & 0x10) || gCameraModeIndex != 0 || D_80030E34 >= 3) {
        gAimTargetPos = 0;
        return;
    }
    if (gCameraMotion.unk0 != -1 && (gCameraMotion.items[gCameraMotion.unk0].flags4 & 2)) {
        gAimTargets.cur = gAimTargets.a;
        return;
    }
    if (gCameraMotion.unk2 != -1 && (gCameraMotion.items[gCameraMotion.unk2].flags4 & 2)) {
        gAimTargets.cur = gAimTargets.b;
        return;
    }
    if (gAimTargets.a != NULL) {
        gAimTargets.cur = gAimTargets.a;
        return;
    }
    if (gAimTargets.b != NULL) {
        gAimTargets.cur = gAimTargets.b;
        return;
    }
     { f32 value = *(f32 *)0x218380;
    ent = ((volatile Sel296C *)&gAimTargets)->cur;
    *(volatile s32 *)&gAimSlot = 2;
    D_8007BE70.unk4 = 0;
    gAimMaxDistSq = value;
    value = *(f32 *)0x218384;
    gAimConeHalfAngle = value; }
    if (ent != NULL) {
        ent = (Ent296C *)ent->unk88;
        obj = (Obj296C *)ent;
        gAimTargets.cur = NULL;
        if (obj->unk16 != 0x10) {
            evaluateTargetCandidate(obj, obj->unk8);
        }
    }
    for_each_flagged_object(&D_002C1E7C);
    for_each_object(&D_002C1E7C);
}



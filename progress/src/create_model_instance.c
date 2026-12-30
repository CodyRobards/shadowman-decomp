s32 memBlockAllocZeroed(s32, s32, s32);
s32 func_8021DD0C(s32, s16);
s32 get_anim_track(s32, s32);
s32 load_shape(s32, s16);
extern s32 gLoadedObject;

typedef struct {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    s32 unkC;
} Row10;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 pad8[2];
    s32 unk10;
} Row14;

typedef struct {
    s32 flags;
    s32 unk4;
    s32 count;
    s32 unkC;
    Row10 *rows;
    s32 pad14[3];
    s32 count2;
    Row14 *rows2;
} Src;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    Src *src;
    s16 unk14;
} Inst;

Inst *create_model_instance(Src *arg0)
{
    Inst *inst;
    Row10 *rows;
    Row14 *rows2;
    s32 i;

    inst = (Inst *)memBlockAllocZeroed(0x18, 2, 0);
    if (arg0->flags & 2) {
        inst->unkC = arg0->unkC;
        rows = arg0->rows;
        for (i = 0; i < arg0->count; i++) {
            gLoadedObject = rows[i].unkC = func_8021DD0C(rows[i].unk4, rows[i].unkA);
            rows[i].unk0 = load_shape(rows[i].unk4, rows[i].unk8);
        }
        inst->unk0 = 0;
        inst->unk4 = 0;
        inst->unk14 = 0;
    }
    if (arg0->flags & 4) {
        inst->unk8 = 0;
        inst->unk14 = 0;
        rows2 = arg0->rows2;
        if (rows2 != NULL) {
            for (i = 0; i < arg0->count2; i++) {
                rows2[i].unk10 = get_anim_track(rows2[i].unk0, rows2[i].unk4);
            }
        }
    }
    inst->src = arg0;
    return inst;
}

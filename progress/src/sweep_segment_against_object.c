typedef struct {
    u8 pad0[0x78];
    s32 type;
    f32 dist;
    f32 pos[3];
    s32 unk8C;
    s32 unk90;
    s32 unk94;
    s32 unk98;
} Coll_8024136C;
typedef struct {
    u8 pad0[0xC];
    u8 unkC[0x24];
    u16 unk30;
} Info_8024136C;
typedef struct {
    u8 pad0[0x34];
    f32 mtx[4][3];
    Info_8024136C *unk64;
    u8 pad68[0x16];
    u16 flags;
} Obj_8024136C;
extern Info_8024136C *gActiveModel;
extern Coll_8024136C gSweepState;
extern Coll_8024136C gSavedWorldSweepState;
extern s32 gTraceMode;
s32 is_sweep_segment_near_sphere(void *);
void sweep_test_tris(s32, u16);
void transform_segment_to_object_space(Coll_8024136C *, Obj_8024136C *, Coll_8024136C *);
void prepare_sweep_for_tri_test(Coll_8024136C *, Obj_8024136C *, Coll_8024136C *);

void sweep_segment_against_object(s32 arg0, Obj_8024136C *obj)
{
    if ((obj->flags & 1) && (!(gTraceMode & 8) || !(obj->flags & 0x200))) {
        gActiveModel = obj->unk64;
        transform_segment_to_object_space(&gSavedWorldSweepState, obj, &gSweepState);
        gSweepState.dist = gSavedWorldSweepState.dist;
        if (is_sweep_segment_near_sphere(obj->unk64->unkC)) {
            prepare_sweep_for_tri_test(&gSavedWorldSweepState, obj, &gSweepState);
            sweep_test_tris(0, gActiveModel->unk30);
            if (gSweepState.type == 1) {
                f32 *in = gSweepState.pos;
                f32 *m = &obj->mtx[0][0];
                f32 *out = gSavedWorldSweepState.pos;

                out[0] = in[0] * m[0] + in[1] * m[1] + in[2] * m[2] + m[9];
                out[1] = in[0] * m[3] + in[1] * m[4] + in[2] * m[5] + m[10];
                out[2] = in[0] * m[6] + in[1] * m[7] + in[2] * m[8] + m[11];
                gSavedWorldSweepState.type = gSweepState.type;
                gSavedWorldSweepState.dist = gSweepState.dist;
                gSavedWorldSweepState.unk90 = gSweepState.unk90;
                gSavedWorldSweepState.unk98 = arg0;
                gSavedWorldSweepState.unk8C = gSweepState.unk8C;
            }
        }
    }
}


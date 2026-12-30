typedef struct { u32 w0; u32 w1; } Gfx80226BCC;
typedef struct { f32 x, y, z; } V80226BCC;
typedef struct { u8 pad0[0x3C]; u8 unk3C[0x24]; V80226BCC vel; } O80226BCC;
void convert_float_matrix_to_fixed(f32 (*)[4], void *);
void *alloc_fixed_matrix();
Gfx80226BCC *alloc_display_list(s32);
s32 alloc_vertices(s16);
s32 build_view_matrix(void *, f32 (*)[4]);
s32 emit_mesh_display_list(Gfx80226BCC *, s32, s32, s16);
void fallback_decay_view_velocity();
extern Gfx80226BCC *gDisplayListPosLayer0;
extern Gfx80226BCC *gDisplayListPos;
extern Gfx80226BCC *gDisplayListPosLayer2;
extern u16 D_800591F0;
extern u16 D_800591F2;
extern u16 D_800591F4;
extern s16 D_80059400;
extern s16 D_80059402;
extern s16 D_80059404;
extern V80226BCC gActiveObjectViewPos;
extern s16 D_8005941C;
extern O80226BCC *gView;
extern s32 gActiveModel;

#define CMD(pkt, a, b) { Gfx80226BCC *_g = (Gfx80226BCC *)(pkt); _g->w0 = (a); _g->w1 = (u32)(b); }

/**
 * Emits the active model's display lists after BSP face collection. Builds the scaled view matrix and
 * converts it to fixed point; allocates the vertex buffer, then for each of the three layers whose
 * word count (D_800591F0/F2/F4) is nonzero, branches to a new display list, loads the fixed matrix,
 * and emits that layer's mesh group (D_80059400/02/04). Falls back to decaying the view velocity if
 * the matrix cannot be built, and decays it on the success path too.
 */
void emit_active_model_display_lists(void)
{
    f32 mf[4][4];
    s32 arg = gActiveModel;
    void *mtx;
    s32 s;
    Gfx80226BCC *dl;
    Gfx80226BCC *start;

    if (!build_view_matrix(gView->unk3C, mf) || !(mtx = alloc_fixed_matrix())) {
        fallback_decay_view_velocity();
        return;
    }
    convert_float_matrix_to_fixed(mf, mtx);
    s = alloc_vertices(D_8005941C);
    if (s == 0) {
        return;
    }
    if (D_800591F0 != 0) {
        dl = start = alloc_display_list(D_800591F0 + 3);
        if (start == NULL) {
            return;
        }
        CMD(gDisplayListPosLayer0++, 0xDE000000, start);
        CMD(dl++, 0xDA380000, mtx);
        s = emit_mesh_display_list(dl, s, arg, D_80059400);
    }
    if (D_800591F2 != 0) {
        dl = start = alloc_display_list(D_800591F2 + 3);
        if (start == NULL) {
            return;
        }
        CMD(gDisplayListPos++, 0xDE000000, start);
        CMD(dl++, 0xDA380000, mtx);
        s = emit_mesh_display_list(dl, s, arg, D_80059402);
    }
    if (D_800591F4 != 0) {
        dl = start = alloc_display_list(D_800591F4 + 3);
        if (start == NULL) {
            return;
        }
        CMD(gDisplayListPosLayer2++, 0xDE000000, start);
        CMD(dl++, 0xDA380000, mtx);
        emit_mesh_display_list(dl, s, arg, D_80059404);
    }
    {
        O80226BCC *o = gView;
        o->vel.x -= gActiveObjectViewPos.x;
        o->vel.y -= gActiveObjectViewPos.y;
        o->vel.z -= gActiveObjectViewPos.z;
    }
}


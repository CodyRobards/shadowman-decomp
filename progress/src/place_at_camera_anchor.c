typedef struct { f32 x, y, z; } Vec3_706C;
typedef struct { f32 m[3][3]; f32 t[3]; f32 pad[4]; } Mtx_706C;
typedef struct { u8 pad[0x40]; Mtx_706C *mtx; } Obj_706C;

extern Vec3_706C D_80036B84;
extern Vec3_706C D_80036B90;
extern s32 D_80072BC8;
extern s32 D_80072BCC;
extern Obj_706C gCameraMotion;

static inline void xform_706C(Obj_706C *obj, s32 idx, Vec3_706C *v, Vec3_706C *out) {
    Mtx_706C *m = (Mtx_706C *)(idx * sizeof(Mtx_706C) + (u32)obj->mtx);
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    out->x = x * m->m[0][0] + y * m->m[0][1] + z * m->m[0][2];
    out->y = x * m->m[1][0] + y * m->m[1][1] + z * m->m[1][2];
    out->z = x * m->m[2][0] + y * m->m[2][1] + z * m->m[2][2];
    out->x += obj->mtx[idx].t[0];
    out->y += obj->mtx[idx].t[1];
    out->z += obj->mtx[idx].t[2];
}

/**
 * Places an effect emitter at one of the camera-motion anchors: slot 1 uses
 * the second anchor vector and its saved matrix index, every other slot the
 * first. `out` (the emitter's position, written in place by callers) receives
 * that anchor vector transformed by the selected gCameraMotion matrix for the
 * slot, plus the matrix translation. Called per-frame by update_effect_emitter
 * to keep the emitter seated on the moving camera anchor.
 */
void place_at_camera_anchor(s32 which, Vec3_706C *out) {
    Vec3_706C *anchorVec;
    s32 matrixIndex;

    if (which == 1) {
        anchorVec = &D_80036B90;
        matrixIndex = D_80072BCC;
    } else {
        anchorVec = &D_80036B84;
        matrixIndex = D_80072BC8;
    }
    xform_706C(&gCameraMotion, matrixIndex, anchorVec, out);
}

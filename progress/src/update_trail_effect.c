typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
extern u32 m2c_bits;
extern f32 m2c_fbits;
M2C_UNK quat_rotate_vec(M2C_UNK *, f32 *, void *);
M2C_UNK quat_limit_w(M2C_UNK *, f32);
M2C_UNK quat_from_vectors(f32 *, f32 *, M2C_UNK *);
M2C_UNK vec3_normalize(f32 *);
M2C_UNK build_direction_matrix(void *, f32 *);
void update_effect(void *);
void free_trail_buffer_and_retire_effect(void *);
extern M2C_UNK D_80036DCC;
typedef struct { f32 x, y, z; } F32x3;
typedef struct {
    char pad0[0x8];
    void *m8;          /* 0x08 collision class: states[state] at stride 0x50 */
    void *mC;          /* 0x0C owned trail buffer, freed when the effect dies */
    char pad10[0x20];
    f32 m30;           /* 0x30 speed; decays every frame, 0 retires the effect */
    char pad34[0x10];
    s32 m44;           /* 0x44 state index into the class state table */
    char pad48[0x8];
    u8 m50;            /* 0x50 id; bit 2 turns on the steering below */
    char pad51[0x3];
    f32 m54;           /* 0x54 pos.x, ribbon anchor */
    f32 m58;           /* 0x58 pos.y */
    f32 m5C;           /* 0x5C pos.z */
    f32 m60;           /* 0x60 previous anchor x, gives the travel direction */
    f32 m64;           /* 0x64 previous anchor y */
    f32 m68;           /* 0x68 previous anchor z */
    f32 m6C;           /* 0x6C velocity / orientation axis x */
    f32 m70;           /* 0x70 velocity y (gravity acts here) */
    f32 m74;           /* 0x74 velocity z */
    char pad78[0xC];
    f32 m84;           /* 0x84 ramp value 0, advanced by m90 */
    f32 m88;           /* 0x88 ramp value 1, advanced by m94 */
    f32 m8C;           /* 0x8C ramp value 2, advanced by m98 */
    f32 m90;           /* 0x90 ramp rate 0 */
    f32 m94;           /* 0x94 ramp rate 1 */
    f32 m98;           /* 0x98 ramp rate 2 */
} Rec_func_802A9950_arg0;
typedef struct {
    char pad0[0x4];
    f32 m4;            /* frame step, the gEffectDelta symbol at 0x8007DB8C */
} Rec_func_802A9950_D_8007DB88;
extern Rec_func_802A9950_D_8007DB88 gEffectFrameTimes;
typedef struct {
    char pad0[0x328];
    void *m328;        /* -> per-effect parameter block, +0x1C is the damping scale */
} Rec_func_802A9950_D_2177EC;
extern Rec_func_802A9950_D_2177EC gWeaponSpawnDefs;
typedef struct {
    char pad0[0x8];
    f32 m8;
} Rec_func_802A9950_D_80036DC0;
extern Rec_func_802A9950_D_80036DC0 D_80036DC0;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
} Rec_func_802A9950___base_D_80036DCC;
typedef struct {
    u32 count[2];      /* 0x00 points currently valid on each of the two edges */
    u8 pad08[0x18];
    uintptr_t *edges;  /* 0x20 -> two arrays of five ribbon points (32-bit game pointers) */
} Rec_func_802A9950_temp_s4;

/**
 * Per-frame update of a trail/ribbon effect: runs the shared effect update, applies gravity and damps
 * the velocity, rebuilds an orientation basis from it and projects the two fixed edge offsets into
 * that basis to place the ribbon's newest points, shifts each edge's five-point history and ages them,
 * advances three ramp values, and decays the effect's speed - retiring the effect and freeing its
 * trail buffer once the speed reaches zero.
 */
void update_trail_effect(Rec_func_802A9950_arg0 *arg0)
{
    volatile f32 sp10;
    f32 sp1C[4];
    f32 sp28[9];
    f32 sp4C[2];
    f32 sp58[3];
    f32 sp68[3];
    M2C_UNK sp78[4];
    f32 *proj;
    f32 d0;
    f32 velX;
    f32 newSpeed;
    f32 drag;
    s32 i;
    s32 off;
    Rec_func_802A9950_temp_s4 *trail;
    u32 age;
    u32 edge;
    void *dst;
    void *velBase;
    void *velPtr;


    trail = arg0->mC;
    update_effect(arg0);
    if (M2C_FIELD((void *) (uintptr_t) ((arg0->m44 * 0x50) + M2C_FIELD(arg0->m8, s32 *, 8)), u8 *, 0x33) & 1) {
        arg0->m70 = (f32) (arg0->m70 - (gEffectFrameTimes.m4 * *(f32 *)0x21643C));
    }
    arg0->m84 = (f32) (arg0->m84 + arg0->m90);
    arg0->m88 = (f32) (arg0->m88 + arg0->m94);
    arg0->m8C = (f32) (arg0->m8C + arg0->m98);
    if (arg0->m50 & 2) {
        sp58[0] = arg0->m60 - arg0->m54;
        sp58[1] = arg0->m64 - arg0->m58;
        sp58[2] = arg0->m68 - arg0->m5C;
        *(F32x3 *)&sp68[0] = *(F32x3 *)&arg0->m6C;
        velBase = &arg0->m6C;
        velPtr = velBase;
        vec3_normalize(sp68);
        quat_from_vectors(sp68, sp58, &sp78);
        quat_limit_w(&sp78, 0.9992f);
        quat_rotate_vec(&sp78, sp68, velPtr);
        velX = arg0->m6C;
        drag = *(f32 *)0x216440;
        arg0->m6C = (f32) (velX * drag * M2C_FIELD(gWeaponSpawnDefs.m328, f32 *, 0x1C));
        arg0->m70 = (f32) (arg0->m70 * drag * M2C_FIELD(gWeaponSpawnDefs.m328, f32 *, 0x1C));
        arg0->m74 = (f32) (arg0->m74 * drag * M2C_FIELD(gWeaponSpawnDefs.m328, f32 *, 0x1C));
    }
    build_direction_matrix(&arg0->m6C, sp28);
    proj = (f32 *)&sp10;
    d0 = M2C_FIELD(&D_80036DC0, f32 *, 0) * sp28[0];
    *(f32 *)&sp10 = (d0 + (M2C_FIELD(&D_80036DC0, f32 *, 4) * sp28[1])) + (M2C_FIELD(&D_80036DC0, f32 *, 8) * sp28[2]);
    M2C_FIELD(proj, f32 *, 4) = (f32) ((M2C_FIELD(&D_80036DC0, f32 *, 0) * sp28[3]) + (M2C_FIELD(&D_80036DC0, f32 *, 4) * sp28[4]) + (M2C_FIELD(&D_80036DC0, f32 *, 8) * sp28[5]));
    { M2C_FIELD(proj, f32 *, 8) = (f32) ((M2C_FIELD(&D_80036DC0, f32 *, 0) * sp28[6]) + (M2C_FIELD(&D_80036DC0, f32 *, 4) * sp28[7]) + (M2C_FIELD(&D_80036DC0, f32 *, 8) * sp28[8])); }
    sp1C[1] = ((((Rec_func_802A9950___base_D_80036DCC *) (&D_80036DCC))->m0) * sp28[0]) + ((((Rec_func_802A9950___base_D_80036DCC *) (&D_80036DCC))->m4) * sp28[1]) + ((((Rec_func_802A9950___base_D_80036DCC *) (&D_80036DCC))->m8) * sp28[2]);
    sp1C[2] = ((((Rec_func_802A9950___base_D_80036DCC *) (&D_80036DCC))->m0) * sp28[3]) + ((((Rec_func_802A9950___base_D_80036DCC *) (&D_80036DCC))->m4) * sp28[4]) + ((((Rec_func_802A9950___base_D_80036DCC *) (&D_80036DCC))->m8) * sp28[5]);
    sp1C[3] = ((((Rec_func_802A9950___base_D_80036DCC *) (&D_80036DCC))->m0) * sp28[6]) + ((((Rec_func_802A9950___base_D_80036DCC *) (&D_80036DCC))->m4) * sp28[7]) + ((((Rec_func_802A9950___base_D_80036DCC *) (&D_80036DCC))->m8) * sp28[8]);
    if (trail != NULL) {
        edge = 0;
        for (; edge < 2U; edge++) {
            i = 4;
            off = 0x30;
            do {
                i -= 1;
                dst = (void *)(off + trail->edges[edge]);
                do { } while (0);
                *(F32x3 *)dst = ((F32x3 *)dst)[-1];
                do { off -= 0xC; } while (0);
            } while (i != 0);
            M2C_FIELD(trail->edges[edge], f32 *, 0) = M2C_FIELD(proj, f32 *, edge * 0xC) + arg0->m54;
            M2C_FIELD(trail->edges[edge], f32 *, 4) = (f32) (M2C_FIELD(proj, f32 *, edge * 0xC + 4) + arg0->m58);
            M2C_FIELD(trail->edges[edge], f32 *, 8) = (f32) (M2C_FIELD(proj, f32 *, edge * 0xC + 8) + arg0->m5C);
            age = trail->count[edge] + 1;
            trail->count[edge] = age;
            if (age >= 6U) {
                trail->count[edge] = 5;
            }
        }
    }
    newSpeed = arg0->m30 - gEffectFrameTimes.m4;
    arg0->m30 = newSpeed;
    if (newSpeed <= 0.0f) {
        arg0->m30 = 0.0f;
    }
    if (arg0->m30 <= 0.0f) {
        free_trail_buffer_and_retire_effect(arg0);
    }
}

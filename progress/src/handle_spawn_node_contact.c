/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

f32 sqrtf(f32, f32);              /* extern */
M2C_UNK build_euler_matrix(f32 *, M2C_UNK *);            /* extern */
M2C_UNK spawn_oriented_particle(void *, M2C_UNK *, f32 *, M2C_UNK *, M2C_UNK *, f32 *, f32); /* extern */
M2C_UNK play_sound_by_index(void *, M2C_UNK);             /* extern */
M2C_UNK run_contact_callback(void *, void *);              /* extern */
M2C_UNK record_contact_hit(s32, void *, void *);         /* extern */
extern M2C_UNK gParticleVelBase;

/**
 * Contact hook for a spawn/effect node: contact code 1 records a contact hit against the partner node,
 * code 2 runs the partner's contact callback, and code 0 spawns an oriented particle at the node's
 * position rotated by angles derived from the partner's rotation entry (the euler matrix built here is
 * discarded, as in the original). Unless the node's +0x50 flag bit 4 is already set it plays sound
 * index 0x36 (code 1) or 0x35 once and sets that bit; the node's +0x30 word is cleared at the end. The
 * do-while(0) wrappers and M2C_FIELD spellings are load-bearing for the byte match.
 */
void handle_spawn_node_contact(void *node, s32 contactCode, void *partner) {
    f32 scaleVec[3];
    f32 eulerAngles[3];
    char eulerMatrix[0x30];
    M2C_UNK soundIndex;
    f32 dirX;
    f32 dirZOrScale;
    void *rotationEntry;

    if (contactCode == 1) {
        partner = M2C_FIELD(partner, M2C_UNK **, 8);
        do { record_contact_hit(M2C_FIELD(partner, s32 *, 0x6C), partner, node); } while (0);
    } else if (contactCode == 2) {
        do { run_contact_callback(node, partner); } while (0);
        M2C_FIELD(node, s32 *, 0x30) = 0;
    } else if (contactCode == 0) {
        rotationEntry = M2C_FIELD(M2C_FIELD(partner, M2C_UNK **, 0), s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(partner, M2C_UNK **, 4), u16 *, 8) * 0x10);
        dirX = M2C_FIELD(rotationEntry, f32 *, 0);
        dirZOrScale = M2C_FIELD(rotationEntry, f32 *, 8);
        eulerAngles[0] = sqrtf(__builtin_sqrtf((dirX * dirX) + (dirZOrScale * dirZOrScale)), -M2C_FIELD(rotationEntry, f32 *, 4));
        eulerAngles[1] = sqrtf(-M2C_FIELD(rotationEntry, f32 *, 0), -M2C_FIELD(rotationEntry, f32 *, 8));
        eulerAngles[2] = 0;
        build_euler_matrix(eulerAngles, eulerMatrix);
        dirZOrScale = *(f32 *)0x216854;
        scaleVec[0] = dirZOrScale;
        scaleVec[2] = dirZOrScale;
        scaleVec[1] = 0;
        spawn_oriented_particle(node + 0x54, &gParticleVelBase, eulerAngles, &gParticleVelBase, &gParticleVelBase, scaleVec, *(f32 *)0x216858);
    }
    if (!(M2C_FIELD(node, u8 *, 0x50) & 4)) {
        if (contactCode == 1) {
            soundIndex = 0x36;
          play_sound_by_index(node, soundIndex);
        } else {
            soundIndex = 0x35;
          play_sound_by_index(node, soundIndex);
        }
        M2C_FIELD(node, u8 *, 0x50) = (u8) (M2C_FIELD(node, u8 *, 0x50) | 4);
    }
    M2C_FIELD(node, s32 *, 0x30) = 0;
}

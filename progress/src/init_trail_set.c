/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void *mem_block_alloc_zeroed(M2C_UNK, M2C_UNK, M2C_UNK);     /* extern */
f32 random_offset(f32);                             /* extern */
extern void *gTrailSet;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x18, 0x28, 0x2c], gap at: 0x1c. */
/**
 * Allocates the zeroed trail-effect state (0x3C10 bytes: header plus two groups of ten 0x300-byte
 * arms) and clears its frame counter. For each arm in group 0 it fills the angle vector with
 * random_offset(angleRange) (ROM float at 0x215CCC) and the spin vector with random_offset(spinRange)
 * (ROM float at 0x215CD0); spinZ points at the current arm's spin.z, so the -8..+0xC stores cover spin
 * then angle.
 */
void init_trail_set(void) {
    f32 spinRange;
    f32 angleRange;
    s32 armIndex;
    void *trailSet;
    void *spinZ;

    armIndex = 0;
    trailSet = mem_block_alloc_zeroed(0x3C10, 2, 0);
    spinZ = trailSet + 0x2E0;
    angleRange = *(f32 *)0x215CCC;
    spinRange = *(f32 *)0x215CD0;
    gTrailSet = trailSet;
    M2C_FIELD(trailSet, s32 *, 0) = 0;
    M2C_FIELD(trailSet, s32 *, 4) = 0;
    __repair_rows: {
        M2C_FIELD(spinZ, f32 *, 4) = random_offset(angleRange);
        M2C_FIELD(spinZ, f32 *, 8) = random_offset(angleRange);
        M2C_FIELD(spinZ, f32 *, 0xC) = random_offset(angleRange);
        M2C_FIELD(spinZ, f32 *, -8) = random_offset(spinRange);
        M2C_FIELD(spinZ, f32 *, -4) = random_offset(spinRange);
        M2C_FIELD(spinZ, f32 *, 0) = random_offset(spinRange);
        armIndex += 1;
        spinZ += 0x300;
    }
if (armIndex < 0xA) goto __repair_rows;
}


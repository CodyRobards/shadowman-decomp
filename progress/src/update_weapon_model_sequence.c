/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

s32 advance_weapon_model_sequence();
s32 func_8010B900();
s32 apply_weapon_model();
extern char gLevels[];
extern char gWeaponInfo[];
extern char gWeaponModelSeqTableHigh[];
extern char gWeaponModelSeqTableMid[];
extern char gWeaponModelSeqTableLow[];
extern s32 gLevelId;
extern void *gActor;

typedef struct { char pad[8]; s16 val; } S_209890;

/**
 * Weapon model sequencing for the player actor object: if the sequence is active and flag 2 is not yet
 * set, on level rows of kind 1 it applies the second weapon model early once the actor word at +0x5A
 * passes half the weapon duration; then it advances the sequence with the byte table chosen by that
 * word (>=0x50, >=0x3C, or below).
 */
void update_weapon_model_sequence(void *arg0) {
    char *__base_D_800273F8;
    char *__base_D_212078;
    s16 actorField5A;
    u16 flags;
    s32 halfWeaponDuration;

    flags = M2C_FIELD(arg0, u16 *, 0x50);
    if (!(flags & 2) && (M2C_FIELD(arg0, u16 *, 0x54) != 0)) {
        char *base = gLevels;
        if (((S_209890 *)(base + gLevelId * 0x34))->val == 1) {
            __base_D_212078 = gWeaponInfo;
            halfWeaponDuration = M2C_FIELD(((M2C_FIELD(gActor, u8 *, 0x40) * 0x6C) + __base_D_212078), u16 *, 6);
            if (M2C_FIELD(gActor, s16 *, 0x5A) < ((s32) ((s16) halfWeaponDuration + ((u32) (halfWeaponDuration << 0x10) >> 0x1F)) >> 1)) {
                M2C_FIELD(arg0, u16 *, 0x50) = (u16) (flags | 2);
                apply_weapon_model(M2C_FIELD(arg0, u8 *, 0x57));
            }
        }
        actorField5A = M2C_FIELD(gActor, s16 *, 0x5A);
        if (actorField5A >= 0x50) {
            __base_D_800273F8 = gWeaponModelSeqTableHigh;
            advance_weapon_model_sequence(arg0, (__base_D_800273F8));
            return;
        }
        if (actorField5A >= 0x3C) {
            advance_weapon_model_sequence(arg0, gWeaponModelSeqTableMid);
            return;
        }
        advance_weapon_model_sequence(arg0, gWeaponModelSeqTableLow);
    }
}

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

M2C_UNK apply_weapon_model(u8);                          /* extern */
M2C_UNK set_current_actor();                            /* extern */
M2C_UNK restore_current_actor();                            /* extern */
M2C_UNK force_play_actor_anim(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK prepare_mode_b_actor_weapon();                            /* extern */
extern s32 gLevelId;
extern void *gActor;
extern s8 gLevelActiveFlag;

/**
 * Actor weapon-attack setup, entered with the actor body in $a0 (no direct callers; reached through a
 * table). Binds the current actor, stores (gLevelId != 0) in gLevelActiveFlag, sets actor flag bits
 * +0x44 |= 0x20080 and +0x48 &= ~0x40, force-plays animation 0x12, then runs the mode-0xB weapon prep
 * helper at 0x8027DA08; for mode 0xB actors it also sets +0x48 |= 0x1000 and +0x44 |= 0x02000000.
 * Finally equips weapon models 0x27 and the actor's own weapon byte (+0x40) and restores the previous
 * current actor.
 */
void start_actor_weapon_attack(void) {
    s8 *levelFlag;
    void **actorSlot;
    set_current_actor();
    levelFlag = &gLevelActiveFlag;
    (*levelFlag) = 0;
    if (gLevelId != 0) {
        (*levelFlag) = 1;
    }
    actorSlot = &gActor;
    M2C_FIELD((*actorSlot), s32 *, 0x44) = (s32) (M2C_FIELD((*actorSlot), s32 *, 0x44) | 0x20080);
    M2C_FIELD((*actorSlot), s32 *, 0x48) = (s32) (M2C_FIELD((*actorSlot), s32 *, 0x48) & ~0x40);
    force_play_actor_anim(0x12, 0);
    prepare_mode_b_actor_weapon();
    if (M2C_FIELD((*actorSlot), u8 *, 0x38) == 0xB) {
        M2C_FIELD((*actorSlot), s32 *, 0x48) = (s32) (M2C_FIELD((*actorSlot), s32 *, 0x48) | 0x1000);
        M2C_FIELD((*actorSlot), s32 *, 0x44) = (s32) (M2C_FIELD((*actorSlot), s32 *, 0x44) | 0x02000000);
    }
    apply_weapon_model(0x27U);
    apply_weapon_model(M2C_FIELD((*actorSlot), u8 *, 0x40));
    restore_current_actor();
}


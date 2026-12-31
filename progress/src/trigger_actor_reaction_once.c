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

M2C_UNK func_80109DB4(M2C_UNK);                     /* extern */
M2C_UNK forward_actor_sound_command(M2C_UNK, void *, s32);        /* extern */
extern s32 gBody;
extern void *gActor;

/**
 * Runs the one-shot side effects for a completed actor reaction (called by start_actor_reaction,
 * play_actor_state_animation and process_actor_damage_reaction when the reaction finishes). Unless
 * flag bit 0x200 at actor+0x44 is already set: it calls the empty stub func_80109DB4(3) when the +0x5A
 * field is <= 0 and flag bit 2 at +0x48 is set, sends sound command 2 (forward_actor_sound_command, which forwards
 * to manage_actor_sound_node) for the actor unless its sound-class byte at +0x40 is 0x38, then sets
 * bit 0x200 so the trigger cannot repeat for this reaction.
 */
void trigger_actor_reaction_once(void) {
    if (!(M2C_FIELD(gActor, s32 *, 0x44) & 0x200)) {
        if ((M2C_FIELD(gActor, s16 *, 0x5A) <= 0) && (M2C_FIELD(gActor, s32 *, 0x48) & 2)) {
            func_80109DB4(3);
        }
        if (M2C_FIELD(gActor, u8 *, 0x40) != 0x38) {
            forward_actor_sound_command(2, gActor, gBody);
        }
        M2C_FIELD(gActor, s32 *, 0x44) = (s32) (M2C_FIELD(gActor, s32 *, 0x44) | 0x200);
    }
}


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

s32 play_sound_by_index();
s32 run_contact_callback();
s32 spawn_impact_particle_burst();
extern u8 gEffectBounced;

/**
 * Handles an impact contact event for an effect (called through a function
 * pointer, like handle_effect_contact_event). On contact type 2 it first
 * runs the contacting effect's callback; it then always spawns an impact
 * particle burst at the effect, clears the word at effect+0x30 unless
 * gEffectBounced is set, and, if bit 2 of the flags byte at +0x50 is not
 * yet set, plays sound 0x2A via play_sound_by_index and sets that bit so
 * the sound plays only on the first contact.
 */
void handle_impact_contact_event(void *effect, s32 contactType, void *contactingEffect) {
    if (contactType == 2) {
        run_contact_callback(effect, contactingEffect);
    }
    spawn_impact_particle_burst(effect);
    if (gEffectBounced == 0) {
        *(s32 *)((u8 *)effect + 0x30) = 0;
    }
    if (!(*(u8 *)((u8 *)effect + 0x50) & 4)) {
        play_sound_by_index(effect, 0x2A);
        *(u8 *)((u8 *)effect + 0x50) |= 4;
    }
}

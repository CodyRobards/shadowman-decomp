extern char D_21786C[];
void *spawn_effect_at(s32, s32, void *, s32, s32, s32);

/**
 * Spawns a child effect from the fixed spawn definition at D_21786C with the given position and
 * direction (spawn_effect_at with find=3, id=0), and when the spawn succeeds patches the new
 * SpawnNode: field24Value into the float at +0x24, field3CValue into the word at +0x3C, flagsByte into
 * the flags byte at +0x50, and timerValue (zero-extended from u16) as a float into both +0x2C and
 * +0x30. Called by update_smoke_actor, update_view_jitter_effect and update_burst_effect_object to attach a
 * secondary effect to a parent effect.
 */
void spawn_child_effect_with_fields(s32 position, s32 direction, f32 field24Value, s32 field3CValue, u16 timerValue, s32 flagsByte)
{
    void *childEffect;
    childEffect = spawn_effect_at(position, direction, D_21786C, 0, 3, 0);
    if (childEffect != NULL) {
        *(f32 *)((char *)childEffect + 0x24) = field24Value;
        *(s32 *)((char *)childEffect + 0x3C) = field3CValue;
        *(s8 *)((char *)childEffect + 0x50) = (s8)flagsByte;
        *(f32 *)((char *)childEffect + 0x2C) = (f32)(timerValue & 0xFFFF);
        *(f32 *)((char *)childEffect + 0x30) = (f32)(timerValue & 0xFFFF);
    }
}


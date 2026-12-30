typedef struct { f32 x, y, z; } Vec3f;
extern s32 gLevelId;
extern void set_flag(s32);
extern void register_spawn_at(Vec3f *v, s32 a);
extern s32 tick_countdown_timer(void *a);
extern void complete_state_transition(void *a);
extern void set_actor_active_flags(void *a);

/**
 * Actor spawn state machine (state field at +8), called through a dispatch table. State 1 registers
 * the spawn position (or, on level 0 with marker 0x24, sets flag 0x8C instead); state 2 waits for the
 * countdown timer, then activates the spawned object; state 3 completes the state transition. Returns
 * 1, or 1 immediately if there is no spawn entry.
 */
s32 update_delayed_spawn_sequence(char *actor) {
    char *spawnEntry = *(char **)(actor + 0xC);
    if (spawnEntry == 0) {
        return 1;
    }
{
    char *spawnObject = *(char **)(spawnEntry + 0x6C);
    Vec3f spawnPos;
    switch ((u32)(*(s32 *)(actor + 8))) {
    case 0:
        break;
    case 1:
        if (gLevelId == 0 && *(u8 *)(spawnObject + 0x40) == 0x24) {
            set_flag(0x8C);
        } else {
            spawnPos = **(Vec3f **)(spawnEntry + 0x6C);
            register_spawn_at(&spawnPos, 0x7F);
        }
        *(s32 *)(actor + 8) = 2;
        break;
    case 2:
        if (tick_countdown_timer(actor) != 0) {
            set_actor_active_flags(spawnObject);
            *(s32 *)(actor + 8) = 3;
        }
        break;
    case 3:
        complete_state_transition(actor);
        break;
    }
}
return 1;
}


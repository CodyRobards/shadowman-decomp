typedef struct { f32 x, y, z; } Vec3f;
extern void register_spawn_at(Vec3f *v, s32 a);
extern s32 tick_countdown_timer(void *a);
extern void complete_state_transition(void *a);
extern void queue_sound(s32 a, s32 b, s32 c);
extern void send_audio_sound_request(s32 a, s32 b, s32 c, s32 d);
extern void set_actor_active_flags(s32 a);

/**
 * Table-dispatched actor behaviour (no direct callers) driven by the state
 * word at self+8, always returning 1. With no linked object (self+0xC) it
 * does nothing. State 1 copies the spawn position (linked object +0x6C)
 * and registers the spawn with id 0x7F, advancing to state 2. State 2 waits
 * for tick_countdown_timer; when it fires, if the spawn object's flags at
 * +0x44 carry bits 0x10010000 it queues sound 0x65, sends an audio sound
 * request, and applies flag bits at +0x44/+0x48 via set_actor_active_flags, then
 * advances to state 4. State 3 completes the state transition. State 0
 * (and any other) is a no-op.
 */
s32 run_actor_spawn_state_sequence(char *self) {
    char *linkedObject = *(char **)(self + 0xC);
    if (linkedObject == 0) {
        return 1;
    }
{
    Vec3f *spawnPos = *(Vec3f **)(linkedObject + 0x6C);
    Vec3f spawnPosCopy;
    switch ((u32)(*(s32 *)(self + 8))) {
    case 0:
        break;
    case 1:
        spawnPosCopy = *spawnPos;
        register_spawn_at(&spawnPosCopy, 0x7F);
        *(s32 *)(self + 8) = 2;
        break;
    case 2:
        if (tick_countdown_timer(self) != 0) {
            if (*(s32 *)((char *)spawnPos + 0x44) & 0x10010000) {
                queue_sound(0x65, 0x3F, 0x7FFF);
                send_audio_sound_request(10, 0x38, 1, 0x7F);
                set_actor_active_flags(*(s32 *)(linkedObject + 0x6C));
            }
            *(s32 *)(self + 8) = 4;
        }
        break;
    case 3:
        complete_state_transition(self);
        break;
    }
}
return 1;
}

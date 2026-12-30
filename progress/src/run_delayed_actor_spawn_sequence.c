extern char gFrameTicks[];
typedef struct Q { char pad[0x1C]; f32 value1C; } Q;
typedef struct P { char pad[0x10]; Q *linked; } P;
typedef struct O2 {
    char pad[0x20];
    f32 f20;
    char pad24[0x44];
    P *p;
    s32 *sequence;
    char pad3[0xA];
    s16 state;
} O2;
typedef struct A { char pad[8]; O2 *node; } A;

extern s32 gPrevOverlayEffectAngle;
extern s32 gOverlayEffectAngle;
extern s32 gFrameCounters;
s32 play_sound_at(void *, s32, s32);
void stop_sound(s32);
void register_actor_spawn(O2 *, s32);

/**
 * Actor behaviour (dispatched through a table, no direct callers) that stages
 * a delayed spawn. It runs only when gOverlayEffectAngle has changed since
 * the last call (gPrevOverlayEffectAngle) and the node's state word is 1:
 * phase 0 sets the linked object's float at +0x1C to the constant at
 * 0x2030BC, arms a 0x168-tick countdown and starts sound 0x17B at the node's
 * +0x24 position, storing its handle; phase 1 counts down by the frame ticks
 * and, on expiry, zeroes that float, stops the sound and advances; phase 2
 * registers the actor spawn at the node's position with id 0x7F and writes
 * the phase back into the state word. The sequence words are
 * node->sequence[0] = phase, [1] = countdown, [2] = sound handle.
 */
void run_delayed_actor_spawn_sequence(A *entry) {
    O2 *node;
    Q *linked;
    s32 *sequence;
    u32 phase;
    if (gPrevOverlayEffectAngle == gOverlayEffectAngle) return;
    node = entry->node;
    gPrevOverlayEffectAngle = gOverlayEffectAngle;
    if (node->state == 0x7F) return;
    if (node->state != 1) return;
    sequence = node->sequence;
    linked = node->p->linked;
    phase = sequence[0];
    switch (phase) {
    case 0: {
        f32 startValue = *(f32 *)0x2030BC;
        sequence[0] = 1;
        sequence[1] = 0x168;
        linked->value1C = startValue;
        sequence[2] = play_sound_at(node->pad24, 0x7F, 0x17B);
        break;
    }
    case 1:
        sequence[1] -= *(s32 *)((s8 *)&gFrameTicks);
        if (sequence[1] < 0) {
            linked->value1C = 0;
            sequence[0] = 2;
            if (sequence[2] != 0) stop_sound(sequence[2]);
            sequence[2] = 0;
        }
        break;
    case 2:
        register_actor_spawn(node, 0x7F);
        node->state = phase;
        break;
    default:
        break;
    }
}

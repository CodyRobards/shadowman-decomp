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
extern s32 gPrevOverlayEffectAngle2;
extern s32 gOverlayEffectAngle;
extern s32 gFrameTicks;
void register_actor_spawn(O2 *, s32);

/**
 * Silent variant of run_delayed_actor_spawn_sequence (dispatched through a
 * table, no direct callers): runs only when gOverlayEffectAngle has changed
 * since the last call (gPrevOverlayEffectAngle2). State 0x7F zeroes the
 * linked object's float at +0x1C; state 0 sets the node's float at +0x20
 * from the constant at 0x2030C0; state 1 runs the delayed-spawn phases with
 * no sound - phase 0 sets that linked float from 0x2030C4 and arms a
 * 0x168-tick countdown, phase 1 counts down by gFrameTicks and zeroes the
 * float on expiry, phase 2 registers the actor spawn with id 0x7F and
 * writes the phase back into the state word.
 */
void run_silent_delayed_actor_spawn_sequence(A *entry) {
    O2 *node;
    Q *linked;
    s32 *sequence;
    u32 phase;

    if (gPrevOverlayEffectAngle2 == gOverlayEffectAngle) return;
    node = entry->node;
    gPrevOverlayEffectAngle2 = gOverlayEffectAngle;
    if (node->state == 0x7F) {
        linked = node->p->linked;
        linked->value1C = 0;
    } else if (node->state == 0) {
        node->f20 = *(f32 *)0x2030C0;
    } else if (node->state == 1) {
        sequence = node->sequence;
        linked = node->p->linked;
        phase = sequence[0];
        switch (phase) {
        case 0: {
            f32 startValue = *(f32 *)0x2030C4;
            sequence[0] = 1;
            sequence[1] = 0x168;
            linked->value1C = startValue;
            break;
        }
        case 1:
            sequence[1] -= gFrameTicks;
            if (sequence[1] < 0) {
                linked->value1C = 0;
                sequence[0] = 2;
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
}

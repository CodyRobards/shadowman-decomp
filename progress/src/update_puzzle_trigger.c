/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern int gFrameTicks;
s32 play_sound();
s32 find_free_entity_slot();
s32 flag_is_set();
extern s32 D_8002D4B4;
extern s32 gActiveModelId;
extern void **gObjectListHeads;
extern char gFrameCounters[];
extern void *gCurrentLevel;
extern s32 gFrameCount;
extern void *gEntityPool;

/**
 * State machine driving a puzzle trigger. In state 0 it scans the object list for the nearest shape
 * that pairs with its own (0x160 with 0x163, or 0x161 with 0x162), latches it as the target, then
 * reads its saved phase and tests game flags 0x72-0x79 to arm (state 3) or fire (state 4, marking the
 * target and notifying a linked object). In state 1 it counts activations, playing sound 0x1BF, until
 * the count reaches 3 and then advances to state 2. In states 2-4 it spawns a type-6 projectile from
 * the entity pool aimed at the latched target and ages it with the frame timer, moving 2 to 3 once the
 * timer
 */
void update_puzzle_trigger(void *trigger) {
    u32 shapeB;
    s32 shapeA;
    f32 dz;
    f32 tz;
    f32 cy;
    f32 cx;
    f32 zero;
    f32 dx;
    f32 distSq;
    f32 best;
    s16 need;
    s16 myShape;
    s32 slot;
    s32 st;
    s32 phase;
    s32 timer;
    void *puzzle;
    void *state;
    void *target;
    void *target2;
    void *node;
    void *obj;
    void *shot;

    puzzle = M2C_FIELD(trigger, void **, 8);
    state = M2C_FIELD(puzzle, void **, 0x6C);
    st = M2C_FIELD(state, s32 *, 0);
    best = 0.0f;
    switch (st) {
    case 0:
        M2C_FIELD(state, s32 *, 0xC) = (s32) M2C_FIELD(puzzle, s16 *, 0x7A);
        M2C_FIELD(puzzle, s16 *, 0x7A) = 0;
        node = *(void **)gObjectListHeads[M2C_FIELD(puzzle, s8 *, 0x71)];
        M2C_FIELD(state, void **, 0x14) = NULL;
        if (node != NULL) {
            shapeA = 0x161;
            shapeB = 0x162;
            do {
                if ((M2C_FIELD(node, s32 *, 0x18) == 2) && (((myShape = M2C_FIELD(trigger, s16 *, 0x14), obj = M2C_FIELD(node, void **, 8), (myShape == 0x160)) && (M2C_FIELD(node, s16 *, 0x14) == 0x163)) || ((myShape == 0x161) && (M2C_FIELD(node, s16 *, 0x14) == 0x162))) && ((dx = M2C_FIELD(puzzle, f32 *, 0x24) - M2C_FIELD(obj, f32 *, 0x24), dz = M2C_FIELD(puzzle, f32 *, 0x2C) - M2C_FIELD(obj, f32 *, 0x2C), distSq = (dx * dx) + (dz * dz), (M2C_FIELD(state, void **, 0x14) == NULL)) || (distSq < best))) {
                    M2C_FIELD(state, void **, 0x14) = obj;
                    best = distSq;
                }
                node = M2C_FIELD(node, void **, 0);
            } while (node != NULL);
        }
        M2C_FIELD(state, void **, 0x10) = NULL;
        M2C_FIELD(state, s32 *, 8) = 0;
        M2C_FIELD(state, s32 *, 0) = 1;
        phase = M2C_FIELD(state, s32 *, 0xC);
        M2C_FIELD(state, s32 *, 4) = (s32) ((M2C_FIELD(trigger, s16 *, 0x14) != 0x160) * 2);
        switch (phase) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            if (flag_is_set(0x76) != 0) {
                M2C_FIELD(state, s32 *, 8) = 0xFF;
                if (flag_is_set(0x77) != 0) {
                    target = M2C_FIELD(state, void **, 0x14);
                    M2C_FIELD(target, u16 *, 0x7E) |= 0x400;
                    M2C_FIELD(M2C_FIELD(state, void **, 0x14), s16 *, 0x78) = 1;
                    M2C_FIELD(state, s32 *, 0) = 4;
                    M2C_FIELD(M2C_FIELD(puzzle, void **, 0x68), s32 *, 0xC) = 2;
                    return;
                }
                goto state3;
            }
            return;
        case 1:
            if (flag_is_set(0x72) != 0) {
                M2C_FIELD(state, s32 *, 8) = 0xFF;
                if (flag_is_set(0x78) != 0) {
                    target2 = M2C_FIELD(state, void **, 0x14);
                      M2C_FIELD(target2, u16 *, 0x7E) |= 0x400;
                      M2C_FIELD(M2C_FIELD(state, void **, 0x14), s16 *, 0x78) = 1;
                      M2C_FIELD(state, s32 *, 0) = 4;
                      return;
                }
                M2C_FIELD(state, s32 *, 0) = 3;
            }
            return;
        case 2:
            if ((flag_is_set(0x73) != 0) && (flag_is_set(0x74) != 0) && (flag_is_set(0x75) != 0)) {
                M2C_FIELD(state, s32 *, 8) = 0xFF;
                if (flag_is_set(0x79) != 0) {
                    target2 = M2C_FIELD(state, void **, 0x14);
                    M2C_FIELD(target2, u16 *, 0x7E) |= 0x400;
                    M2C_FIELD(M2C_FIELD(state, void **, 0x14), s16 *, 0x78) = 1;
                    M2C_FIELD(state, s32 *, 0) = 4;
                    return;
                }
state3:
                M2C_FIELD(state, s32 *, 0) = 3;
                return;
            }
            if (flag_is_set(0x73) != 0) {
                M2C_FIELD(state, s32 *, 4) += 1;
            }
            if (flag_is_set(0x74) != 0) {
                M2C_FIELD(state, s32 *, 4) += 1;
            }
            if (flag_is_set(0x75) != 0) {
                M2C_FIELD(state, s32 *, 4) += 1;
                return;
            }
            break;
        }
        break;
    case 1:                                         /* switch 1 */
        need = M2C_FIELD(puzzle, s16 *, 0x7A);
        if (need == 3) {
            if ((u32) (D_8002D4B4 - 1) < 3U) {
                M2C_FIELD(state, s32 *, 4) += 1;
                play_sound(0x1BF, puzzle + 0x24, 0);
                if (M2C_FIELD(state, s32 *, 4) == need) {
                    M2C_FIELD(M2C_FIELD(puzzle, void **, 0x68), s32 *, 0xC) = 2;
                    M2C_FIELD(state, s32 *, 0) = 2;
                }
            }
            M2C_FIELD(puzzle, s16 *, 0x7A) = 0;
            return;
        }
        break;
    case 2:
    case 3:
    case 4:
        shot = M2C_FIELD(state, void **, 0x10);
        if ((M2C_FIELD(puzzle, s8 *, 0x71) == gActiveModelId) && (gEntityPool == M2C_FIELD(gCurrentLevel, s32 *, 0x10)) && ((shot == NULL) || (M2C_FIELD(shot, s32 *, 0x2C) != trigger))) {
            slot = find_free_entity_slot();
            if (slot != -1) {
                zero = *(f32 *)0x203820;
                shot = gEntityPool + (slot * 0x5C);
                M2C_FIELD(state, void **, 0x10) = shot;
                M2C_FIELD(shot, void **, 0x2C) = trigger;
                M2C_FIELD(shot, f32 *, 0x18) = zero;
                M2C_FIELD(shot, f32 *, 0x48) = zero;
                M2C_FIELD(shot, f32 *, 0x20) = (f32) M2C_FIELD(shot, f32 *, 4);
                M2C_FIELD(shot, f32 *, 0x24) = (f32) M2C_FIELD(shot, f32 *, 8);
                M2C_FIELD(shot, f32 *, 0x28) = (f32) M2C_FIELD(shot, f32 *, 0xC);
                M2C_FIELD(shot, f32 *, 4) = (f32) M2C_FIELD(M2C_FIELD(state, void **, 0x14), f32 *, 0x24);
                M2C_FIELD(shot, f32 *, 8) = (f32) (M2C_FIELD(M2C_FIELD(state, void **, 0x14), f32 *, 0x28) + *(f32 *)0x203824);
                cy = *(f32 *)0x203828;
                cx = *(f32 *)0x20382C;
                tz = (f32) M2C_FIELD(M2C_FIELD(state, void **, 0x14), f32 *, 0x2C);
                M2C_FIELD(shot, s16 *, 0) = 6;
                M2C_FIELD(shot, f32 *, 0x10) = cx;
                M2C_FIELD(shot, f32 *, 0x14) = cy;
                M2C_FIELD(shot, s8 *, 0x1C) = 0;
                M2C_FIELD(shot, u8 *, 0x1D) = 0xFF;
                M2C_FIELD(shot, s8 *, 0x1E) = 0;
                M2C_FIELD(shot, f32 *, 0xC) = tz;
            }
        }
        if (shot != NULL) {
            M2C_FIELD(shot, s32 *, 0x30) = (s32) (gFrameCount + 1);
            if (M2C_FIELD(state, s32 *, 0) == 2) {
                timer = M2C_FIELD(state, s32 *, 8) + gFrameTicks;
                M2C_FIELD(state, s32 *, 8) = timer;
                if (timer >= 0x100) {
                    M2C_FIELD(state, s32 *, 8) = 0xFF;
                    M2C_FIELD(state, s32 *, 0) = 3;
                }
                M2C_FIELD(shot, u8 *, 0x1D) = (u8) M2C_FIELD(state, u8 *, 0xB);
            }
        }
        break;
    }
}

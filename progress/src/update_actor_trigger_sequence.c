extern s32 gFrameCounters[]; /* [1] is the per-frame tick delta subtracted from timers */
extern void play_sound(s32, void *, s32);
typedef struct { f32 x, y, z; } Vec3;
/* Per-object sequence state pointed to by the actor at +0x6C: current stage
 * and a countdown timer (set to 100 when a trigger advances the stage). */
typedef struct { s32 stage; s32 timer; } SequenceState;
/* Actor object: world position at +0x24 (used for sound distance), a pointer
 * to a shared stage counter at +0x68, sequence state at +0x6C, and the
 * trigger latch at +0x7A that other code sets to 1 to advance a stage. */
typedef struct { u8 pad_00[0x24]; Vec3 position; u8 pad_30[0x38]; s32 *stageCounter; SequenceState *sequence; u8 pad_70[0xA]; s16 trigger; } ActorObj;
typedef struct { u8 pad_00[8]; ActorObj *actor; } ActorEntry;

/**
 * Steps one actor object's trigger/timer sequence through stages 0-5
 * (stage 6 is done: the neighbouring update_linked_actor_sound waits for
 * this object's state to reach 6). Stage 0 arms stage 1; each trigger
 * (actor->trigger == 1) advances to the next stage and restarts a 100-tick
 * timer. While the timer runs it counts down by the frame tick delta and
 * calls play_sound(-1, ...) when it expires; once expired, stages 2, 3 and 5
 * increment the shared *stageCounter up to 2, 4 and 6 respectively, and
 * stage 5 finishes by entering stage 6 and playing sound 0xE0 at the
 * actor. Stage 4 only counts its timer down and then repeats its
 * play_sound(-1, ...) call. Dispatch goes through the ROM jump table
 * jtbl_202E18, kept as found. (play_sound(-1, ...) returns immediately in
 * play_sound, whose (u16)sound check rejects 0xFFFF.)
 */
void update_actor_trigger_sequence(ActorEntry *entry) {
    static void *cases[] = {
        &&case_0, &&case_1, &&case_2, &&case_3, &&case_4, &&case_5
    };
    ActorObj *actor = entry->actor;
    SequenceState *sequence = actor->sequence;
    s32 *stageCounter = actor->stageCounter;

    if ((u32)sequence->stage >= 6) {
        return;
    }
    goto *(void *)jtbl_202E18[sequence->stage];

case_0:
    actor->trigger = 0;
    sequence->stage = 1;
    return;
case_1:
    if (actor->trigger == 1) {
        sequence->stage = 2;
        actor->trigger = 0;
        sequence->timer = 100;
    }
    return;
case_2:
    if (sequence->timer > 0) {
        sequence->timer -= gFrameCounters[1];
        if (sequence->timer <= 0) {
            play_sound(-1, &actor->position, 0);
        }
    } else {
        if (*stageCounter < 2) {
            (*stageCounter)++;
        }
        if (actor->trigger == 1) {
            sequence->stage = 3;
            actor->trigger = 0;
            sequence->timer = 100;
        }
    }
    return;
case_3:
    if (sequence->timer > 0) {
        sequence->timer -= gFrameCounters[1];
        if (sequence->timer <= 0) {
            play_sound(-1, &actor->position, 0);
        }
    } else {
        if (*stageCounter < 4) {
            (*stageCounter)++;
        }
        if (actor->trigger == 1) {
            sequence->stage = 5;
            sequence->timer = 100;
            actor->trigger = 0;
        }
    }
    return;
case_4:
    if (sequence->timer > 0) {
        sequence->timer -= gFrameCounters[1];
    } else {
        sequence->stage = 4;
        play_sound(-1, &actor->position, 0);
    }
    return;
case_5:
    if (*stageCounter < 6) {
        (*stageCounter)++;
    } else {
        sequence->stage = 6;
        play_sound(0xE0, &actor->position, 0);
    }
}

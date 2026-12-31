typedef struct { unsigned char pad_0[8]; void *obj; } Rec0;
typedef struct { unsigned char pad_0[12]; f32 initialTimer; f32 timer; f32 f_14; unsigned char pad_18[98]; s16 state; s16 soundId; } Obj;

extern s32 sound_effect_suppression_active(void);
extern void sprintf(void *, void *, s16);
extern void load_sound_by_name(s32, void *, s32, s32);
extern void register_spawn_at(void *, s32);
extern s32 abs(s32);
extern f32 gFrameDelta;
extern s32 gUpdateFlags;
extern s32 gSwayClock;
extern s32 gSwayClockMark;
extern u8 D_201D7C[];

/**
 * Actor behaviour for a timed sound trigger (called through the behaviour
 * table with an entry whose +8 word points at the actor). In state 1 the
 * actor's timer counts down by the frame delta; when it expires (and the
 * music/time check sound_effect_suppression_active passes) the actor registers its position
 * (+0x24) as a spawn point, formats its sound name from soundId, plays that
 * sound and finishes (state -3). In the idle states, once at least 13 sway
 * ticks have elapsed since the saved sway-clock mark and the timer has moved
 * from its initial value, it finishes the same way without playing the sound.
 */
void update_actor_sound_trigger(Rec0 *entry) {
    char soundName[0x100];
    Obj *actor;
    s32 ticksSinceMark;

    if (gUpdateFlags & 1) {
        actor = (Obj *)entry->obj;
        if (actor->state == 1) {
            actor->timer = actor->timer - gFrameDelta;
            actor->state = 0;
            gSwayClockMark = gSwayClock;
            if (actor->timer <= 0.0f) {
                {
                    f32 cur = actor->f_14;
                    f32 v = *(f32 *)0x201DA8;
                    if (cur != v) {
                        if (sound_effect_suppression_active() == 0) {
                            actor->state = -3;
                            register_spawn_at((u8 *)actor + 0x24, 0);
                            sprintf(soundName, D_201D7C, actor->soundId);
                            load_sound_by_name(0, soundName, 1, 0x7F);
                            actor->f_14 = v;
                        }
                    }
                }
            }
        } else if (actor->state != -3) {
            ticksSinceMark = abs(gSwayClock - gSwayClockMark);
            if (ticksSinceMark >= 0xD && actor->timer != actor->initialTimer) {
                actor->state = -3;
                register_spawn_at((u8 *)actor + 0x24, 0);
                actor->f_14 = *(f32 *)0x201DAC;
            }
        }
    }
}

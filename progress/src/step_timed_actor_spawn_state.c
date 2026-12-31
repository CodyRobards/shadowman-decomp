extern int tick_countdown_timer(void *);
extern void complete_state_transition(void *);
extern void register_actor_spawn(void *, int);
extern void send_audio_sound_request(int, int, int, int);
extern void play_sound(int, void *, int);
extern void advance_object_animation(void *);

/**
 * One tick of a timed actor spawn state machine (always returns 1, called through a table). State 1
 * waits for tick_countdown_timer to expire, then: sets the actor object's animation state (at +0x68)
 * word +0xC to 2 and registers the spawn, plays a sound chosen by the model id at
 * *(actorObject+0x88)+0x14 (0x174 = sound -1, 0x1AB = audio request plus sound 0x15A, 0x1AC = silent),
 * advances the object animation, and moves to state 3. State 3 calls complete_state_transition; states
 * 0 and 2 do nothing.
 */
int step_timed_actor_spawn_state(void *step) {
    char *actorObject;
    int *animState;
    switch ((u32)(*(int *)((char *)step + 8))) {
    case 1:
        if (tick_countdown_timer(step) != 0) {
            actorObject = *(char **)((char *)step + 0xC);
            animState = *(int **)(actorObject + 0x68);
            if (animState != 0) {
                animState[3] = 2;
                register_actor_spawn(actorObject, 0x7F);
            }
            switch (*(short *)(*(char **)(actorObject + 0x88) + 0x14)) {
            case 0x174:
                play_sound(-1, actorObject + 0x24, 0);
                break;
            case 0x1AB:
                send_audio_sound_request(0, 0xB, 1, 0x7F);
                play_sound(0x15A, actorObject + 0x24, 0);
                break;
            case 428:
                break;
            }
            advance_object_animation(actorObject);
            *(int *)((char *)step + 8) = 3;
        }
        break;
    case 0:
    case 2:
        break;
    case 3:
        complete_state_transition(step);
        break;
    }
    return 1;
}


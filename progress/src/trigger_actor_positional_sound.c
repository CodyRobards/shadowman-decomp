typedef struct { int state; int handle; } Inner;
typedef struct { char pad[0x8]; int a; } Dummy;
extern int flag_is_set(int);
extern void advance_actor_sequence(void *);
extern int play_sound_at(void *, int, int);

/**
 * Actor behaviour callback (called through the behaviour table): on the first step it seeds its state
 * from the actor's behaviour id (+0x7A) plus one and clears that id. Once flag 0xA7 is set, states 1-3
 * end by advancing the actor sequence and starting the positional sound chosen by the state (1: none,
 * 2: invalid id -1 so no handle, 3: sound 0x166 at the actor position), storing the sound handle in
 * the state block and moving to the finished state 4.
 */
void trigger_actor_positional_sound(void *entry) {
    char *actor = *(char **)((char *)entry + 8);
    int *soundState = *(int **)(actor + 0x6C);
    if (soundState[0] == 0) {
        soundState[0] = *(short *)(actor + 0x7A) + 1;
        *(short *)(actor + 0x7A) = 0;
    }
    if (flag_is_set(0xA7) != 0) {
        switch (soundState[0]) {
        case 1:
            soundState[0] = 4;
            advance_actor_sequence(entry);
            soundState[1] = 0;
            break;
        case 2:
            soundState[0] = 4;
            advance_actor_sequence(entry);
            soundState[1] = play_sound_at(actor + 0x24, 0x7F, -1);
            break;
        case 3:
            soundState[0] = 4;
            advance_actor_sequence(entry);
            soundState[1] = play_sound_at(actor + 0x24, 0x7F, 0x166);
            break;
        }
    }
}


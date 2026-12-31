extern void play_sound(int, void *, int);

/**
 * Updates an object's contact state words, called through a function pointer. It takes the object
 * pointer stored at effect+8 and the state-word array pointed to at object+0x6C, and sets stateInts[0]
 * from whether the s16 at object+0x7A is non-zero. When that flag is set it marks subState[3] = 1
 * (subState is the record at object+0x68): if subState[0] is 0x14 and stateInts[2] is pending, it
 * plays sound 0x191 at the object's position (object+0x24) and clears the pending word; if subState[0]
 * is 0xE it sets stateInts[2] = 1 and clears stateInts[3].
 */
void update_object_contact_state(void *effect) {
    char *object = *(char **)((char *)effect + 8);
    int *stateInts = *(int **)(object + 0x6C);
    int *subState;
    int stateId;
    stateInts[0] = *(s16 *)(object + 0x7A) != 0;
    if (stateInts[0] != 0) {
        subState = *(int **)(object + 0x68);
        stateId = subState[0];
        subState[3] = 1;
        if (stateId == 0x14) {
            if (stateInts[2] != 0) {
                play_sound(0x191, object + 0x24, 0);
                stateInts[2] = 0;
            }
        } else if (stateId == 0xE) {
            stateInts[2] = 1;
            stateInts[3] = 0;
        }
    }
}


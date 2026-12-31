extern char *gActor;
/**
 * Returns 1 when the current actor (gActor) has mode byte +0x3C == 3 and the word/pointer at +0x10 is
 * nonzero, else 0. Its only caller, the actor state machine's state 4, uses this as its 'ready' gate
 * for advancing toward state 0x15.
 */
int current_actor_mode3_and_ptr_set(void) {
    if (*(int *)(gActor + 0x10) != 0 && *(unsigned char *)(gActor + 0x3C) == 3) return 1;
    return 0;
}


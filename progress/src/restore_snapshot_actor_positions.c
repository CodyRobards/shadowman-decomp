/**
 * Restores snapshotted actors (up to 8) after a level transition: for each non-null actor pointer in
 * the snapshot slots at +4, writes self's position (+0x24) plus that slot's delta vector (+0x24 array)
 * into the actor's position at +0x24. Inverse of snapshot_transition_actors.
 */
void restore_snapshot_actor_positions(void *self, void *snapshot) {
    s32 slotIndex;
    char *slotBase;
    char *delta;
    char *actor;
    delta = snapshot;
    slotIndex = 0;
    slotBase = snapshot;
loop:
    actor = *(char **)(slotBase + 4);
    if (actor != NULL) {
do {
        *(f32 *)(actor + 0x24) = *(f32 *)(self + 0x24) + *(f32 *)(delta + 0x24);
        actor = *(char **)(slotBase + 4);
        *(f32 *)(actor + 0x28) = *(f32 *)(self + 0x28) + *(f32 *)(delta + 0x28);
        actor = *(char **)(slotBase + 4);
        *(f32 *)(actor + 0x2C) = *(f32 *)(self + 0x2C) + *(f32 *)(delta + 0x2C);
} while (0);
}
    delta += 0xC;
    slotBase += 4;
    slotIndex++;
    if (slotIndex < 8) goto loop;
}


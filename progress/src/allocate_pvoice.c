/* adapted from similar verified C in _allocatePVoice in V-RALLY-PAL (matched), with its names changed by decompdecomp */
s32 alLink();
s32 alUnlink();

/* Picks a voice for a new note from the pool at `pool`. A free voice from the list at +0x14,
 * or else the list at +0x4, is moved onto the active list at +0xC and returned in *voiceOut.
 * If both are empty, scans the active list for an idle voice (+0xD8 == 0) whose wave priority
 * (+0x16 of its wave at +8) is no greater than `prio` and returns the one with the lowest
 * priority. Returns 1 when a voice was picked from the active list, 0 otherwise. */
/**
 * Pick a voice for a new note from the pool: take a free voice from the list at pool+0x14, or else the
 * list at pool+0x4, move it onto the active list at pool+0xC and return it in *voiceOut. If both are
 * empty, scan the active list for an idle voice (offset +0xD8 = 0) whose wave priority (wave at +8,
 * priority at +0x16) is no greater than the requested priority, keeping the lowest-priority one;
 * priority is tightened as candidates are found. Returns 1 only when a voice was taken from the active
 * list, 0 otherwise.
 */
s32 allocate_pvoice(u8 *pool, void **voiceOut, s16 priority)
{
    s32 pickedFromActive = 0;
    void *voice;

    voice = *(void **)(pool + 0x14);
    if (voice == NULL) {
        voice = *(void **)(pool + 0x4);
    }
    if (voice != NULL) {
        *voiceOut = voice;
        alUnlink(voice);
        alLink(voice, pool + 0xC);
    } else {
        voice = *(void **)(pool + 0xC);
        while (voice != NULL) {
            if (priority >= *(s16 *)(*(u8 **)((u8 *)voice + 8) + 0x16) && *(s32 *)((u8 *)voice + 0xD8) == 0) {
                *voiceOut = voice;
                pickedFromActive = 1;
                priority = *(u16 *)(*(u8 **)((u8 *)voice + 8) + 0x16);
            }
            voice = *(void **)voice;
        }
    }
    return pickedFromActive;
}


void stop_sound_voice(s8);
void move_node_to_list_tail(s32, s32);
extern s32 gObjectListHeads;

/**
 * Stops a positional sound node (same block as the inaudible branch in update_positional_sound): if
 * the playing flag (0x800000 in the flags word at node+0xC) is set, it stops the voice whose id is the
 * low byte of that word, clears the playing flag, and — unless the type field (bits 16..22) is 0x7F,
 * meaning the node belongs to no list — moves the node to the tail of its per-type list from
 * gObjectListHeads.
 */
void stop_positional_sound(s32 node) {
    s32 *soundState = (s32 *)(node + 8);
    s32 clearedFlags;

    if (soundState[1] & 0x800000) {
        stop_sound_voice(((s8 *)soundState)[4]);
        clearedFlags = soundState[1] & 0xFF7FFFFF;
        soundState[1] = clearedFlags;
        if ((clearedFlags & 0x7F0000) != 0x7F0000) {
            move_node_to_list_tail(node, *(s32 *)(gObjectListHeads + (((s32)(clearedFlags << 9) >> 25) * 4)));
        }
    }
}

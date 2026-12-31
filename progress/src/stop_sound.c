typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;

M2C_UNK stop_sound_voice(s32);
M2C_UNK unlink_and_free_list_node(void *);

/**
 * Stops a sound list node (NULL is a no-op): if the word at +0x18 is 0x10 and bit 0x800000 of the word
 * at +0xC is set, stops the voice whose id is the byte at +0xC, then unlinks and frees the node.
 * Callers clear their handle to it afterwards.
 */
void stop_sound(s8 *soundNode) {
    s8 *voiceWord;

    if (soundNode != NULL) {
        voiceWord = soundNode + 8;
        if (*(s32 *)(soundNode + 0x18) == 0x10 && (*(s32 *)(voiceWord + 4) & 0x800000)) {
            stop_sound_voice(*(s8 *)(voiceWord + 4));
        }
        unlink_and_free_list_node(soundNode);
    }
}

void *__alloc_param(void);

/**
 * Nintendo AL audio-library call: sets a voice's pitch. If the voice's
 * internal struct (at voice+8) exists, allocates a parameter block and
 * fills it with the summed base value (driver+0x1C plus internal+0xD8)
 * at +4, type 7 (SET_PITCH) at +8, the pitch float at +0xC, and 0 at +0;
 * then dispatches command 3 (ADD_UPDATE) through the handler at
 * internal+0xC (+8 function pointer) with the parameter block.
 */
void alSynSetPitch(char *driver, char *voice, f32 pitch) {
    char *param;
    char *handler;
    if (*(char **)(voice + 8) != NULL) {
        param = __alloc_param();
        if (param != NULL) {
            *(s32 *)(param + 4) = *(s32 *)(driver + 0x1C) + *(s32 *)(*(char **)(voice + 8) + 0xD8);
            *(s16 *)(param + 8) = 7;
            *(f32 *)(param + 0xC) = pitch;
            *(s32 *)(param + 0) = 0;
            handler = *(char **)(*(char **)(voice + 8) + 0xC);
            (*(s32 (**)(char *, s32, char *))(handler + 8))(handler, 3, param);
        }
    }
}

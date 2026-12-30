typedef struct {
    void *position;
    u32 reserved0 : 8;
    u32 reserved1 : 1;
    u32 soundGroup : 7;
    u32 soundId : 16;
} SoundTaskData;
typedef struct {
    u8 taskHeader[8];
    SoundTaskData data;
} SoundTaskNode;
SoundTaskNode *create_task(s32, s32, s32, u8 *, s32);
s32 *get_sound_group_list_heads(void);
extern u8 D_1096B0[];
extern s32 gDefaultListHead;
extern s32 gSoundGroupIndex;
extern u8 gCurrentSoundGroup;

/**
 * Queue a positional sound for playing: create a sound task node on the
 * current sound group's task list (or the default list head when no group
 * is selected, gSoundGroupIndex == -1), fill it with the sound position,
 * the sound id and the current sound group, and return the node as a
 * handle. Returns NULL when the id is out of range (>= 0x1FF) or there is
 * no position. The middle argument is unused (callers pass 0x7F).
 */
SoundTaskNode *play_sound_at(void *position, s32 unusedParam, u16 soundId) {
    SoundTaskNode *node;
    SoundTaskData *data;

    if (soundId >= 0x1FF || position == 0) {
        return NULL;
    }
    if (gSoundGroupIndex == -1) {
        node = create_task(gDefaultListHead, 0, 0, D_1096B0, 0x10);
    } else {
        node = create_task(get_sound_group_list_heads()[gSoundGroupIndex], 0, 0, D_1096B0, 0x10);
    }
    data = &node->data;
    data->position = position;
    data->reserved0 = 0;
    data->reserved1 = 0;
    data->soundId = soundId;
    data->soundGroup = gCurrentSoundGroup;
    return node;
}

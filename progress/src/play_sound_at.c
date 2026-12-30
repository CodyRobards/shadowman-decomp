typedef struct {
    s32 obj;
    u32 a : 8;
    u32 b : 1;
    u32 c : 7;
    u32 id : 16;
} Data9918;
typedef struct {
    u8 hdr[8];
    Data9918 data;
} Node9918;
Node9918 *create_task(s32, s32, s32, u8 *, s32);
s32 *get_sound_group_list_heads(void);
extern u8 D_1096B0[];
extern s32 gDefaultListHead;
extern s32 gSoundGroupIndex;
extern u8 gCurrentSoundGroup;

Node9918 *play_sound_at(s32 arg0, s32 arg1, u16 arg2) {
    Node9918 *node;
    Data9918 *data;

    if (arg2 >= 0x1FF || arg0 == 0) {
        return NULL;
    }
    if (gSoundGroupIndex == -1) {
        node = create_task(gDefaultListHead, 0, 0, D_1096B0, 0x10);
    } else {
        node = create_task(get_sound_group_list_heads()[gSoundGroupIndex], 0, 0, D_1096B0, 0x10);
    }
    data = &node->data;
    data->obj = arg0;
    data->a = 0;
    data->b = 0;
    data->id = arg2;
    data->c = gCurrentSoundGroup;
    return node;
}


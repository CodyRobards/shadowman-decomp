/* identical to find_model_index_at_position (matched), with its names changed by decompdecomp */
typedef struct { char pad[0xC]; char *list; char pad2[0x12]; s16 count; } Hdr;
s32 point_inside_box(f32, f32, f32, void*);
extern Hdr *gCurrentLevel;

s16 func_802736D4(f32 arg0, f32 arg1, f32 arg2) {
    char *p;
    s32 res;
    s32 i;

    res = -1;
    p = gCurrentLevel->list;
    for (i = 0; i < gCurrentLevel->count; i++) {
        if (*(s16 *)p == 0 && point_inside_box(arg0, arg1, arg2, p + 4) != 0) {
            res = *(s16 *)(p + 2);
        }
        p += 0x1C;
    }
    return res;
}


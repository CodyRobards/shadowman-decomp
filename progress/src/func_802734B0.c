typedef struct { char pad[0xC]; char *list; char pad2[0x12]; s16 count; } Hdr_802734B0;
extern Hdr_802734B0 *gCurrentLevel;
extern s32 gActiveModelId;
extern s32 gObjectList;
s32 set_active_model(s32, s8, s32);
s32 point_inside_box(f32, f32, s32, void *);

s32 func_802734B0(f32 *arg0) {
    char *p;
    s32 i;
    s8 id;

    id = ((s8 *)arg0)[0x71];
    if (id == gActiveModelId) return 1;
    if (set_active_model(gObjectList, id, 2) != 0) {
        p = gCurrentLevel->list;
        for (i = 0; i < gCurrentLevel->count; i++) {
            if (*(s16 *)p == 5 && point_inside_box(arg0[0], arg0[1], ((s32 *)arg0)[2], p + 4) != 0) {
                if (*(s16 *)(p + 2) == gActiveModelId) return 1;
            }
            p += 0x1C;
        }
    }
    return 0;
}


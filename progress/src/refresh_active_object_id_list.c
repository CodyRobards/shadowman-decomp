typedef struct { s16 type; s16 id; f32 box[6]; } E80260F00;
typedef struct { u8 pad0[0xC]; E80260F00 *entries; u8 pad10[0x12]; s16 count; } H80260F00;
void set_active_model(s32, s32, s32);
s32 point_inside_box(f32, f32, f32, f32 *);
s32 test_box_against_frustum_planes(f32 *, s32);
extern H80260F00 *gCurrentLevel;
extern s32 gObjectList;
extern s32 gActiveModelId;
extern f32 *gView;
extern f32 gLevelOrigin[3];
extern s32 gActiveObjectIds[];

void refresh_active_object_id_list(void) {
    s32 n;
    s32 i = n = 0, j, found;
    E80260F00 *e;
    f32 box[6];

    set_active_model(gObjectList, gActiveModelId, n);
    i = n;
    e = gCurrentLevel->entries;
    while (i < gCurrentLevel->count) {
        if (e->type == 5) {
            if (point_inside_box(gView[0], gView[1], gView[2], e->box) != 0) {
                found = 0;
                for (j = 0; j < n; j++) {
                    if (gActiveObjectIds[j] == e->id) {
                        found = 1;
                    }
                }
                if (!found) {
                    gActiveObjectIds[n++] = e->id;
                }
            } else {
                box[0] = e->box[0] - gLevelOrigin[0];
                box[1] = e->box[1] - gLevelOrigin[0];
                box[2] = e->box[2] - gLevelOrigin[1];
                box[3] = e->box[3] - gLevelOrigin[1];
                box[4] = e->box[4] - gLevelOrigin[2];
                box[5] = e->box[5] - gLevelOrigin[2];
                if (test_box_against_frustum_planes(box, 0xF) != -1) {
                    found = 0;
                    for (j = 0; j < n; j++) {
                        if (gActiveObjectIds[j] == e->id) {
                            found = 1;
                        }
                    }
                    if (!found) {
                        gActiveObjectIds[n++] = e->id;
                    }
                }
            }
        }
        e++;
        i++;
    }
    gActiveObjectIds[n] = -1;
}


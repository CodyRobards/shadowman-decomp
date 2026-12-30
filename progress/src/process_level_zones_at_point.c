typedef struct { s16 type; s16 id; f32 x0, x1, y0, y1, z0, z1; } LevelZone;
typedef struct { s32 current; u8 p0[8]; LevelZone *zones; s32 unk10; u8 p1[8]; s16 unk1C; u8 p2[4]; s16 count; } Level;
extern Level *gCurrentLevel;
extern s32 gSystemFlags;
extern s32 D_8002D290[];
extern s32 gActiveModelId;
extern s32 gNextLevelId;
extern s32 gObjectList;
extern s32 gEntityPoolCount;
extern s32 gEntityPool;
extern s32 gCameraModeIndex;
extern s8 gCamera[];
extern char D_2022CC[];
void sprintf(char *, char *, s32);
void draw_world_text(f32, f32, f32, char *);
s32 point_inside_box(f32, f32, f32, f32 *);
void build_view_frustum_planes(void);
void reset_active_entities(void);
void set_active_model(s32, s32, s32);
void activate_model_entry(s32);

/**
 * Walks the current level's zones for a world point: with the debug flag
 * set it labels each typed zone at its centre, and for the zone containing
 * the point it switches the active model (type 0, reloading the entity
 * pool and frustum planes), activates a model entry (type 1, by camera
 * mode), or records then clears the next level id (type 3).
 */
void process_level_zones_at_point(f32 x, f32 y, f32 z) {
    char label[0x28];
    LevelZone *zone = gCurrentLevel->zones;
    s32 zoneIndex;

    zoneIndex = 0;
    while (zoneIndex < gCurrentLevel->count) {
        if (gSystemFlags & 0x200) {
            if ((zone->type >= 0 && zone->type < 4) || zone->type == 6 || zone->type == 5) {
                sprintf(label, D_2022CC, D_8002D290[zone->type]);
                draw_world_text((zone->x1 - zone->x0) * 0.5f + zone->x0, (zone->y1 - zone->y0) * 0.5f + zone->y0, (zone->z1 - zone->z0) * 0.5f + zone->z0, label);
            }
        }
        if (point_inside_box(x, y, z, &zone->x0)) {
            switch (zone->type) {
            case 0:
                if (gCurrentLevel->current != zone->id) {
                    set_active_model(gObjectList, zone->id, 1);
                    gActiveModelId = zone->id;
                    build_view_frustum_planes();
                    if (gCurrentLevel->unk10 != 0) {
                        gEntityPool = gCurrentLevel->unk10;
                        gEntityPoolCount = gCurrentLevel->unk1C;
                        reset_active_entities();
                    }
                    return;
                }
                break;
            case 1:
                if (gCameraModeIndex == 0) {
                    activate_model_entry(zone->id);
                }
                if (gCamera[0x71] == -1 && gCameraModeIndex == 4) {
                    activate_model_entry(zone->id);
                }
                break;
            case 3:
gNextLevelId = zone->id; gNextLevelId = 0;
                break;
            }
        }
        zone++;
        zoneIndex++;
    }
}

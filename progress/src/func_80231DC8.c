typedef struct { s16 type; s16 id; f32 x0, x1, y0, y1, z0, z1; } Zone;
typedef struct { s32 current; u8 p0[8]; Zone *zones; s32 unk10; u8 p1[8]; s16 unk1C; u8 p2[4]; s16 count; } Level;
extern Level *gCurrentLevel;
extern s32 D_8002C0F0;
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
void func_80220F7C(f32, f32, f32, char *);
s32 point_inside_box(f32, f32, f32, f32 *);
void build_view_frustum_planes(void);
void func_80237AA8(void);
void set_active_model(s32, s32, s32);
void func_802D10F0(s32);

void func_80231DC8(f32 arg0, f32 arg1, f32 arg2) {
    char buf[0x28];
    Zone *z = gCurrentLevel->zones;
    s32 i;

    i = 0;
    while (i < gCurrentLevel->count) {
        if (D_8002C0F0 & 0x200) {
            if ((z->type >= 0 && z->type < 4) || z->type == 6 || z->type == 5) {
                sprintf(buf, D_2022CC, D_8002D290[z->type]);
                func_80220F7C((z->x1 - z->x0) * 0.5f + z->x0, (z->y1 - z->y0) * 0.5f + z->y0, (z->z1 - z->z0) * 0.5f + z->z0, buf);
            }
        }
        if (point_inside_box(arg0, arg1, arg2, &z->x0)) {
            switch (z->type) {
            case 0:
                if (gCurrentLevel->current != z->id) {
                    set_active_model(gObjectList, z->id, 1);
                    gActiveModelId = z->id;
                    build_view_frustum_planes();
                    if (gCurrentLevel->unk10 != 0) {
                        gEntityPool = gCurrentLevel->unk10;
                        gEntityPoolCount = gCurrentLevel->unk1C;
                        func_80237AA8();
                    }
                    return;
                }
                break;
            case 1:
                if (gCameraModeIndex == 0) {
                    func_802D10F0(z->id);
                }
                if (gCamera[0x71] == -1 && gCameraModeIndex == 4) {
                    func_802D10F0(z->id);
                }
                break;
            case 3:
gNextLevelId = z->id; gNextLevelId = 0;
                break;
            }
        }
        z++;
        i++;
    }
}

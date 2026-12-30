typedef struct {
    char pad_00[0x24];
    f32 pos[3];
    char pad_30[0x10];
} Record8010EE1C;

typedef struct {
    char pad_00[0x3E];
    s16 count;
    Record8010EE1C *records;
} Table8010EE1C;

extern Table8010EE1C gCameraMotion;
extern f32 gCameraPos;
void build_extruded_triangle_planes(void *arg0, void *arg1, void *arg2, void *arg3);
s32 point_in_extruded_triangle(void *arg0, void *arg1, f32 arg2);

s32 func_8010EE1C(void *arg0, void *arg1, void *arg2)
{
    f32 sp10[3];
    char sp20[0x68];
    s32 i;
    Record8010EE1C *rec;

    build_extruded_triangle_planes(arg0, arg1, arg2, sp20);
    if (point_in_extruded_triangle(sp20, &gCameraPos, 100.0f) & 0xFF) {
        i = gCameraMotion.count;
        rec = gCameraMotion.records;
        while (i != 0) {
            i--;
            sp10[0] = rec->pos[0];
            sp10[1] = rec->pos[1];
            sp10[2] = rec->pos[2];
            if (point_in_extruded_triangle(sp20, sp10, 18.0f) & 0xFF) {
                return i;
            }
            rec++;
        }
    }
    return -1;
}

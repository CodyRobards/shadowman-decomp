extern float gViewPosition;
s32 collect_region_faces();
s32 append_visible_region_bounds();
s32 test_bounds_against_frustum();
void traverse_bsp_collect_all_faces();
extern s32 gRegionVisibleBits;
extern s32 gModelPlanes;
extern void *gCurrentLevel;

void traverse_bsp_collect_faces(s32 arg0_in, s32 arg1) {
    s32 arg0;
    s32 temp_s0;
    s32 bit;
    s32 result;
    s16 *rec;
    f32 *k;
    s32 side;
    s32 *__base_D_8002D2B0;

    __base_D_8002D2B0 = &gRegionVisibleBits;
    arg0 = arg0_in;

    if (arg0 < 0) {
        arg0_in = ~arg0;
        if ((*__base_D_8002D2B0) == 0) {
            bit = 1;
        } else {
            bit = *(u8 *)((*__base_D_8002D2B0) + (arg0_in >> 3)) & (1 << (arg0_in & 7));
        }
        if (bit != 0) {
            temp_s0 = *(s32 *)((s8 *)gCurrentLevel + 8) + (arg0_in * 0x28);
            result = test_bounds_against_frustum(temp_s0 + 0xC, arg1);
            if (result != -1) {
                append_visible_region_bounds(temp_s0 + 0xC);
                if (result) {
                    collect_region_faces(temp_s0, 1);
                } else {
                    collect_region_faces(temp_s0, 0);
                }
            }
        }
    } else {
        rec = (s16 *)((s8 *)*(s32 *)((s8 *)gCurrentLevel + 4) + (arg0 * 0x22));
        result = test_bounds_against_frustum((s8 *)rec + 0xE, arg1);
        if (result != -1) {
            if (result) {
                k = &gViewPosition;
                side = (((f32 *)((f32 *)((s8 *)gModelPlanes + rec[0] * 0x10)))[0] * k[0] + ((f32 *)((f32 *)((s8 *)gModelPlanes + rec[0] * 0x10)))[1] * k[1] + ((f32 *)((f32 *)((s8 *)gModelPlanes + rec[0] * 0x10)))[2] * k[2] + ((f32 *)((f32 *)((s8 *)gModelPlanes + rec[0] * 0x10)))[3]) < 0.0f ? 0 : 1;
                if (side) {
                    traverse_bsp_collect_faces(rec[2], result);
                    traverse_bsp_collect_faces(rec[1], result);
                } else {
                    traverse_bsp_collect_faces(rec[1], result);
                    traverse_bsp_collect_faces(rec[2], result);
                }
            } else {
                k = &gViewPosition;
                side = (((f32 *)((f32 *)((s8 *)gModelPlanes + rec[0] * 0x10)))[0] * k[0] + ((f32 *)((f32 *)((s8 *)gModelPlanes + rec[0] * 0x10)))[1] * k[1] + ((f32 *)((f32 *)((s8 *)gModelPlanes + rec[0] * 0x10)))[2] * k[2] + ((f32 *)((f32 *)((s8 *)gModelPlanes + rec[0] * 0x10)))[3]) < 0.0f ? 0 : 1;
                if (side) {
                    traverse_bsp_collect_all_faces(rec[2]);
                    traverse_bsp_collect_all_faces(rec[1]);
                } else {
                    traverse_bsp_collect_all_faces(rec[1]);
                    traverse_bsp_collect_all_faces(rec[2]);
                }
            }
        }
    }
}


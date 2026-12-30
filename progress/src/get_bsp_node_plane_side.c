extern float gContactQuerySphere[];
extern u8 *gCollisionNodeTable;
extern u8 *gActiveModel;

s32 get_bsp_node_plane_side(s32 arg0) {
    s32 var_v0;
    float *temp_v1;

    temp_v1 = (float *)(*(u8 **)(gActiveModel + 0x1C) + (*(s16 *)(gCollisionNodeTable + arg0 * 0x22) * 0x10));
    var_v0 = -1;
    if (!(((temp_v1[0] * gContactQuerySphere[0]) + (temp_v1[1] * gContactQuerySphere[1]) + (temp_v1[2] * gContactQuerySphere[2]) + temp_v1[3]) < 0.0f)) {
        var_v0 = 1;
    }
    return var_v0;
}


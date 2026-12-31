s32 project_and_draw_model(void *, s32);
s32 build_instance_vertex_lights(void);
s32 push_view_matrix(s32);
s32 pop_view_matrix(s32);
s32 multiply_3x4_matrices(s32, void *, s32);
s32 update_model_frame_value(void *);
extern s32 gLoadedObject;
extern s32 gView;

/**
 * Draws one visible object: builds its vertex lights if its model record (+0x3C) has bit 3 set, pushes
 * the view matrix (gView+0x3C) and multiplies it by the object's matrix at +0x34, updates its frame
 * value, then projects/draws it with gLoadedObject set from +0x80. Draw mode 1 is passed when the
 * visibility result at +0x78 has bit 1 set (bounding sphere crossing a frustum edge), otherwise 0; the
 * view matrix is popped afterwards.
 */
void draw_object_model(void *obj) {
    s32 temp_a0;
    
    s32 edgeCrossing;

    if (*(u16 *)((char *)(*(void **)((char *)obj + 0x64)) + 0x3C) & 8) {
        build_instance_vertex_lights();
    }
    push_view_matrix(gView + 0x3C);
    temp_a0 = gView;
    temp_a0 += 0x3C;
    multiply_3x4_matrices(temp_a0, (char *)obj + 0x34, temp_a0);
    update_model_frame_value(obj);
    edgeCrossing = *(u16 *)((char *)obj + 0x78) & 2;
    temp_a0 = *(s32 *)((char *)obj + 0x80);
    gLoadedObject = temp_a0;
    if (edgeCrossing) {
        project_and_draw_model(obj, 1);
    } else {
        project_and_draw_model(obj, 0);
    }
    pop_view_matrix(gView + 0x3C);
}


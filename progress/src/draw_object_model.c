s32 project_and_draw_model(void *, s32);
s32 build_instance_vertex_lights(void);
s32 push_view_matrix(s32);
s32 pop_view_matrix(s32);
s32 multiply_3x4_matrices(s32, void *, s32);
s32 update_model_frame_value(void *);
extern s32 gLoadedObject;
extern s32 gView;

void draw_object_model(void *arg0) {
    s32 temp_a0;
    
    s32 flag;

    if (*(u16 *)((char *)(*(void **)((char *)arg0 + 0x64)) + 0x3C) & 8) {
        build_instance_vertex_lights();
    }
    push_view_matrix(gView + 0x3C);
    temp_a0 = gView;
    temp_a0 += 0x3C;
    multiply_3x4_matrices(temp_a0, (char *)arg0 + 0x34, temp_a0);
    update_model_frame_value(arg0);
    flag = *(u16 *)((char *)arg0 + 0x78) & 2;
    temp_a0 = *(s32 *)((char *)arg0 + 0x80);
    gLoadedObject = temp_a0;
    if (flag) {
        project_and_draw_model(arg0, 1);
    } else {
        project_and_draw_model(arg0, 0);
    }
    pop_view_matrix(gView + 0x3C);
}


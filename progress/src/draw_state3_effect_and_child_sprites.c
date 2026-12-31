s32 project_and_draw_model();
s32 build_instance_vertex_lights();
s32 push_view_matrix();
s32 pop_view_matrix();
s32 multiply_3x4_matrices();
s32 update_object_rotation_matrix();
s32 stamp_per_vertex_byte();
s32 acquire_object();
void *get_model(s32, f32);
s32 acquire_and_spawn_offset_sprite();
extern s32 gLoadedObject;
extern s32 gView;

typedef struct { s32 x, y, z; } Vec3i;
typedef struct {
    f32 m28;
    f32 m2C;
    f32 m30;
    Vec3i m34;
    f32 m40;
} Sub;

typedef struct {
    u8 sp10[0x18];
    Sub sp28;
    u8 sp44[0x30];
    void *sp74;
    s32 sp78[2];
    u8 sp80;
    u8 pad81[0xF];
    s32 sp90;
    u8 pad94[0xC];
    f32 spA0[12];
    u8 spD0[0x30];
} Stack;

void draw_state3_effect_and_child_sprites(s8 *arg0) {
    Stack st;
    f32 temp_f0;
    f32 limit;
    f32 scale_1;
    f32 scale_2;
    f32 lim2;
    u32 v;
    u32 i;
    u8 *p;
    u8 *tex;
    u32 j;
    s32 *list;
    s32 *list_gc;
    float temp;

    if (arg0[0x51] == 3) {
        st.sp90 = acquire_object(0x28);
        if (st.sp90 == 0) {
            return;
        }
        st.sp28.m34 = *(Vec3i *)(arg0 + 0x54);
        temp = 0.0f;
        st.sp28.m30 = temp;
        st.sp28.m28 = temp;
        st.sp28.m2C = *(f32 *)(arg0 + 0x88);
        st.sp28.m40 = *(f32 *)0x216814;
        st.sp74 = get_model(0x12, temp);
        st.sp78[1] = 0;
        st.sp78[0] = 0;
        st.sp80 = 0xFF;
        temp_f0 = *(f32 *)(arg0 + 0x30) * *(f32 *)0x216818;
        limit = *(f32 *)0x21681C;
        if (!(limit <= temp_f0)) {
            v = (s32)temp_f0;
        } else {
            v = (s32)(temp_f0 - limit) | 0x80000000;
        }
        st.sp80 = v;
        if (st.sp90 == 0 || st.sp74 == NULL) {
            return;
        }
        stamp_per_vertex_byte(st.sp10, 0);
        tex = st.sp74;
        p = *(u8 **)(tex + 0x28);
        i = 0;
        if (*(u16 *)(tex + 0x3A) != 0) {
            u32 vertexAlphaValue;
            p += 5;
            scale_1 = *(f32 *)0x216820;
            lim2 = *(f32 *)0x216824;
            do {
                p[i * 8 + 2] = 0xFF;
                temp_f0 = (*(f32 *)(arg0 + 0x30) / *(f32 *)(arg0 + 0x2C)) * scale_1;
                if (!(lim2 <= temp_f0)) {
                    vertexAlphaValue = (s32)temp_f0;
                    p[i * 8 + -1] = vertexAlphaValue;
                } else {
                    vertexAlphaValue = (s32)(temp_f0 - lim2) | 0x80000000;
                    p[i * 8 + -1] = vertexAlphaValue;
                }
                p[i * 8 + 1] = vertexAlphaValue;
                p[i * 8] = vertexAlphaValue;
                i++;
            } while (i < *(u16 *)(tex + 0x3A));
        }
        st.spA0[1] = st.spA0[2] = st.spA0[3] = 0.0f;
        st.spA0[5] = st.spA0[6] = st.spA0[7] = 0.0f;
        st.spA0[9] = st.spA0[10] = st.spA0[11] = 0.0f;
        st.spA0[0] = st.spA0[4] = st.spA0[8] = *(f32 *)(arg0 + 0x20);
        st.sp90 = acquire_object(0x28);
        if (st.sp90 == 0) {
            return;
        }
        push_view_matrix(gView + 0x3C);
        update_object_rotation_matrix(st.sp10);
        multiply_3x4_matrices(st.sp44, st.spA0, st.spD0);
        multiply_3x4_matrices(gView + 0x3C, st.spD0, gView + 0x3C);
        build_instance_vertex_lights(st.sp10);
        gLoadedObject = st.sp90;
        project_and_draw_model(st.sp10, 1);
        pop_view_matrix(gView + 0x3C);
        st.sp28.m2C = -*(f32 *)(arg0 + 0x88) * *(f32 *)0x216828;
        scale_2 = *(f32 *)0x21682C;
        st.spA0[0] = *(f32 *)(arg0 + 0x20) * scale_2;
        st.spA0[4] = *(f32 *)(arg0 + 0x20) * scale_2;
        st.spA0[8] = *(f32 *)(arg0 + 0x20) * scale_2;
        push_view_matrix(gView + 0x3C);
        update_object_rotation_matrix(st.sp10);
        multiply_3x4_matrices(st.sp44, st.spA0, st.spD0);
        multiply_3x4_matrices(gView + 0x3C, st.spD0, gView + 0x3C);
        build_instance_vertex_lights(st.sp10);
        gLoadedObject = st.sp90;
        project_and_draw_model(st.sp10, 1);
        pop_view_matrix(gView + 0x3C);
    }
    list = *(s32 **)(arg0 + 0xC);
    if (list != NULL) {
        j = 0;
        list_gc = list;
        do {
            if (list_gc[0xC] != 0) {
                acquire_and_spawn_offset_sprite(list_gc[0xC], arg0);
            }
            j++;
            list_gc++;
        } while (j < 0xA);
    }
}


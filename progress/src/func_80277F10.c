typedef struct { unsigned char pad_0[24]; int field_18; int field_1C; int field_20; float field_24; float field_28; float field_2C; float field_30; unsigned char pad_34[48]; void * field_64; unsigned char pad_68[24]; int field_80; } Rec;
extern void *D_8007B0B8;
extern s32 gView;
extern s32 gBody;
extern s32 gLoadedObject;
extern void *D_80045A40;
s32 project_and_draw_model(void *, s32);
s32 build_instance_vertex_lights(void *);
s32 push_view_matrix(s32);
s32 pop_view_matrix(s32);
s32 multiply_3x4_matrices(f32 *, f32 *, f32 *);
s32 build_rotation_matrix(s32, f32 *, s32);

void func_80277F10(void) {
    f32 v[12];
    Rec *s1;
    f32 *s2;
    f32 *a0;

    if (D_8007B0B8 != NULL) {
        s1 = *(Rec **)((s8 *)D_8007B0B8 + 8);
        s1->field_18 = 0;
        s1->field_1C = 0;
        s1->field_20 = 0;
        build_rotation_matrix((s32)s1 + 0x18, v, gBody + 0x24);
        s1->field_24 = *(f32 *)0x214300;
        s1->field_28 = *(f32 *)0x214308;
        s1->field_2C = *(f32 *)0x214304;
        v[9] = s1->field_24;
        v[10] = s1->field_28;
        v[11] = s1->field_2C;
        if (s1->field_30 != *(f32 *)0x21430C) {
            v[0] *= s1->field_30;
            v[4] *= s1->field_30;
            v[8] *= s1->field_30;
        }
        s2 = (f32 *)((s8 *)s1 + 0x34);
        multiply_3x4_matrices((f32 *)(*(s32 *)((s8 *)D_80045A40 + 0x40) + 0x340), v, s2);
        if (*(u16 *)((s8 *)s1->field_64 + 0x3C) & 8) {
            build_instance_vertex_lights(s1);
        }
        push_view_matrix(gView + 0x3C);
        a0 = (f32 *)(gView + 0x3C);
        multiply_3x4_matrices(a0, s2, a0);
        gLoadedObject = s1->field_80;
        project_and_draw_model(s1, 1);
        pop_view_matrix(gView + 0x3C);
    }
}


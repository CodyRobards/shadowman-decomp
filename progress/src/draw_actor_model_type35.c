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

/**
 * Special draw path for actor type 0x35, called from the per-actor update switch: if a current actor
 * slot is set, clears the actor rotation fields at +0x18/+0x1C/+0x20, builds a rotation matrix into a
 * local 3x4 matrix, sets its translation from the ROM constants at 0x214300/0x214308/0x214304,
 * optionally scales the first matrix column by the actor field at +0x30, multiplies it by the matrix
 * reached through D_80045A40+0x40 into the actor matrix at +0x34, builds instance vertex lights if the
 * model flags at +0x3C have bit 8, then pushes the view matrix, premultiplies it by the actor matrix,
 * marks th
 */
void draw_actor_model_type35(void) {
    f32 localMatrix[12];
    Rec *actor;
    f32 *actorMatrix;
    f32 *viewMatrix;

    if (D_8007B0B8 != NULL) {
        actor = *(Rec **)((s8 *)D_8007B0B8 + 8);
        actor->field_18 = 0;
        actor->field_1C = 0;
        actor->field_20 = 0;
        build_rotation_matrix((s32)actor + 0x18, localMatrix, gBody + 0x24);
        actor->field_24 = *(f32 *)0x214300;
        actor->field_28 = *(f32 *)0x214308;
        actor->field_2C = *(f32 *)0x214304;
        localMatrix[9] = actor->field_24;
        localMatrix[10] = actor->field_28;
        localMatrix[11] = actor->field_2C;
        if (actor->field_30 != *(f32 *)0x21430C) {
            localMatrix[0] *= actor->field_30;
            localMatrix[4] *= actor->field_30;
            localMatrix[8] *= actor->field_30;
        }
        actorMatrix = (f32 *)((s8 *)actor + 0x34);
        multiply_3x4_matrices((f32 *)(*(s32 *)((s8 *)D_80045A40 + 0x40) + 0x340), localMatrix, actorMatrix);
        if (*(u16 *)((s8 *)actor->field_64 + 0x3C) & 8) {
            build_instance_vertex_lights(actor);
        }
        push_view_matrix(gView + 0x3C);
        viewMatrix = (f32 *)(gView + 0x3C);
        multiply_3x4_matrices(viewMatrix, actorMatrix, viewMatrix);
        gLoadedObject = actor->field_80;
        project_and_draw_model(actor, 1);
        pop_view_matrix(gView + 0x3C);
    }
}


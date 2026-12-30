typedef struct { s32 a; s32 b; s32 c; } Trip;
typedef struct { s32 field_0; s32 field_4; u8 field_8; u8 pad_9[3]; Trip field_C; s32 field_18; f32 field_1C; f32 field_20; } Rec;
extern Trip D_80045680;
extern s32 gActorSlots[];
extern s32 **gObjectListHeads;
extern f32 gAimConeHalfAngle;
extern s32 D_80045678;
extern s32 D_8004567C;
extern Rec D_8004568C[];
extern u8 gCameraMotion[];
extern s8 gCamera[];
extern f32 D_8007BDA0;
extern u8 D_2C1034[];
void invoke_callback_on_flagged_objects(s32, s32, void *);
void start_motion(void *, void *, s32, s32, s32, s32);
void load_second_slot_actor(s32 arg0) {
    u32 i;
    Rec *rec;

    for (i = 0; i < 0xE; i++) {
        rec = &D_8004568C[i];
        if (rec->field_8 == 1 && gActorSlots[5] == rec->field_0) {
            D_80045678 = 0;
            D_8004567C = rec->field_4;
            D_80045680 = rec->field_C;
            gAimConeHalfAngle = rec->field_1C;
            D_8007BDA0 = rec->field_20;
            invoke_callback_on_flagged_objects(((struct { s32 m; } *)gObjectListHeads[gCamera[0x71]])->m, 2, D_2C1034);
            if (D_80045678 != 0 && arg0 != 0) {
                start_motion(gCamera, gCameraMotion, rec->field_18, 0xA, 0x28, 2);
            }
        }
    }
}

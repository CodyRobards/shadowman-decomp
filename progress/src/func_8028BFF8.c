typedef struct { s32 a; f32 b; s32 c; } Triple;
extern void *gBody;
extern void *gActor;
extern Triple gSavedBodyPos;
u16 update_actor_body_height_from_sweep(void);

typedef struct { unsigned char pad_0[144]; unsigned short field_90; unsigned short field_92; unsigned char pad_94[28]; float field_B0; float field_B4; } __repair_record_D_8007AFF8;
void func_8028BFF8(void) {
    u16 temp_a0;

    temp_a0 = ((__repair_record_D_8007AFF8*)gActor)->field_90;
    if (temp_a0 == 1) {
        if (((__repair_record_D_8007AFF8*)gActor)->field_92 == temp_a0) {
            ((__repair_record_D_8007AFF8*)gActor)->field_92 = 0;
            *(f32 *)((s8 *)gBody + 0x28) = ((__repair_record_D_8007AFF8*)gActor)->field_B4;
        }
        ((__repair_record_D_8007AFF8*)gActor)->field_B4 = *(f32 *)((s8 *)gBody + 0x28);
        update_actor_body_height_from_sweep();
        if (((__repair_record_D_8007AFF8*)gActor)->field_B0 == *(f32 *)0x215334) {
            *(Triple *)((s8 *)gBody + 0x24) = gSavedBodyPos;
            ((__repair_record_D_8007AFF8*)gActor)->field_90 = 0;
            return;
        }
        gSavedBodyPos = *(Triple *)((s8 *)gBody + 0x24);
        *(f32 *)((s8 *)gBody + 0x28) = ((__repair_record_D_8007AFF8*)gActor)->field_B0;
    }
}

typedef struct { s32 a; f32 b; s32 c; } Triple;
extern void *gBody;
extern void *gActor;
extern Triple gSavedBodyPos;
u16 update_actor_body_height_from_sweep(void);

typedef struct { unsigned char pad_0[144]; unsigned short field_90; unsigned short field_92; unsigned char pad_94[28]; float field_B0; float field_B4; } __repair_record_D_8007AFF8;
/**
 * Per-frame height step, called through a behaviour table while the actor's flag at +0x90 is 1. On
 * entry (flag at +0x92 == 1) it clears that flag and restores body Y from the saved Y at +0xB4, then
 * remembers the current body Y there, sweeps for a new body height
 * (update_actor_body_height_from_sweep writes +0xB0), and applies it as the body's Y after saving the
 * body position. If the swept height equals the float constant at 0x215334, the saved body position is
 * restored instead, the +0x90 flag is cleared, and the step ends.
 */
void apply_swept_actor_height(void) {
    u16 activeFlag;

    activeFlag = ((__repair_record_D_8007AFF8*)gActor)->field_90;
    if (activeFlag == 1) {
        if (((__repair_record_D_8007AFF8*)gActor)->field_92 == activeFlag) {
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

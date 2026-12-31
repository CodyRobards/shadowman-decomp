typedef struct { s32 a, b, c; } V3;
typedef struct {
    u8 pad0[0x16];
    s16 x16;
    s16 x18;
    s16 x1A;
    u8 pad1C[6];
    s16 x22;
    u8 pad24[0x18];
    u8 x3C;
    u8 pad3D[7];
    u32 flags;
    u8 pad48[7];
    u8 x4F;
    u8 pad50[0x40];
    u16 x90;
    u16 x92;
    u16 x94;
    u8 pad96[0x22];
    s32 xB8;
    s32 xBC;
} Obj;
s32 copy_body_position_to_actor(void);
s32 update_actor_airborne_flag(void);
extern u8 *gBody;
extern Obj *gActor;
extern V3 gSavedBodyPos;

/**
 * Actor reset (called through a table): clears the actor's index fields at
 * +0x90/+0x92/+0x94 and +0xB8/+0xBC, sets the fields at +0x16/+0x18/+0x1A/+0x22
 * to -1 and +0x4F to 0, sets substate +0x3C to 2, rewrites the flags word at
 * +0x44 (setting bits 0x22088/0x02000002/0x08000000/4 and clearing 0x10 and
 * bit 24), saves the body position into gSavedBodyPos, updates the actor's
 * ground/airborne flag, then copies the body position into the actor at +0xFC.
 */
void reset_actor_state_and_snap_to_body(void) {
    u32 flagsToSet = 0x22088, flagsClearMask = 0xFFFEFFFF, flagsToSet2 = 0x02000002;
    Obj *actor = gActor;
    actor->x90 = 0;
    actor->x22 = -1;
    actor->x16 = -1;
    actor->x1A = -1;
    actor->x18 = -1;
    actor->x4F = 0;
    actor->x92 = 0;
    actor->x94 = 0;
    actor->xBC = 0;
    actor->xB8 = 0;
    gActor->x3C = 2;
    gActor->flags = ((((gActor->flags | flagsToSet) & flagsClearMask & ~0x10) | flagsToSet2 | 0x08000000) & 0xFEFFFFFF) | 4;
    gSavedBodyPos = *(V3 *)(gBody + 0x24);
    update_actor_airborne_flag();
    copy_body_position_to_actor();
}

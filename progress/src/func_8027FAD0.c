typedef struct { f32 x, y, z; } V7FAD0;
typedef struct { u8 pad0[0x18]; V7FAD0 unk18; V7FAD0 unk24; } O7FAD0;
typedef struct {
    u8 pad0[0x44];
    s32 unk44;
    s32 unk48;
    u8 pad4C[0x90 - 0x4C];
    s16 unk90;
    u8 pad92[0xA];
    s16 unk9C;
    s16 unk9E;
    u8 padA0[2];
    s16 unkA2;
    u8 padA4[0xC];
    V7FAD0 unkB0;
    V7FAD0 unkBC;
    u8 padC8[0x114 - 0xC8];
    void *unk114;
} S7FAD0;
extern u8 D_800321A8[];
extern O7FAD0 *gBody;
extern S7FAD0 *gActor;
extern s32 D_8007B110;
extern s32 randomNext(void);
extern void transformVector(f32, f32, f32, void *, void *);
extern void build_rotation_matrix(void *, void *, void *);
extern void set_current_actor(void);
extern void restore_current_actor(void);
extern void force_play_actor_anim(s32, s32);

void func_8027FAD0(void) {
    f32 sp18[12];
    f32 sp48[4];

    D_8007B110 = 0x4B0;
    set_current_actor();
    gActor->unk114 = D_800321A8;
    gActor->unk44 |= 4;
    gActor->unkB0.x = gBody->unk24.x;
    gActor->unkB0.y = gBody->unk24.y;
    gActor->unkB0.z = gBody->unk24.z;
    gActor->unk9C = 0x12C;
    gActor->unkBC.x = gBody->unk24.x;
    {
        gActor->unkBC.y = gBody->unk24.y + *(f32 *)0x21497C;
    }
    gActor->unkBC.z = gBody->unk24.z;
    gActor->unk9E = 0x320;
    gActor->unk48 &= ~0x40;
    gBody->unk18.x = 0.0f;
    {
        s32 r = randomNext();
        gBody->unk18.z = 0.0f;
        gBody->unk18.y = r % 360;
    }
    build_rotation_matrix(&gBody->unk18, sp18, &gBody->unk24);
    transformVector(0.0f, 0.0f, randomNext() % gActor->unk9C, sp48, sp18);
    gActor->unkA2 = (randomNext() & 0x3F) + 0x3F;
    gBody->unk18.y = randomNext() % 360;
    gActor->unk90 = 0;
    force_play_actor_anim(0, 0);
    gActor->unk44 = (gActor->unk44 & ~2) | 0x100000;
    restore_current_actor();
}

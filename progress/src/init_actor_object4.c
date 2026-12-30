typedef struct { f32 x, y, z; } V78B74;
typedef struct { u8 pad0[0x44]; s32 unk44; u8 pad48[0x12]; u16 unk5A; u8 pad5C[0x36]; u16 unk92; u16 unk94; u8 pad96[8]; u16 unk9E; u8 padA0[0x6C]; s32 unk10C; } P78B74;
typedef struct {
    u8 unk0; u8 pad1[0x27]; s16 unk28; u8 pad2A[0x12]; void *unk3C; u8 pad40[4]; void *unk44; u8 pad48[2];
    u8 unk4A, unk4B, unk4C; u8 pad4D[9]; u8 unk56, unk57, unk58, unk59, unk5A, unk5B; u8 pad5C[9]; u8 unk65; u8 pad66[2];
    void *unk68; s32 unk6C; void *unk70; u8 unk74[4]; s32 unk78; s32 unk7C; u8 pad80[0x84]; void *unk104; u8 pad108[0x18];
    void *unk120; void *unk124; u8 pad128[8]; s32 unk130; s32 unk134;
} O78B74;
typedef struct { u8 pad0[0x18]; V78B74 unk18; V78B74 unk24; } Q78B74;
typedef struct { u8 pad0[0x134]; s32 unk134; s32 unk138; } G78B74;
typedef struct { u8 unk0; u8 unk1; } B78B74;
void set_current_actor(s32);
void force_play_actor_anim(s32, s32);
s32 memBlockAllocZeroed(s32, s32, s32);
s32 func_8010B5CC(s32, s32);
void set_actor_state(s32);
void func_8026F6BC(s32);
void restore_current_actor(void);
extern G78B74 D_80045930;
extern P78B74 *gActor;
extern B78B74 D_8007AFE0;
extern O78B74 *D_8007B0C0;
extern s16 D_8004EC28;
extern u8 D_8004EC84;
extern s32 D_8007B018[];
extern u8 D_800313F8[], D_8003188C[], D_800318E4[], D_8004ED60[], D_8004ECB8[], D_278900[];
extern Q78B74 *gBody;
extern V78B74 D_8007B0C8;
extern V78B74 D_8007B0D8;

void init_actor_object4(s32 arg0) {
    O78B74 *o;
    u32 v;

    set_current_actor(arg0);
    D_80045930.unk134 = arg0;
    D_80045930.unk138 = gActor->unk10C;
    D_8007AFE0.unk1 = 0;
    force_play_actor_anim(0xF, 0);
    gActor->unk44 |= 0x200208A;
    v = memBlockAllocZeroed(0x168, 2, 0);
    gActor->unk94 = v;
    gActor->unk92 = v >> 16;
    D_8007B0C0 = o = (O78B74 *)func_8010B5CC(gActor->unk94, gActor->unk92);
    o->unk0 = 4;
    D_8004EC28 = -1;
    D_8004EC84 = 0;
    set_actor_state(2);
    func_8026F6BC(0x2E);
    do { func_8026F6BC(7); } while (0);
    {
    s32 *tbl = D_8007B018;
    f32 x = *(f32 *)0x21436C;
    f32 y = *(f32 *)0x214370;
    f32 z = *(f32 *)0x214374;
    gActor->unk9E = gActor->unk5A;
    o->unk28 = -3;
    o->unk104 = o->unk74;
    o->unk56 = 7;
    o->unk58 = 7;
    o->unk57 = 0x2E;
    o->unk59 = 7;
    o->unk5A = 0x2E;
    o->unk5B = 0x2E;
    o->unk65 = 0xD;
    o->unk68 = D_800313F8;
    { extern s16 D_2123D4; o->unk78 = o->unk7C; o->unk6C = tbl[D_2123D4]; }
    o->unk70 = D_8003188C;
    o->unk130 = -1;
    o->unk3C = D_8004ED60;
    o->unk44 = D_8004ECB8;
    o->unk4A = 8;
    o->unk4B = 0x32;
    o->unk4C = 0x11;
    o->unk120 = D_800318E4;
    o->unk134 = 0;
    gBody->unk24.x = x;
    gBody->unk24.y = y;
    gBody->unk24.z = z;
    }
    D_8007B0C8 = gBody->unk24;
    D_8007B0D8 = gBody->unk18;
    o->unk124 = D_278900;
    restore_current_actor();
}

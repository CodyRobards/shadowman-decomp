typedef struct { f32 x, y, z; } ActorVec3f;
typedef struct { u8 pad0[0x44]; s32 unk44; u8 pad48[0x12]; u16 unk5A; u8 pad5C[0x36]; u16 unk92; u16 unk94; u8 pad96[8]; u16 unk9E; u8 padA0[0x6C]; s32 unk10C; } CurrentActor;
typedef struct {
    u8 unk0; u8 pad1[0x27]; s16 unk28; u8 pad2A[0x12]; void *unk3C; u8 pad40[4]; void *unk44; u8 pad48[2];
    u8 unk4A, unk4B, unk4C; u8 pad4D[9]; u8 unk56, unk57, unk58, unk59, unk5A, unk5B; u8 pad5C[9]; u8 unk65; u8 pad66[2];
    void *unk68; s32 unk6C; void *unk70; u8 unk74[4]; s32 unk78; s32 unk7C; u8 pad80[0x84]; void *unk104; u8 pad108[0x18];
    void *unk120; void *unk124; u8 pad128[8]; s32 unk130; s32 unk134;
} ActorObject4;
typedef struct { u8 pad0[0x18]; ActorVec3f unk18; ActorVec3f unk24; } ActorBodyView;
typedef struct { u8 pad0[0x134]; s32 unk134; s32 unk138; } ActorInitGlobals;
typedef struct { u8 unk0; u8 unk1; } ActorInitFlags;
void func_8027003C(s32);
void force_play_actor_anim(s32, s32);
s32 mem_block_alloc_zeroed(s32, s32, s32);
s32 make_pointer_from_halves(s32, s32);
void set_actor_state(s32);
void apply_weapon_model(s32);
void func_8027006C(void);
extern ActorInitGlobals gObjectTypeTable;
extern CurrentActor *gActor;
extern ActorInitFlags D_8007AFE0;
extern ActorObject4 *gActorObject4;
extern s16 D_8004EC28;
extern u8 D_8004EC84;
extern s32 gActorObjectLookupTable[];
extern u8 D_800313F8[], D_8003188C[], D_800318E4[], gType4FirstTable[], gType4SecondTable[], D_278900[];
extern ActorBodyView *gBody;
extern ActorVec3f D_8007B0C8;
extern ActorVec3f D_8007B0D8;

/**
 * Initializes this actor's type-4 sub-object for the given body: makes the
 * body (and its actor, at body+0x6C) current, records the body and the
 * actor's unk10C sub-object in the init globals, forces animation 0xF,
 * sets the actor flags, allocates the 0x168-byte zeroed object (its address
 * is stored split across the actor's unk92/unk94 halves), marks it type 4
 * and stores it in gActorObject4, switches the actor to state 2, loads weapons
 * 0x2E and 7 into the body, then fills in the object's table pointers and
 * weapon/animation bytes, copies the body's two vectors (with the +0x24 one
 * first overwritten from the ROM vector at 0x21436C) into the D_8007B0C8 /
 * D_8007B0D8 globals, and finally restores the previous body and actor.
 */
void init_actor_object4(s32 body) {
    ActorObject4 *obj;
    u32 allocAddr;

    func_8027003C(body);
    gObjectTypeTable.unk134 = body;
    gObjectTypeTable.unk138 = gActor->unk10C;
    D_8007AFE0.unk1 = 0;
    force_play_actor_anim(0xF, 0);
    gActor->unk44 |= 0x200208A;
    allocAddr = mem_block_alloc_zeroed(0x168, 2, 0);
    gActor->unk94 = allocAddr;
    gActor->unk92 = allocAddr >> 16;
    gActorObject4 = obj = (ActorObject4 *)make_pointer_from_halves(gActor->unk94, gActor->unk92);
    obj->unk0 = 4;
    D_8004EC28 = -1;
    D_8004EC84 = 0;
    set_actor_state(2);
    apply_weapon_model(0x2E);
    do { apply_weapon_model(7); } while (0);
    {
    s32 *lookupTable = gActorObjectLookupTable;
    f32 vecX = *(f32 *)0x21436C;
    f32 vecY = *(f32 *)0x214370;
    f32 vecZ = *(f32 *)0x214374;
    gActor->unk9E = gActor->unk5A;
    obj->unk28 = -3;
    obj->unk104 = obj->unk74;
    obj->unk56 = 7;
    obj->unk58 = 7;
    obj->unk57 = 0x2E;
    obj->unk59 = 7;
    obj->unk5A = 0x2E;
    obj->unk5B = 0x2E;
    obj->unk65 = 0xD;
    obj->unk68 = D_800313F8;
    { extern s16 D_2123D4; obj->unk78 = obj->unk7C; obj->unk6C = lookupTable[D_2123D4]; }
    obj->unk70 = D_8003188C;
    obj->unk130 = -1;
    obj->unk3C = gType4FirstTable;
    obj->unk44 = gType4SecondTable;
    obj->unk4A = 8;
    obj->unk4B = 0x32;
    obj->unk4C = 0x11;
    obj->unk120 = D_800318E4;
    obj->unk134 = 0;
    gBody->unk24.x = vecX;
    gBody->unk24.y = vecY;
    gBody->unk24.z = vecZ;
    }
    D_8007B0C8 = gBody->unk24;
    D_8007B0D8 = gBody->unk18;
    obj->unk124 = D_278900;
    func_8027006C();
}

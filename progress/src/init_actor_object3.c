typedef struct { u8 pad0[0x148]; s32 unk148; s32 unk14C; } ActorInitGlobalsType3;
typedef struct { u8 pad0[0x44]; s32 unk44; u8 pad48[0x12]; u16 unk5A; u8 pad5C[0x36]; u16 unk92; u16 unk94; u8 pad96[8]; u16 unk9E; u8 padA0[0x6C]; s32 unk10C; } CurrentActor;
typedef struct {
    s8 unk0; u8 pad1[0x27]; s16 unk28; u8 pad2A[0x12]; void *unk3C; u8 pad40[4]; void *unk44; u8 pad48[2];
    s8 unk4A, unk4B, unk4C; u8 pad4D[9]; s8 unk56, unk57, unk58, unk59, unk5A, unk5B; u8 pad5C[9]; s8 unk65; u8 pad66[2];
    void *unk68; s32 unk6C; void *unk70; u8 unk74[4]; s32 unk78; s32 unk7C; u8 pad80[0x84]; void *unk104; u8 pad108[0x18];
    void *unk120; void *unk124; u8 pad128[8]; s32 unk130; s32 unk134;
} ActorObject3;
extern ActorInitGlobalsType3 gObjectTypeTable;
typedef struct { u8 pad0[0x68]; s16 unk68; u8 pad6A[2]; } WeaponInfoEntry;
extern const WeaponInfoEntry gWeaponInfo[];
extern const s16 D_2120E0;
extern char D_80033140[];
extern char D_80033758[];
extern char D_80033790[];
extern char D_800337F4[];
extern char D_80033840[];
extern char gType3FirstTable[];
extern s16 D_8004EC26;
extern s8 D_8004EC83;
extern char gType3SecondTable[];
extern CurrentActor *gActor;
extern s8 gAimYawLimits;
extern s32 gActorObjectLookupTable[];
extern ActorObject3 *gType3Object;
extern char D_28334C[];
void set_current_actor(void);
void force_play_actor_anim(s32, s32);
u32 mem_block_alloc_zeroed(s32, s32, s32);
ActorObject3 *make_pointer_from_halves(u16, u16);
void apply_weapon_model(s32);
void set_actor_state(s32);
void normalize_vec();
void restore_current_actor(void);

/**
 * Initializes this actor's type-3 sub-object for the given body: makes the
 * body current, records the body and the actor's unk10C sub-object in the
 * init globals, clears the aim-yaw limit, forces animation 0 and sets the
 * actor flags, allocates the 0x150-byte object (its address stored
 * split across the actor's unk92/unk94 halves) and marks it type 3 in
 * gType3Object, loads weapon models 0x2B and 0x22, switches the actor to
 * state 2, then fills in the object's table pointers and weapon/animation
 * bytes, normalizes the two ROM vectors passed to normalize_vec, and finally
 * restores the previous actor.
 */
void init_actor_object3(s32 body) {
    u32 allocAddr;
    ActorObject3 *obj;

    set_current_actor();
    gObjectTypeTable.unk148 = body;
    gObjectTypeTable.unk14C = gActor->unk10C;
    gAimYawLimits = 0;
    force_play_actor_anim(0, 0);
    gActor->unk44 = (gActor->unk44 | 0x200208A) & ~0x10;
    allocAddr = mem_block_alloc_zeroed(0x150, 2, 0);
    gActor->unk94 = allocAddr;
    gActor->unk92 = allocAddr >> 16;
    gType3Object = make_pointer_from_halves(gActor->unk94, gActor->unk92);
    D_8004EC26 = -1;
    D_8004EC83 = 0;
    apply_weapon_model(0x2B);
    apply_weapon_model(0x22);
    set_actor_state(2);
    obj = gType3Object;
    obj->unk0 = 3;
    obj->unk28 = -3;
    obj->unk104 = obj->unk74;
    obj->unk57 = 0x2A;
    obj->unk5A = 0x2A;
    obj->unk59 = 0x22;
    obj->unk5B = 0x2B;
    obj->unk56 = 0;
    obj->unk58 = 0;
    obj->unk65 = 0xD;
    obj->unk78 = obj->unk7C;
    gActor->unk9E = gActor->unk5A;
    obj->unk68 = D_80033140;
    obj->unk6C = gActorObjectLookupTable[gWeaponInfo[0].unk68];
    obj->unk70 = D_800337F4;
    obj->unk130 = -1;
    obj->unk3C = gType3FirstTable;
    obj->unk44 = gType3SecondTable;
    obj->unk120 = D_80033840;
    obj->unk4A = 8;
    obj->unk4B = 0x1E;
    obj->unk134 = 0;
    obj->unk4C = 0xC;
    normalize_vec(D_80033758);
    normalize_vec(D_80033790);
    obj->unk124 = D_28334C;
    restore_current_actor();
}

typedef struct { u8 pad0[0x6C]; s32 unk6C; s32 unk70; } S287258G;
typedef struct {
    u8 pad0[0x3C]; s8 unk3C; u8 pad3D[7]; s32 unk44; u8 pad48[0x12]; u16 unk5A; u8 pad5C[0x36];
    u16 unk92; u16 unk94; s16 unk96; u8 pad98[6]; u16 unk9E; u8 padA0[0x6C]; s32 unk10C;
} S287258P;
typedef struct {
    s8 unk0; u8 pad1[0x27]; s16 unk28; u8 pad2A[0x12]; s32 unk3C; u8 pad40[0xA]; s8 unk4A; s8 unk4B; s8 unk4C; u8 pad4D[9];
    s8 unk56; s8 unk57; u8 pad58[0xD]; s8 unk65; u8 pad66[2]; void *unk68; s32 unk6C; void *unk70; s32 unk74; s32 unk78; s32 unk7C;
    u8 pad80[0x84]; void *unk104; u8 pad108[0x18]; void *unk120; void *unk124; u8 pad128[8]; s32 unk130; s32 unk134;
} S287258O;
u32 mem_block_alloc_zeroed(s32, s32, s32);
S287258O *make_pointer_from_halves(u16, u16);
void normalize_vec(void *, void *);
void apply_weapon_model(s32);
void set_current_actor();
void restore_current_actor();
void set_actor_state(s32);
void force_play_actor_anim(s32, s32);
extern s32 D_28702C;
extern s16 D_212D88[];
extern s32 D_80034758;
extern s32 D_80034B4C;
extern s32 D_80034B84;
extern s32 D_80034BB0;
extern S287258G gObjectTypeTable;
extern s16 D_8004EC2A;
extern s8 D_8004EC85;
extern S287258P *gActor;
extern s32 gActorObjectLookupTable[];
extern S287258O *gCurrentScriptActor;
extern s32 D_8007B1E4;

/**
 * Initializes the current actor's type-5 sub-object for the given body (cf. init_actor_object3/4):
 * records body and actor sub-object in init globals, forces anim 5, allocs 0x174-byte zeroed object
 * (address split across actor unk92/unk94), marks type 5, sets state 2, loads weapons 0x38/0x1E, fills
 * object table pointers/bytes, restores previous actor.
 */
void init_actor_object5(s32 body)
{
    u32 allocAddr;
    S287258O *obj;

    set_current_actor();
    gObjectTypeTable.unk6C = body;
    gObjectTypeTable.unk70 = gActor->unk10C;
    force_play_actor_anim(5, 0);
    gActor->unk44 |= 0x200208A;
    allocAddr = mem_block_alloc_zeroed(0x174, 2, 0);
    gActor->unk94 = allocAddr;
    gActor->unk92 = allocAddr >> 16;
    gCurrentScriptActor = obj = make_pointer_from_halves(gActor->unk94, gActor->unk92);
    obj->unk0 = 5;
    set_actor_state(2);
    D_8004EC2A = -1;
    D_8004EC85 = 0;
    gActor->unk3C = 4;
    gActor->unk96 = 0;
    apply_weapon_model(0x38);
    apply_weapon_model(0x1E);
    gActor->unk9E = gActor->unk5A;
    obj->unk28 = -3;
    obj->unk104 = &obj->unk74;
    obj->unk56 = 0x38;
    obj->unk57 = 0x1E;
    obj->unk65 = 5;
    obj->unk68 = &D_80034758;
    obj->unk78 = obj->unk7C;
    obj->unk6C = gActorObjectLookupTable[D_212D88[0]];
    obj->unk70 = &D_80034B4C;
    obj->unk130 = -1;
    obj->unk134 = 0;
    obj->unk3C = 0;
    normalize_vec(&D_80034B84, gActorObjectLookupTable);
    obj->unk120 = &D_80034BB0;
    obj->unk124 = &D_28702C;
    obj->unk4A = 8;
    obj->unk4C = 0xC;
    obj->unk4B = 0x1E;
    D_8007B1E4 = 0;
    restore_current_actor();
}

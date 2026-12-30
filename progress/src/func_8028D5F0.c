typedef struct {
    u8 pad0[0x44];
    s32 unk44;
    s32 unk48;
    u8 pad4C[0x52];
    s16 unk9E;
    u8 padA0[0x10];
    f32 unkB0;
    f32 unkB4;
    u8 padB8[0x54];
    s32 unk10C;
} Obj8028D5F0;
typedef struct {
    u8 pad0[0x184];
    s32 unk184;
    s32 unk188;
} S80045930;
typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} S8006A4FC;
extern S80045930 gObjectTypeTable;
extern Obj8028D5F0 *gActor;
extern S8006A4FC *gBody;
void set_current_actor(s32);
void restore_current_actor(void);
void force_play_actor_anim(s32, s32);
void func_802749F8(Obj8028D5F0 *);

void func_8028D5F0(s32 arg0) {
    Obj8028D5F0 *obj;

    set_current_actor(arg0);
    gObjectTypeTable.unk184 = arg0;
    gObjectTypeTable.unk188 = gActor->unk10C;
    gActor->unkB0 = *(f32 *)0x21542C;
    gActor->unkB4 = *(f32 *)0x215430;
    gActor->unk9E = -1;
    force_play_actor_anim(5, 0);
    gActor->unk48 |= 0x1000;
    func_802749F8(gActor);
    gActor->unk44 |= 0x10;
    gBody->unk24 = 0;
    gBody->unk28 = 0;
    gBody->unk2C = 0;
    restore_current_actor();
}


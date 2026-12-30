extern u8 gObjectTypeTable[];
extern s8 D_8007AFE2;
extern u8 *gActor;
extern u8 *gBody;
extern s16 D_8004EC20;
extern s8 D_8004EC80;
void set_current_actor(void);
void restore_current_actor(void);
void force_play_actor_anim(s32, s32, s32);
void apply_weapon_model(s32);

void func_8028AC90(s32 arg0) {
    u8 *base;
    s32 t;

    set_current_actor();
    base = gObjectTypeTable;
    *(s32 *)(base + 0x120) = arg0;
    t = *(s32 *)(gActor + 0x10C);
    D_8007AFE2 = 0;
    *(s32 *)(base + 0x124) = t;
    *(s32 *)(gBody + 0x24) = 0;
    *(s32 *)(gBody + 0x28) = 0;
    *(s32 *)(gBody + 0x2C) = 0;
    force_play_actor_anim(0x16, 0, t);
    *(s32 *)(gActor + 0x44) = ((*(s32 *)(gActor + 0x44) | 0x22008) & ~0x80 | 0x10010) & ~2 | 0x2000000;
    *(s32 *)(gActor + 0x44) &= 0xF7FFFFFF;
    D_8004EC20 = -1;
    D_8004EC80 = 0;
    apply_weapon_model(0x2D);
    apply_weapon_model(0x2C);
    restore_current_actor();
}


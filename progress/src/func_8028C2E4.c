extern s32 gObjectTypeTable[];
extern s16 D_8004EC24;
extern s8 D_8004EC82;
extern s8 D_8007AFA4;
extern void *gActor;
s32 apply_weapon_model();
s32 set_current_actor();
s32 restore_current_actor();

void func_8028C2E4(s32 arg0) {
    s32 temp_copy;
    set_current_actor();
    gObjectTypeTable[0x20] = arg0;
    gObjectTypeTable[0x21] = *(s32 *)((s8 *)gActor + 0x10C);
    *(s32 *)((s8 *)gActor + 0x44) = (*(s32 *)((s8 *)gActor + 0x44) | 0x22008) & ~0x80;
    *(s32 *)((s8 *)gActor + 0x44) = (*(s32 *)((s8 *)gActor + 0x44) | 0x10010) & ~2;
    *(s32 *)((s8 *)gActor + 0x44) = (*(s32 *)((s8 *)gActor + 0x44) | 0x02000000) & 0xF7FFFFFF;
    *(s32 *)((s8 *)gActor + 0x44) = *(s32 *)((s8 *)gActor + 0x44) & ~4;
    D_8004EC24 = -1;
    D_8004EC82 = 0;
    temp_copy = *(s32 *)((s8 *)gActor + 0x44);
    D_8007AFA4 = 0;
    *(s32 *)((s8 *)gActor + 0x44) = temp_copy | 0x10;
    apply_weapon_model(0x2F, gActor);
    apply_weapon_model(0x1F);
    restore_current_actor();
}


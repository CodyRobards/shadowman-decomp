extern void *gActor;
void set_current_actor(void);
void restore_current_actor(void);
void force_play_actor_anim(s32, s32);

void func_8028204C(void) {
    void *__repair_gptr0;
    u8 var;
    set_current_actor();
    __repair_gptr0 = gActor;
    ((s16 *)__repair_gptr0)[0x9E / 2] = 0x60;
    ((s16 *)__repair_gptr0)[0x90 / 2] = 0;
    ((s16 *)__repair_gptr0)[0x92 / 2] = 1;
    force_play_actor_anim(3, 0x4B);
    ((s32 *)gActor)[0x44 / 4] |= 0x22088;
    ((s32 *)gActor)[0x48 / 4] |= 0x10;
    if (((u8 *)gActor)[0x38] == 1) {
        ((s32 *)gActor)[0x44 / 4] &= ~0x80;
        force_play_actor_anim(8, 0);
        ((s16 *)gActor)[0x92 / 2] = 0;
    }
    var = ((u8 *)gActor)[0x38];
    if (var == 2) {
        ((s32 *)gActor)[0x44 / 4] &= ~0x80;
        force_play_actor_anim(9, 0);
        ((s16 *)gActor)[0x92 / 2] = 0;
    }
    if (((u8 *)gActor)[0x38] == 3) {
        ((s32 *)gActor)[0x44 / 4] &= ~0x80;
        force_play_actor_anim(9, 0);
        ((s16 *)gActor)[0x92 / 2] = 0;
    }
    restore_current_actor();
}


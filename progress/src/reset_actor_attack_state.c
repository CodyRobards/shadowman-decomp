typedef struct { char p0[0xC]; s32 c; s32 x10; char p14[0xE]; s16 x22; char p24[0x24]; s32 f48; char p4c[3]; s8 x4f; char p50[4]; s8 x54; } S;
extern S *gActor;
s32 get_actor_weapon_stat_decile(void);

void reset_actor_attack_state(void) {
    S *p;
    if (!(gActor->f48 & 0x1000)) {
        if ((u16)get_actor_weapon_stat_decile() < 9) {
        } else {
            gActor->c = 0;
        }
        p = gActor;
        p->x54 = 10;
        p->c = 0;
        p->x22 = -1;
        p->x10 = 0;
        gActor->x4f = 0;
    }
}


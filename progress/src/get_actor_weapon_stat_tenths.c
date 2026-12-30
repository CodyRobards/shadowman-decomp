typedef struct { u8 pad[0xC]; s8 val; u8 rest[0x5F]; } Rec;
extern Rec gWeaponInfo[];
extern struct { u8 pad[0x40]; u8 idx; } *gActor;

u16 get_actor_weapon_stat_tenths(void) {
    u16 v = gWeaponInfo[gActor->idx].val;
    if (v >= 100) {
        v = 99;
    }
    v = v / 10;
    return v;
}


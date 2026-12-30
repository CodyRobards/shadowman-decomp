extern u16 get_actor_weapon_stat_tenths(void);
extern void *gActor;

void reset_actor_attack_cooldown(void) {
    u32 value;
    switch (get_actor_weapon_stat_tenths() & 0xFFFF) {
    case 4: value = 0x64; break;
    default: value = 0x64; break;
    case 3: value = 0x50; break;
    case 5: value = 0x3C; break;
    case 6: value = 0x28; break;
    case 7: value = 0x1E; break;
    case 8: value = 0x14; break;
    case 9: value = 0x0A; break;
    }
    *((u8 *)gActor + 0x14) = value;
}

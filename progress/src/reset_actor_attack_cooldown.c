extern u16 get_actor_weapon_stat_tenths(void);
extern void *gActor;

/**
 * Sets the actor's attack-cooldown byte at gActor+0x14 from the current weapon stat
 * (get_actor_weapon_stat_tenths, 0-9): 9->10, 8->20, 7->30, 6->40, 5->60, 4->100, 3->80, anything
 * else->100. Called by try_commit_actor_attack when an attack is committed.
 */
void reset_actor_attack_cooldown(void) {
    u32 cooldown;
    switch (get_actor_weapon_stat_tenths() & 0xFFFF) {
    case 4: cooldown = 0x64; break;
    default: cooldown = 0x64; break;
    case 3: cooldown = 0x50; break;
    case 5: cooldown = 0x3C; break;
    case 6: cooldown = 0x28; break;
    case 7: cooldown = 0x1E; break;
    case 8: cooldown = 0x14; break;
    case 9: cooldown = 0x0A; break;
    }
    *((u8 *)gActor + 0x14) = cooldown;
}

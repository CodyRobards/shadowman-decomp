/**
 * Mark an actor active by editing its flag words at +0x44 and +0x48: in flags44 (+0x44) clear bit
 * 0x10000000 and bit 0x00010000, then set bit 0x02, clear bit 0x10 and set bit 0x08000000; in flags48
 * (+0x48) clear bit 0x80 and set bit 0x100. Called on spawn and from damage/spawn-sequence updates.
 */
void set_actor_active_flags(s32 *actor) {
    u32 flags44 = actor[0x44/4]; flags44 &= 0xEFFFFFFF; flags44 &= 0xFFFEFFFF; actor[0x44/4] = flags44;
    actor[0x48/4] = (actor[0x48/4] & ~0x80) | 0x100;
    actor[0x44/4] = ((actor[0x44/4] | 2) & ~0x10) | 0x08000000;
}


extern int play_sound_at(int, int, int);
extern void *spawn_object(void *, void *, int, int, int, void *);
extern char D_2068FC;
extern u8 D_8006A840;

/**
 * Tries to spawn object type 0x111 at the actor's rotation (actor+0x18) and position (actor+0x24),
 * with the data block at D_2068FC: on success it plays sound 0x7F at the spawned object's position,
 * writes 0xCD to the global byte D_8006A840, sets bit 0x1000 in the actor's flags at +0x7E and returns
 * 1; returns 0 when the spawn fails. Called by actor behaviour state machines.
 */
int try_spawn_actor_object(void *actor) {
    void *spawned = spawn_object((char *)actor + 0x24, (char *)actor + 0x18, 0x111, 0, 0, &D_2068FC);
    if (spawned != NULL) {
        play_sound_at(*(int *)((char *)spawned + 8) + 0x24, 0x7F, 0x194);
        D_8006A840 = 0xCD;
        *(u16 *)((char *)actor + 0x7E) |= 0x1000;
        return 1;
    }
    return 0;
}


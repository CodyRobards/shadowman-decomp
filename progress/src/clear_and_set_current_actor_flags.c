/* identical to configure_current_actor_teleport_flags (matched), with its names changed by decompdecomp */
typedef struct { char pad0[0x38]; unsigned char f38; char pad39[0xB]; int f44; int f48; char pad4c[0x44]; short f90; } S;
extern S *gActor;
void set_current_actor(void);
void restore_current_actor(void);
/**
 * For the current actor (after set_current_actor): clears the s16 at +0x90, sets bits 0x22088 at +0x44
 * and 0x10 at +0x48, then restores +0x90 from the byte at +0x38 when that byte is 1, before restoring
 * the previous actor. Identical code to func_8028443C.
 */
void clear_and_set_current_actor_flags(void) {
    S *actor;
    unsigned char modeByte;
    set_current_actor();
    actor = gActor;
    actor->f90 = 0;
    actor->f44 |= 0x22088;
    actor->f48 |= 0x10;
    modeByte = actor->f38;
    if (modeByte == 1) {
        actor->f90 = modeByte;
    }
    restore_current_actor();
}


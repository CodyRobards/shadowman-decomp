typedef struct { u8 pad0[0x24]; f32 x, y, z; } A;
typedef struct { u8 pad0[0x44]; s32 flags; u8 pad1[0x98-0x48]; s16 randomField98; s16 sx; s16 field9C; u8 pad2[0x12]; f32 savedPosX, savedPosY, savedPosZ; } B;
extern A *gBody;
extern B *gActor;
u32 random_next(void);
void set_current_actor(char *);
void restore_current_actor(void);
s32 play_actor_anim(s32, s32);

/**
 * Sets up the current actor to teleport from a saved position: saves the
 * body position into the actor's saved-position triple (+0xB0), marks the
 * actor with field9C = 2 and flags44 bitfield 0x20004, stores a random
 * 0..126 value at +0x98, and plays animation (0x11, 0xA) before restoring
 * the previous current actor.
 */
void setup_actor_teleport_position(char *actorEntry) {
    B *actor;
    s32 randomValue;
    set_current_actor(actorEntry);
    actor = gActor;
    actor->savedPosX = gBody->x;
    actor->savedPosY = gBody->y;
    actor->savedPosZ = gBody->z;
    actor->field9C = 2;
    actor->flags |= 0x20004;
    randomValue = (s32)random_next();
    gActor->randomField98 = randomValue % 127;
    { s32 animId = 0x11; s32 animVariant = 0xA; play_actor_anim(animId, animVariant); }
    restore_current_actor();
}

extern ShadowmanActorBody *gBody;
extern ShadowmanActorNode *gActor;
extern void set_current_actor(char *);
extern void restore_current_actor(void);
extern u32 random_next(void);
extern s32 force_play_actor_anim(s32, s32);

/**
 * Sets up the current actor for a teleport attack: selects attack type 1,
 * saves the body position as the return position, fills in timing/random
 * fields, sets the attack flags, and plays animation 0x4B.
 */
void setup_actor_teleport_attack(char *actorEntry)
{
    s32 randomValue;
    s32 randomMod10;
    f32 baseValue;
    f32 constValue;
    set_current_actor(actorEntry);
    gActor->teleportHome = 0; constValue = *((f32 *) 0x214AD4); baseValue = constValue; gActor->attackType = 1; gActor->basePosition[0] = baseValue;
    gActor->fieldA2 = 0x32;
    gActor->savedPosition[0] = gBody->position[0]; gActor->savedPosition[1] = gBody->position[1]; gActor->savedPosition[2] = gBody->position[2]; gActor->field92 = 3;
    randomValue = random_next(); randomMod10 = randomValue % 10; gActor->flags44 |= 0x20000; gActor->flags44 |= 0x20000080;
    gActor->field9C = randomValue % 10;
    gActor->fieldA6 = random_next() & 0x7e;
    force_play_actor_anim(4, 0x4b);
    restore_current_actor();
}

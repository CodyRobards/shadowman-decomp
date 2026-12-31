extern void set_current_actor(void);
extern void restore_current_actor(s32);
extern s32 random_next(void);

/* Current actor node (gActor); only the fields this helper touches:
 *   flags44          +0x44 bitfield, bits 0x4004 set here
 *   flags48          +0x48 bitfield, bit 0x40 cleared here
 *   savedPositionX   +0xB0, first word of the saved-position triple;
 *                    set to a random 0..510 value (as a float) here */
typedef struct ActorRandomSetupNode {
    u8 pad00[0x44];
    s32 flags44;
    s32 flags48;
    u8 pad4C[0xB0 - 0x4C];
    f32 savedPositionX;
} ActorRandomSetupNode;
extern ActorRandomSetupNode *gActor;

/**
 * Actor setup helper, called through a table with the actor entry in
 * $a0 (handed straight to set_current_actor). It makes that actor current,
 * sets flags44 bits 0x4004 and clears flags48 bit 0x40, stores a random
 * 0..510 value (random_next() % 511) as a float in savedPositionX (+0xB0),
 * then restores the previous current actor. The r/511 quotient passed to
 * restore_current_actor is ignored by that function; it is kept because
 * the original code computes it there.
 */
void setup_actor_random_saved_position(void) {
    s32 randomValue;
    set_current_actor();
    gActor->flags44 |= 0x4004;
    gActor->flags48 &= ~0x40;
    randomValue = random_next();
    gActor->savedPositionX = (f32)(randomValue % 511);
    restore_current_actor(randomValue / 511);
}

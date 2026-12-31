void set_current_actor();
void restore_current_actor(void);
void turn_body_yaw(f32);
extern void *gActor;
typedef struct { unsigned char pad[0x44]; s32 flags44; unsigned char pad_48[0x56]; s16 field_9E; unsigned char pad_A0[4]; s16 field_A4; } __repair_record;

/**
 * Actor behaviour setup callback (called through a table): makes the
 * caller's actor entry current, arms the wandering turn (field at
 * +0xA4 set to 1, field at +0x9E set to 0x19, flag bits OR-ed into
 * +0x44), turns the body yaw by the ROM float constant, then restores
 * the previous actor.
 */
void setup_wandering_actor_turn(void) {
 set_current_actor();
 ((__repair_record *)gActor)->field_A4=1;
 ((__repair_record *)gActor)->field_9E=0x19;
 ((__repair_record *)gActor)->flags44 |= 0x08000008;
 ((__repair_record *)gActor)->flags44 |= 0x20004;
 ((__repair_record *)gActor)->flags44 |= 0x10080;
 turn_body_yaw(*((f32 *)0x21560C));
 restore_current_actor();
}

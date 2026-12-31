/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

/* One 16-byte actor-slot record in gActorSlots (same layout
 * execute_script_command and set_slot_actor use): the spawned actor
 * object, its actor id (-1 = slot empty), and its status/active flag
 * (set_slot_actor sets it to 1 when spawning into the slot). */
typedef struct {
    void *actor;
    s32 id;
    s32 status;
    s32 unk0C;
} ScriptActorSlot;

void retire_actor(void *);                         /* extern */
extern ScriptActorSlot gActorSlots[];

/**
 * Script command 3 (execute_script_command): retire the actor occupying
 * each of the two actor slots, if any, and empty both slot records:
 * actor pointer cleared, status cleared, and id set to -1 (empty).
 */
void retire_and_clear_slot_actors(void) {
    if (gActorSlots[0].actor != NULL) {
        retire_actor(gActorSlots[0].actor);
        gActorSlots[0].actor = NULL;
        gActorSlots[0].status = 0;
        gActorSlots[0].id = -1;
    }
    if (gActorSlots[1].actor != NULL) {
        retire_actor(gActorSlots[1].actor);
        gActorSlots[1].actor = NULL;
        gActorSlots[1].status = 0;
        gActorSlots[1].id = -1;
    }
}

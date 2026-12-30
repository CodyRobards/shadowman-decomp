#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr,type_ptr,offset) (*(type_ptr)((s8 *)(expr)+(offset)))
#define M2C_BITWISE(type,expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
M2C_UNK complete_state_transition(void*); s32 tick_countdown_timer(void*); M2C_UNK register_actor_spawn(void*,M2C_UNK); extern s32 gLevelId;
typedef struct { unsigned char pad0[0x14]; s16 field14; unsigned char pad16[2]; s32 flags18; } TimedChild;
typedef struct { unsigned char pad0[0x14]; float field14; unsigned char pad18[0x62]; s16 field7A; unsigned char pad7C[0xC]; TimedChild *child; } TimedPartner;
typedef struct { s32 pad0; s32 stateWord; } TimedTransitionSource;
typedef struct { unsigned char pad0[8]; s32 state; TimedPartner *partner; TimedTransitionSource *transitionSource; } TimedSpawnBehaviour;

/**
 * One step of a timed spawn behaviour (called through a table, returns 1).
 * State 1 waits for tick_countdown_timer to expire, then marks the partner
 * object's field7A with the current state, registers an actor spawn for
 * the partner in level 6 when its child's field14 is 0xE7, and picks the
 * next state from the child: state 3 when there is no child or its
 * flags18 is not 0x20000, state 4 when the partner's field14 equals the
 * constant at 0x202928, otherwise it clears the transition source's
 * stateWord and goes to state 0. State 3 completes the transition via
 * complete_state_transition; states 0 and 2 do nothing.
 */
s32 advance_timed_spawn_transition(TimedSpawnBehaviour *behaviour) {
 s32 state = behaviour->state;
 TimedPartner *partner;
 TimedChild *child;
 switch ((u32)state) {
  case 0:
  case 2:
   break;
  case 1:
   if (tick_countdown_timer(behaviour) != 0) {
    partner = behaviour->partner;
    partner->field7A = (s16)state;
    if (gLevelId == 6 && partner->child->field14 == 0xE7) register_actor_spawn(partner, 1);
    child = partner->child;
    if (child != 0 && child->flags18 == 0x20000) {
     if (partner->field14 == *(f32 *)0x202928) {
      behaviour->state = 4;
     } else {
      behaviour->transitionSource->stateWord = 0;
      behaviour->state = 0;
     }
    } else {
     behaviour->state = 3;
    }
   }
   break;
  case 3:
   complete_state_transition(behaviour);
   break;
 }
 return 1;
}

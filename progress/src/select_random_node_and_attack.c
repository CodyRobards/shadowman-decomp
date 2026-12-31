typedef struct { f32 x, y, z; } V3;
typedef struct { s32 pad; V3 pos; u8 rest[0x24]; } Entry;
typedef struct { u8 pad0[0xC]; s16 *list; u8 pad10[0x2B]; u8 id; u8 pad3C[8]; s32 flags; u8 pad48[0x28]; V3 pos; u8 pad7C[0x14]; u16 cur; s16 f92; u16 n; s16 f96; u8 pad98[6]; s16 f9E; u8 padA0[2]; s16 fA2; u8 padA4[0xC]; V3 fB0; u8 padBC[0x14]; f32 fD0; } Obj;
s32 random_next(void);
s32 commit_actor_attack();
extern Entry *gNodes;
extern Obj *gActor;

/**
 * Chooses a random node from the actor's node list and makes it the
 * actor's destination: copies the node's position into the actor's
 * home (0xB0) and target (pos) positions, resets its movement/attack
 * fields, clears flag 0x40, commits an attack, and marks the actor
 * ready (field at 0x9E = 1). Called from the actor state machine
 * when it plays a random animation (state 12).
 */
void select_random_node_and_attack(void) {
  s16 *nodeList;
  Entry *nodeEntry;
  Obj *actor;
  s32 nodeId;
  f32 x, y, z;
  u16 currentNodeId;
  nodeList = gActor->list;
  gActor->f96 = 1;
  if (nodeList != NULL) {
    nodeList += (s16)(random_next() % gActor->n);
    actor = gActor;
    nodeId = *nodeList;
    x = gNodes[nodeId].pos.x;
    currentNodeId = *nodeList;
    actor->fB0.x = x;
    y = gNodes[nodeId].pos.y;
    actor->fB0.y = y;
    z = gNodes[nodeId].pos.z;
    actor->fB0.z = z;
    actor->fA2 = 0x1E;
    actor->pos.z = actor->fB0.z;
    actor->cur = currentNodeId;
    actor->f9E = 0;
    actor->f92 = 0;
    actor->pos.y = actor->fB0.y;
    actor->fD0 = 10.0f;
    actor->pos.x = actor->fB0.x;
    actor->flags &= ~0x40;
    commit_actor_attack(actor->id, actor);
    gActor->f9E = 1;
  }
}

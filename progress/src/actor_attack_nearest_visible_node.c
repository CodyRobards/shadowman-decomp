typedef struct
{
  f32 x;
  f32 y;
  f32 z;
} Vec277528;
typedef struct
{
  u8 pad0[0xC];
  s32 unkC;
  u8 pad10[6];
  s16 currentNode;
  s16 goalNode;
  s16 pathNode;
  u8 pad1C[6];
  s16 queuedGoalNode;
  s16 savedGoalNode;
  u8 pad26[0x16];
  u8 subState;
  u8 pad3D[3];
  u8 kind;
  u8 pad41[3];
  s32 flags;
  u8 pad48[7];
  s8 goalTimer;
  u8 pad50[0x1C];
  f32 speed;
  Vec277528 dest;
} S277528;
typedef struct
{
  s32 unk0;
  f32 x;
  f32 y;
  f32 z;
  u8 pad[0x24];
} E277528;
void actor_enter_state_3(void);
s16 find_visible_node_within_range(s32, f32);
void commit_actor_attack(s32);
extern E277528 *gNodes;
extern s32 *gNodeGoalDistances;
extern s32 gBody;
extern S277528 *gActor;
/**
 * State-11 actor attack setup, shared by the actor behaviour updates.
 * Finds the nearest visible level node within 2000 units of the actor body
 * and makes it the actor's destination: the node's position is copied to
 * dest, currentNode/pathNode are set to it, and (if it was not already
 * known) savedGoalNode. If the node has no path back to the goal
 * (gNodeGoalDistances[node] == -1) and unkC is 0, kinds other than 0x21
 * clear their node fields, take the first ROM speed constant and give up
 * via actor_enter_state_3; kind 0x21 instead queues savedGoalNode as the
 * goal with goalTimer 6 and still attacks. The normal path sets
 * subState 3, takes the second speed constant, sets flag 0x40 and commits
 * the attack in state attackState (callers pass 5). With no visible node
 * it clears queuedGoalNode, takes the third speed constant, clears flags
 * 0x800/0x400 and goalTimer, and enters state 3. The do/while(0) wrappers
 * and the volatile flag store are required for the byte-exact match.
 */
void actor_attack_nearest_visible_node(s32 attackState)
{
  s16 nodeIndex;
  s32 clearedFlags;
  s32 clearedFlags2;
  nodeIndex = find_visible_node_within_range(gBody + 0x24, 2000.0f);
  if (nodeIndex >= 0)
  {
    if (gActor->savedGoalNode < 0)
    {
      gActor->savedGoalNode = nodeIndex;
    }
    gActor->dest.x = gNodes[nodeIndex].x;
    gActor->dest.y = gNodes[nodeIndex].y;
    gActor->dest.z = gNodes[nodeIndex].z;
    gActor->currentNode = nodeIndex;
    gActor->pathNode = nodeIndex;
    if ((gActor->unkC == 0) && (gNodeGoalDistances[nodeIndex] == (-1)))
    {
      if (gActor->kind != 0x21)
      {
        S277528 *actor = gActor;
        s32 flags = actor->flags;
        f32 speed = *((f32 *) 0x2142C0);
        actor->queuedGoalNode = -1;
        actor->currentNode = -1;
        actor->pathNode = -1;
        actor->goalNode = -1;
        actor->goalTimer = 0;
        flags &= ~0x800;
        flags &= ~0x400;
        do
        {
          do
          {
            actor->flags = flags;
          }
          while (0);
        }
        while (0);
        actor->speed = speed;
        actor_enter_state_3();
        return;
      }
      gActor->queuedGoalNode = (gActor->goalNode = gActor->savedGoalNode);
      gActor->goalTimer = 6;
    }
    {
      f32 speed;
      do {
        S277528 *actor = gActor;
        speed = *((f32 *) 0x2142C4);
        actor->subState = 3;
      } while (0);
      gActor->speed = speed;
    }
    clearedFlags = gActor->flags & (~0x800);
    clearedFlags &= ~0x400;
    *(volatile s32 *) &gActor->flags = clearedFlags;
    gActor->flags = clearedFlags | 0x40;
    commit_actor_attack(attackState & 0xFF);
  }
  else
  {
    gActor->queuedGoalNode = -1;
    gActor->speed = *((f32 *) 0x2142C8);
    clearedFlags2 = gActor->flags & (~0x800);
    gActor->flags = clearedFlags2 & (~0x400);
    gActor->goalTimer = 0;
    actor_enter_state_3();
  }
}

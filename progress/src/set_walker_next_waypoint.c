s16 find_nearest_visible_node();
extern s32 gNodeSearchGoal;
extern s32 gPendingNodeGoal;
extern s32 gNodes;
extern s32 gBody;
typedef struct 
{
  char pad0[0x28];
  s16 currentNode;
  s16 nextNode;
  s16 goalNode;
  char pad2E[0x2];
  f32 destX;
  f32 destY;
  f32 destZ;
} WalkerState;
/**
 * Advances a walker's navigation to its goal node and returns how it got there:
 * 1) currentNode is -3, so the nearest visible node to the body (within 2000
 *    units) becomes both current and next and its position becomes the
 *    destination; 2) the walker is already at the goal, so next = goal and the
 *    destination is set to the goal node's position; 3) otherwise a fresh
 *    node-distance search is built from the goal (35 layers) and next is the
 *    neighbour of current that descends that search toward the goal, with its
 *    position as the destination. Returns 0 when there is no goal (-1) or no
 *    next node toward it. Called by steer_actor_toward_goal each frame.
 * The search-state globals gPendingNodeGoal/gNodeSearchGoal are reset by hand: -1 and
 * then the goal, which find_next_node_toward_goal checks its argument against.
 * The manual node-pointer arithmetic is kept as in the matching original: this
 * function reloads nextNode for the y/z destination components.
 */
s32 set_walker_next_waypoint(void *walkerArg, s32 goalNode)
{
  WalkerState *walker = walkerArg;
  s16 nodeIndex;
  s16 goal;
  if (goalNode != (-1))
  {
    if (walker->currentNode == (-3))
    {
      nodeIndex = find_nearest_visible_node(gBody + 0x24, 0x44FA0000);
      walker->currentNode = nodeIndex;
      walker->nextNode = nodeIndex;
      walker->destX = *((f32 *) (4 + (((char *) gNodes) + (nodeIndex * 0x34))));
      walker->destY = *((f32 *) ((((char *) gNodes) + (walker->nextNode * 0x34)) + 8));
      walker->destZ = *((f32 *) ((((char *) gNodes) + (walker->nextNode * 0x34)) + 0xC));
      return 1;
    }
    walker->goalNode = goalNode;
    get_node_count();
    build_node_distances_from_goal(walker->goalNode, 0x23);
    gPendingNodeGoal = -1;
    gNodeSearchGoal = walker->goalNode;
    goal = walker->goalNode;
    if (walker->currentNode == walker->goalNode)
    {
      walker->nextNode = walker->goalNode;
      walker->destX = *((f32 *) ((((char *) gNodes) + (goal * 0x34)) + 4));
      walker->destY = *((f32 *) ((((char *) gNodes) + (walker->nextNode * 0x34)) + 8));
      walker->destZ = *((f32 *) ((((char *) gNodes) + (walker->nextNode * 0x34)) + 0xC));
      return 2;
    }
    nodeIndex = find_next_node_toward_goal(walker->currentNode, goal);
    walker->nextNode = nodeIndex;
    if (((u32) nodeIndex) <= get_node_count())
    {
      walker->destX = *((f32 *) ((((char *) gNodes) + (nodeIndex * 0x34)) + 4));
      walker->destY = *((f32 *) ((((char *) gNodes) + (nodeIndex * 0x34)) + 8));
      walker->destZ = *((f32 *) ((((char *) gNodes) + (nodeIndex * 0x34)) + 0xC));
      return 3;
    }
    return 0;
  }
  return 0;
}

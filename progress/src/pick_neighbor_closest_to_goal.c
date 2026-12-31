extern s32 gNodes;
extern s32 gNodeGoalDistances;
inline static int inline_fn(s32 arg0, s32 arg1)
{
  return (arg0 * 0x34) + arg1;
}

/**
 * Returns the neighbour of the given node closest to the goal: scans the node's up-to-four neighbour
 * indices (+0x24, -1 ends the list) and keeps the one with the smallest gNodeGoalDistances entry that
 * is closer than the current best, or the node itself if none is. Used by find_next_node_toward_goal
 * for greedy steps along the node graph.
 */
s32 pick_neighbor_closest_to_goal(s32 arg0)
{
  s32 bestIndex;
  s32 neighborIndex;
  u32 neighborCount;
  void *nodePtr;
  void *neighborCursor;
  bestIndex = arg0;
  nodePtr = inline_fn(bestIndex, gNodes);
  neighborIndex = *((s32 *) (((char *) nodePtr) + 0x24));
  neighborCount = 0;
  if (neighborIndex != (-1))
  {
    u32 *tbl = (u32 *)gNodeGoalDistances;
    s32 neg1 = -1;
    neighborCursor = nodePtr;
    for (;;)
    {
      if (neighborCount < 4U)
      {
        if (tbl[neighborIndex] < tbl[bestIndex])
        {
          bestIndex = neighborIndex;
        }
        neighborCursor += 4;
        neighborIndex = *((s32 *) (((char *) neighborCursor) + 0x24));
        neighborCount += 1;
        if (neighborIndex != neg1)
        {
          continue;
        }
      }
      break;
    }

  }
  return bestIndex;
}


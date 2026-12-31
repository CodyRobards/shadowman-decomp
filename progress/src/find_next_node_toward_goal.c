extern s32 gNodeSearchGoal;
extern s32 gPendingNodeGoal;
extern s16 pick_neighbor_closest_to_goal(s16);

/**
 * Returns the next node from currentNode toward goalNode using the precomputed goal distances
 * (pick_neighbor_closest_to_goal). If goalNode is not the active search goal (gNodeSearchGoal), it
 * queues it in gPendingNodeGoal when no goal is already pending and returns -1 so the caller can
 * rebuild the search; also returns -1 for an invalid (negative) currentNode.
 */
s16 find_next_node_toward_goal(s16 currentNode, s16 goalNode) {
    if (gNodeSearchGoal != goalNode) {
        if (gPendingNodeGoal == -1) {
            gPendingNodeGoal = goalNode;
        }
        return -1;
    }
    if (currentNode >= 0)
    {
    return pick_neighbor_closest_to_goal(currentNode);
    }
    return -1;
}


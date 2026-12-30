typedef struct {
    s32 pad[9];
    s32 neighbours[4];
} NodeGraphEntry;

extern s32 gNodeNeighbourCallbackIndex;
extern NodeGraphEntry *gNodes;
extern void (*gNodeNeighbourCallbacks[])(s32, s32);

/**
 * Calls the currently selected neighbour visitor (gNodeNeighbourCallbacks[
 * gNodeNeighbourCallbackIndex]) for each neighbour of nodeId in the node
 * graph, stopping at the -1 terminator or after four neighbours; used by
 * build_node_distances_from_goal and process_current_distance_bucket to
 * expand BFS frontiers. Returns how many neighbours were dispatched.
 */
u32 dispatch_node_neighbours(s32 nodeId) {
    u32 neighbourIndex;
    s32 neighbourId;

    for (neighbourIndex = 0; (neighbourId = gNodes[nodeId].neighbours[neighbourIndex]) != -1 && neighbourIndex < 4; neighbourIndex++) {
        gNodeNeighbourCallbacks[gNodeNeighbourCallbackIndex](nodeId, neighbourId);
    }
    return neighbourIndex;
}

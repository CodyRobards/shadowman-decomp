typedef struct { f32 x, y, z; } CDVec;
typedef struct { u8 pad0[0x24]; CDVec pos; } CDObj;
typedef struct { s32 unk0; CDVec pos; u8 pad10[0x24]; } CDNode;
typedef struct { u8 pad0[0xC]; u16 *nodeIds; u8 pad10[0x86]; u16 savedNodeOffset; u8 pad98[8]; s16 nodeOffset; } CDPath;
extern CDObj gCamera;
extern CDNode *gNodes;
extern CDPath *gActor;
extern s16 gFurthestIdx;
extern u8 gNodeGroup;
extern s16 gNearestIdx;

/**
 * Picks the camera's node group from the actor's node list by height, then records the nearest and
 * furthest of the group's four nodes by Manhattan XZ distance for run_actor_move_step's NODE_SEL
 * picks.
 */
void pick_camera_node_targets(void)
{
  u8 index;
  u16 *cursor;
  s16 nodeId;
  f32 bestDist;
  f32 manhattanDist;
  f32 absDeltaX;
  f32 absDeltaZ;
  CDNode *nodeTable = gNodes;

  /* Group pass: remember where the scan started, then advance the
     group (one per four list entries) for each node still above the
     camera. The list is -1 terminated. */
  cursor = gActor->nodeIds;
  cursor += gActor->nodeOffset;
  gActor->savedNodeOffset = gActor->nodeOffset;
  bestDist = *(f32 *)0x2153E0;
  for (index = 0; index < 11; index++) {
    nodeId = *cursor++;
    if (nodeId == -1) break;
    if (gCamera.pos.y < nodeTable[nodeId].pos.y + bestDist) {
      gNodeGroup = index >> 2;
    }
  }

  /* Furthest pass over the selected group of four. */
  bestDist = *(f32 *)0x2153E4;
  cursor = gActor->nodeIds;
  cursor += gNodeGroup * 4;
  for (index = 0; index < 4; index++) {
    nodeId = *cursor++;
    absDeltaX = __builtin_fabsf(gCamera.pos.x - gNodes[nodeId].pos.x);
    absDeltaZ = __builtin_fabsf(gCamera.pos.z - gNodes[nodeId].pos.z);
    manhattanDist = absDeltaX + absDeltaZ;
    if (bestDist < manhattanDist) {
      bestDist = manhattanDist;
      gFurthestIdx = index;
    }
  }

  /* Nearest pass over the same group of four. */
  bestDist = *(f32 *)0x2153E8;
  cursor = gActor->nodeIds;
  cursor += gNodeGroup * 4;
  for (index = 0; index < 4; index++) {
    nodeId = *cursor++;
    absDeltaX = __builtin_fabsf(gCamera.pos.x - gNodes[nodeId].pos.x);
    absDeltaZ = __builtin_fabsf(gCamera.pos.z - gNodes[nodeId].pos.z);
    manhattanDist = absDeltaX + absDeltaZ;
    if (manhattanDist < bestDist) {
      bestDist = manhattanDist;
      gNearestIdx = index;
    }
  }
}

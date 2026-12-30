typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} NVec;
typedef struct 
{
  s32 unk0;
  f32 x;
  f32 y;
  f32 z;
  u8 pad[0x24];
} NearObj;
f32 trace_collision(void *, NVec *, f32);
extern NearObj *gNodes;
extern u8 gCameraPos[];
/**
 * Scans the node-id list backwards for the node nearest (squared XZ distance) to pos raised by 70,
 * within a 300-unit height band, that a radius-30 collision trace from both the camera and the raised
 * position reaches; returns its id, or -1 if none qualifies. Callers snap a body to the returned node.
 */
s16 find_nearest_clear_node(NVec *originPos, s16 *nodeIds, s16 nodeCount)
{
  NVec probePos;
  NVec targetPos;
  NVec nodePos;
  f32 bestDistSq;
  f32 distSq;
  f32 deltaX;
  f32 deltaZ;
  s16 nearestNodeId;
  s16 remaining;
  s16 *nodeIdPtr;
  nearestNodeId = -1;
  probePos = *originPos;
  bestDistSq = 3.4028235e+38f;
  probePos.y += 70.0f;
  remaining = nodeCount;
  if (0 != remaining)
  {
    f32 traceRadius;
    traceRadius = 30.0f;
    do
    {
      remaining--;
      nodeIdPtr = (s16 *) ((remaining * 2) + ((s32) nodeIds));
      nodePos.x = gNodes[*nodeIdPtr].x;
      nodePos.y = gNodes[*nodeIdPtr].y;
      nodePos.z = gNodes[*nodeIdPtr].z;
      if (__builtin_fabs(probePos.y - nodePos.y) < (300.0))
      {
        deltaX = probePos.x - nodePos.x;
        deltaZ = probePos.z - nodePos.z;
        distSq = (deltaX * deltaX) + (deltaZ * deltaZ);
        if (distSq < bestDistSq)
        {
          targetPos.x = nodePos.x;
          targetPos.z = nodePos.z;
          targetPos.y = nodePos.y + (50.0f);
          if (trace_collision(gCameraPos, &targetPos, traceRadius) != 0.0f)
          {
            if (trace_collision(&probePos, &targetPos, traceRadius) != 0.0f)
            {
 do { bestDistSq = distSq; } while (0);
              nearestNodeId = *nodeIdPtr;
 do { } while (0);
            }
          }
        }
      }
    }
    while (remaining != 0);
  }
  return nearestNodeId;
}

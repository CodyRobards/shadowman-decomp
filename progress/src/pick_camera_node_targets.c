typedef struct { f32 x, y, z; } CDVec;
typedef struct { u8 pad0[0x24]; CDVec pos; } CDObj;
typedef struct { s32 unk0; CDVec pos; u8 pad10[0x24]; } CDNode;
typedef struct { u8 pad0[0xC]; u16 *list; u8 pad10[0x86]; u16 unk96; u8 pad98[8]; s16 unkA0; } CDPath;
extern CDObj gCamera;
extern CDNode *gNodes;
extern CDPath *gActor;
extern s16 gFurthestIdx;
extern u8 gNodeGroup;
extern s16 gNearestIdx;

void pick_camera_node_targets(void)
{
  u8 i;
  u16 *p;
  s16 n;
  f32 best;
  f32 d;
  f32 tx;
  f32 tz;
  CDNode *nodes = gNodes;

  p = gActor->list;
  p += gActor->unkA0;
  gActor->unk96 = gActor->unkA0;
  best = *(f32 *)0x2153E0;
  for (i = 0; i < 11; i++) {
    n = *p++;
    if (n == -1) break;
    if (gCamera.pos.y < nodes[n].pos.y + best) {
      gNodeGroup = i >> 2;
    }
  }

  best = *(f32 *)0x2153E4;
  p = gActor->list;
  p += gNodeGroup * 4;
  for (i = 0; i < 4; i++) {
    n = *p++;
    tx = __builtin_fabsf(gCamera.pos.x - gNodes[n].pos.x);
    tz = __builtin_fabsf(gCamera.pos.z - gNodes[n].pos.z);
    d = tx + tz;
    if (best < d) {
      best = d;
      gFurthestIdx = i;
    }
  }

  best = *(f32 *)0x2153E8;
  p = gActor->list;
  p += gNodeGroup * 4;
  for (i = 0; i < 4; i++) {
    n = *p++;
    tx = __builtin_fabsf(gCamera.pos.x - gNodes[n].pos.x);
    tz = __builtin_fabsf(gCamera.pos.z - gNodes[n].pos.z);
    d = tx + tz;
    if (d < best) {
      best = d;
      gNearestIdx = i;
    }
  }
}


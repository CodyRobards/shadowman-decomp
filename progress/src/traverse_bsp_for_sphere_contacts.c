s32 get_bsp_node_plane_side(s32);
s32 collect_sphere_face_contacts(s32, s32 *, u16, u16);
extern s32 gContactQuerySphere;
extern s32 gCollisionLeafTable;
extern void *gCurrentCollisionLeaf;
extern s32 gCollisionNodeTable;
typedef struct 
{
  u16 m0;
  u16 m2;
} Rec_func_80234DC8_temp_v1;
typedef struct 
{
  char pad0[0x1A];
  s16 m1A;
  s16 m1C;
  s16 m1E;
  u16 m20;
} Rec_func_80234DC8_temp_v1_2;
/**
 * Recursively walks the collision BSP for the contact query sphere: a negative index is a leaf (stride
 * 0x28) whose faces are tested, otherwise the node (stride 0x22) is visited only when its bounding
 * sphere overlaps the query sphere, with the child on the query centre's side of the node plane
 * visited first.
 */
void traverse_bsp_for_sphere_contacts(s32 rootNodeIndex)
{
  s32 nodeIndex;
  char *__repair_addr;
  f32 dz;
  f32 dy;
  f32 nodeRadius;
  f32 dx;
  void *leafEntry;
  s32 temp;
  s8 *querySphereBytes;
  f32 centreDistSq;
  nodeIndex = rootNodeIndex;
  if (nodeIndex < 0)
  {
    {
      leafEntry = gCollisionLeafTable + (~nodeIndex) * 0x28;
    }
    {
      {
        {
          gCurrentCollisionLeaf = leafEntry;
        }
      }
    }
    {
      collect_sphere_face_contacts(leafEntry + 0x18, &gContactQuerySphere, ((Rec_func_80234DC8_temp_v1 *) leafEntry)->m0, ((Rec_func_80234DC8_temp_v1 *) leafEntry)->m2);
    }
    return;
  }
  {
 do { } while (0);
  }
  dx = ((f32) ((Rec_func_80234DC8_temp_v1_2 *) ((gCollisionNodeTable) + ((nodeIndex * 0x22))))->m1A) - (*((f32 *) (((s8 *) (&gContactQuerySphere)) + 0)));
  dy = ((f32) ((Rec_func_80234DC8_temp_v1_2 *) ((gCollisionNodeTable) + ((nodeIndex * 0x22))))->m1C) - (*((f32 *) (((s8 *) (&gContactQuerySphere)) + 4)));
  nodeRadius = (f32) ((Rec_func_80234DC8_temp_v1_2 *) ((gCollisionNodeTable) + ((nodeIndex * 0x22))))->m20;
  dz = ((f32) ((Rec_func_80234DC8_temp_v1_2 *) ((gCollisionNodeTable) + ((nodeIndex * 0x22))))->m1E) - (*((f32 *) (((s8 *) (&gContactQuerySphere)) + 8)));
  {
  }
  centreDistSq = ((dx * dx) + (dy * dy)) + (dz * dz);
  querySphereBytes = (s8 *) (&gContactQuerySphere);
  __repair_addr = (char *) (querySphereBytes + 0xC);
  if (!(((nodeRadius * nodeRadius) + (((*((f32 *) __repair_addr)) * (*((f32 *) (((s8 *) (&gContactQuerySphere)) + 0xC)))) * (*((f32 *) 0x2023A0)))) < centreDistSq))
  {
    if (get_bsp_node_plane_side(nodeIndex) < 0)
    {
      traverse_bsp_for_sphere_contacts(*((s16 *) (((s8 *) ((nodeIndex * 0x22) + gCollisionNodeTable)) + 4)));
      traverse_bsp_for_sphere_contacts(*((s16 *) (((s8 *) ((nodeIndex * 0x22) + gCollisionNodeTable)) + 2)));
    }
    else
    {
      traverse_bsp_for_sphere_contacts(*((s16 *) (((s8 *) ((nodeIndex * 0x22) + gCollisionNodeTable)) + 2)));
      traverse_bsp_for_sphere_contacts(*((s16 *) (((s8 *) ((nodeIndex * 0x22) + gCollisionNodeTable)) + 4)));
    }
  }
}


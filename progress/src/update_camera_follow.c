#define F32_AT(addr) (*(const f32 *)(addr))
#define F64_AT(addr) (*(const f64 *)(addr))
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3;
typedef struct 
{
  Vec3 pos;
  f32 unk0C;
} Vertex;
typedef struct 
{
  u16 index;
  s16 height;
  s16 unk04;
} FaceIndex;
typedef struct 
{
  u8 pad00[0x18];
  FaceIndex *heights;
  Vertex *vertices;
  FaceIndex *faces;
} Mesh;
typedef struct 
{
  u8 count;
  u8 pad01[5];
  u16 firstFace;
  u16 vertex;
} Region;
typedef struct 
{
  u8 pad00[0x14];
  s16 type;
} ObjectType;
typedef struct 
{
  u8 pad00[0x28];
  f32 height;
  u8 pad2C[8];
  f32 matrix[3][3];
  u8 pad58[0x30];
  ObjectType *type;
} Object;
typedef struct 
{
  Mesh *mesh;
  Object *object;
  Region *region;
} Entry;
struct S_D_80044EB0
{
  s32 active;
  u8 pad04[0x12];
  s16 loaded;
  u8 pad18[4];
  Entry entries[5];
};
typedef struct 
{
  s32 active;
  u8 pad04[0x12];
  s16 loaded;
  u8 pad18[0x148];
  s32 otherActive;
  u8 pad164[0x12];
  s16 otherLoaded;
} GroupState;
typedef struct 
{
  u8 pad00[4];
  u16 flags;
  u8 pad06[0x32];
} Scene;
typedef struct 
{
  u8 pad00[4];
  s16 index;
  u8 pad06[0x2A];
  Scene *scenes;
} SceneState;
typedef struct 
{
  u8 pad00[0xC];
  Vec3 direction;
  u8 pad18[0xC];
  Vec3 pos;
} ViewState;
extern GroupState *gContactGroupState;
extern S_D_80044EB0 gContacts;
extern S_D_80044EB0 gAltContacts;
extern SceneState gCameraMotion;
extern ViewState gCamera;
extern Vec3 D_8007BDA8;
extern Vec3 gCameraOffset;
extern Mesh *gActiveModel;
extern f32 gLevelOrigin[];
extern s16 gCameraMotionCounter;
extern u32 gInputHeld;
void normalize_vec(Vec3 *);
f32 trace_line_mode1(Vec3 *, Vec3 *, f32);
void try_move_camera(f32, f32);
inline static void transform(Vec3 *out, const Vec3 *in, f32 matrix[3][3])
{
  out->x = ((in->x * matrix[0][0]) + (in->y * matrix[0][1])) + (in->z * matrix[0][2]);
  out->y = ((in->x * matrix[1][0]) + (in->y * matrix[1][1])) + (in->z * matrix[1][2]);
  out->z = ((in->x * matrix[2][0]) + (in->y * matrix[2][1])) + (in->z * matrix[2][2]);
}

inline static f32 inline_fn(f32 arg0)
{
  return arg0;
}

/**
 * Repositions the camera every frame: it scans both contact groups for the surface under the camera
 * and, when that surface has dropped too far away, asks try_move_camera to correct the height; then,
 * when nothing is held and no obstacle blocks the way, it traces forward and moves the camera the
 * traced distance. It returns early while the contact groups are not in the expected state, while a
 * button is held, or when an obstacle is already within reach.
 */
void update_camera_follow(void)
{
  Vec3 pos;
  Vec3 end;
  Vec3 localPos;
  Vec3 worldPos;
  GroupState *state = gContactGroupState;
  f32 base = F32_AT(0x217F60);
  s32 group;
  f32 first;
  f32 second;
  f32 movement;
  f32 direction;
  f32 limit;
  if ((((state->loaded == 0) || (state->active == 0)) || (!(gCameraMotion.scenes[gCameraMotion.index].flags & 1))) || ((state->otherLoaded != 0) && (state->otherActive != 0)))
  {
    return;
    if (1)
    {
    }
  }
  group = 0;
  do
  {
    S_D_80044EB0 *owner = (group) ? (&gContacts) : (&gAltContacts);
    s32 i = 0;
    u8 *cursor = (u8 *) owner;
    do
    {
      Mesh *mesh;
      Region *region;
      Vertex *vertex;
      Object *object;
      void *value;
      f32 height;
      FaceIndex *faces;
      FaceIndex *heights;
      s32 j;
      int count;
      f32 maxHeight;
      f32 relative;
      if ((owner->loaded == 0) || (owner->active == 0))
      {
        goto next_entry;
      }
      mesh = owner->entries[i].mesh;
      if (mesh == ((Mesh *) (-1)))
      {
        break;
      }
      region = owner->entries[i].region;
      if (region == NULL)
      {
        break;
      }
      gActiveModel = mesh;
      vertex = &mesh->vertices[region->vertex];
      if (vertex == NULL)
      {
        goto next_entry;
      }
      value = owner->entries[i].object;
      if (value == NULL)
      {
        goto next_entry;
      }
      value = ((Object *)value)->type;
      if (value == NULL)
      {
        height = vertex->pos.y;
      }
      else
      {
        if (((ObjectType *)value)->type == 5)
        {
          goto next_entry;
        }
        localPos.x = vertex->pos.x;
        localPos.y = vertex->pos.y;
        localPos.z = vertex->pos.z;
        do
        {
          transform(&worldPos, &localPos, owner->entries[i].object->matrix);
        }
        while (0);
        height = worldPos.y;
      }
      if (!(__builtin_fabs(height) < F64_AT(0x217F68)))
      {
        goto next_entry;
      }
      faces = &gActiveModel->faces[region->firstFace];
      heights = gActiveModel->heights;
      j = 1;
      maxHeight = heights[faces->index].height;
      count = region->count;
      if (j < count)
      {
        FaceIndex *loopHeights = heights;
        int loopCount = count;
        FaceIndex *face = faces + 1;
        do
        {
          do
          {
            f32 next = loopHeights[face->index].height;
            if (maxHeight < next)
            {
              maxHeight = next;
            }
            j++;
            face++;
          }
          while (j < loopCount);
        }
        while (0);
      }
      relative = maxHeight - (inline_fn(gCamera.pos.y) - F32_AT(0x217F70));
      object = owner->entries[i].object;
      if (object->type != NULL)
      {
        relative += object->height;
      }
      else
      {
        relative += gLevelOrigin[1];
      }
      if (relative < F32_AT(0x217F74))
      {
        second = base * F32_AT(0x217F78);
        first = relative + F32_AT(0x217F7C);
        try_move_camera(first, second);
        return;
      }
      next_entry:
      i++;

    }
    while (i < 5);
  }
  while ((++group) < 2);
  if (gInputHeld & 2)
  {
    return;
  }
  movement = (D_8007BDA8.x * D_8007BDA8.x) + (D_8007BDA8.z * D_8007BDA8.z);
  direction = (gCamera.direction.x * gCamera.direction.x) + (gCamera.direction.z * gCamera.direction.z);
  if (!(((direction * F32_AT(0x217F80)) < movement) || (movement < F32_AT(0x217F84))))
  {
    return;
  }
  limit = F32_AT(0x217F88);
  if ((((movement < limit) && (gCameraMotionCounter < 5)) || (F32_AT(0x217F8C) < direction)) || (limit < (((gCameraOffset.x * gCameraOffset.x) + (gCameraOffset.y * gCameraOffset.y)) + ((&gCameraOffset)->z * gCameraOffset.z))))
  {
    return;
  }
  pos.x = gCamera.pos.x;
  pos.z = gCamera.pos.z;
  pos.y = gCamera.pos.y - F32_AT(0x217F90);
  end = gCamera.direction;
  normalize_vec(&end);
  {
    f32 x = *(volatile f32 *)&end.x;
    f32 scale = F32_AT(0x217F94);
    f32 distance = F32_AT(0x217F98);
    end.x = x * scale;
    end.y *= scale;
    end.z *= scale;
    end.x += pos.x;
    end.y += pos.y;
    end.z += pos.z;
    if (trace_line_mode1(&pos, &end, distance) != 0.0f)
    {
      return;
    }
    first = distance;
    second = F32_AT(0x217F9C);
  }
  try_move_camera(first, second);

}





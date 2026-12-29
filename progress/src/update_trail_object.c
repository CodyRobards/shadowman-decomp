typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} TrailVec;
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
  f32 w;
} TrailQuat;
typedef struct 
{
  u8 pad_00[0x33];
  u8 flags;
  u8 pad_34[0x1C];
} TrailEntry;
typedef struct { u32 unk_00; TrailVec *target; u32 unk_08; TrailVec points[5][10]; u32 counts[5]; } TrailHistory;
typedef struct TrailObject TrailObject;
typedef struct 
{
  u8 pad_00[8];
  TrailEntry *entries;
  u8 pad_0C[0xC];
  void (*onExpire)(TrailObject *);
} TrailDefinition;
typedef struct 
{
  u32 unk_00;
  TrailVec *target;
} TrailHistoryHeader;
struct TrailObject
{
  u8 pad_00[8];
  TrailDefinition *definition;
  TrailHistory *history;
  u8 pad_10[0x20];
  f32 lifetime;
  u8 pad_34[0x10];
  s32 entry;
  u8 pad_48[6];
  u16 arrived;
  u8 flags;
  s8 mode;
  u8 pad_52[2];
  TrailVec position;
  TrailVec target;
  TrailVec velocity;
};
typedef struct 
{
  u8 pad_00[0x14];
  f32 step;
} TrailTime;
extern TrailTime gEffectState;
f32 randomOffset(f32);
f32 vec3_normalize(TrailVec *);
void quat_from_vectors(TrailVec *, TrailVec *, TrailQuat *);
void quat_limit_w(TrailQuat *, f32);
void quat_rotate_vec(void *, void *, void *);
void update_effect(TrailObject *);
/**
 * Updates one trail effect object for a frame: it pushes the object's position onto the front of each
 * of its five 10-point trail strips (shuffling the older points back with random jitter), then
 * advances the object. When flag 4 is clear it runs contact processing through update_effect and
 * applies gravity if the effect entry asks for it; with the flag set it moves toward its target,
 * turning its velocity onto the target direction with a rotation clamped by quat_limit_w and
 * multiplying it by 12 (mode 0), or in mode 1 first copying the tracked target from its history and
 * boosting by 15 when still mo
 */
void update_trail_object(TrailObject *object)
{
  u32 strip = 0;
  TrailDefinition *definition = object->definition;
  TrailHistory *history = object->history;
  TrailHistory *base = history;
  TrailVec delta;
  TrailVec direction;
  TrailQuat rotation;
  do
  {
    if (base != NULL)
    {
      s32 i = 9;
do {base->points[strip][i].x = base->points[strip][i-1].x + randomOffset(8.0f);
base->points[strip][i].y = base->points[strip][i-1].y + randomOffset(8.0f);
base->points[strip][i].z = base->points[strip][i-1].z + randomOffset(8.0f);
 i--; } while (i != 0);
      base->points[strip][0] = object->position;
      if ((++base->counts[strip]) > 10U)
      {
        base->counts[strip] = 10;
      }
    }
    strip++;
  }
  while (strip < 5U);
  if (!(object->flags & 4))
  {
    update_effect(object);
    if (object->definition->entries[object->entry].flags & 1)
    {
      object->velocity.y -= gEffectState.step * 0.9f;
    }
  }
  else
    if (object->mode == 0)
  {
    object->position.x += object->velocity.x * gEffectState.step;
    object->position.y += object->velocity.y * gEffectState.step;
    object->position.z += object->velocity.z * gEffectState.step;
    delta.x = object->target.x - object->position.x;
    delta.y = object->target.y - object->position.y;
    delta.z = object->target.z - object->position.z;
    if (50.0f < vec3_normalize(&delta))
    {
      if (object->arrived == 0)
      {
        direction = object->velocity;
        vec3_normalize(&direction);
        quat_from_vectors(&direction, &delta, &rotation);
        quat_limit_w(&rotation, 0.97814f);
        quat_rotate_vec(&rotation, &direction, &object->velocity);
        object->velocity.x *= 12.0f;
        object->velocity.y *= 12.0f;
        object->velocity.z *= 12.0f;
      }
    }
    else
      if (object->arrived == 0)
    {
      object->arrived++;
    }
  }
  else
    if ((object->mode == 1) && (history != NULL))
  {
    if (history->target != NULL)
    {
      object->target = *history->target;
    }
    object->position.x += object->velocity.x * gEffectState.step;
    object->position.y += object->velocity.y * gEffectState.step;
    object->position.z += object->velocity.z * gEffectState.step;
    delta.x = object->target.x - object->position.x;
    delta.y = object->target.y - object->position.y;
    delta.z = object->target.z - object->position.z;
    if (100.0f < vec3_normalize(&delta))
    {
      direction = object->velocity;
      vec3_normalize(&direction);
      quat_from_vectors(&direction, &delta, &rotation);
      quat_limit_w(&rotation, 0.97814f);
      quat_rotate_vec(&rotation, &direction, &object->velocity);
      object->velocity.x *= 15.0f;
      object->velocity.y *= 15.0f;
      object->velocity.z *= 15.0f;
    }
  }
  object->lifetime = object->lifetime - gEffectState.step;
  if (object->lifetime <= 0.0f)
  {
    object->lifetime = 0.0f;
  }
  if ((object->lifetime <= 0.0f) && (definition->onExpire != NULL))
  {
    definition->onExpire(object);
  }
}





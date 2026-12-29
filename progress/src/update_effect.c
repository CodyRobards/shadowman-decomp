typedef struct CollisionOwner CollisionOwner;
typedef struct CollisionEntry CollisionEntry;
typedef struct CollisionItem CollisionItem;
typedef void (*CollisionCallback)(CollisionOwner *, s32, void *);
typedef void (*ItemCallback)(CollisionItem *);
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} CollisionVec;
typedef struct 
{
  u8 pad00[0x30];
  u8 flags;
  u8 pad31[2];
  u8 moveFlags;
  u8 pad34[0x1C];
} CollisionState;
typedef struct 
{
  s32 mode;
  u8 pad04[4];
  CollisionState *states;
  u8 pad0C[0x10];
  CollisionCallback callback;
} CollisionClass;
typedef struct 
{
  u8 pad00[0x20];
  ItemCallback callback;
} CollisionItemClass;
struct CollisionItem
{
  u8 pad00[0xC];
  CollisionItemClass *type;
  u8 pad10[6];
  s16 state;
};
struct CollisionOwner
{
  u8 pad00[8];
  CollisionClass *type;
  u8 pad0C[0x24];
  f32 speed;
  u8 pad34[8];
  u32 scale;
  u8 pad40[4];
  s32 state;
  u8 pad48[8];
  u8 id;
  u8 pad51[3];
  CollisionVec pos;
  u8 pad60[0xC];
  CollisionVec velocity;
};
struct CollisionEntry
{
  s8 kind;
  u8 pad01[3];
  u8 data[8];
  CollisionVec pos;
  CollisionItem *item;
  s32 id;
  u8 pad20[4];
};
typedef struct 
{
  u8 pad00[0x14];
  f32 step;
} CollisionClock;
void for_each_object(void *);
void for_each_flagged_object(void *);
f32 vec3_length(f32, f32, f32);
void add_camera_shake(f32, void *, s32, s32);
void *spawn_effect_actor(f32, void *, s32, s32);
void play_effect_sound(void *, s32);
void sweep_effect_contacts(void *);
void raycast_effect_contacts(void *);
void resolve_effect_hit(void *, CollisionEntry *);
void check_effect_camera_contact(void *);
u8 effect_hit_suppressed(void *);
extern u8 D_2A706C;
extern u8 D_2A793C;
extern u8 D_2A7B60;
extern u8 gCameraMotion;
extern u32 gEffectContactCount;
extern CollisionEntry gEffectContacts[];
extern s32 gEffectContactIndex;
extern CollisionOwner *gEffectContactOwner;
extern CollisionVec gEffectContactPos;
extern u8 gEffectBounced;
extern CollisionOwner *gCurEffectOwner;
extern CollisionClass *gCurEffectClass;
extern CollisionClock gEffectState;
/**
 * Runs one frame of contact processing for a single effect owner.
 *
 * Publishes the owner to gCurEffectOwner/gCurEffectClass, resets the contact
 * list, then runs the probes the owner's class mode asks for: a camera-overlap
 * test plus the per-object proximity sweeps in mode 4, or a swept motion test
 * and a level raycast otherwise. The contacts they record are then dispatched
 * through the class callback (and, for a type-1 contact, through the hit
 * item's own callback), with a hit sound and a camera shake when the impact is
 * strong enough. Finally the owner's position is integrated along its
 * velocity and the frame step, unless a bounce this frame stopped it.
 */
void update_effect(CollisionOwner *owner)
{
  CollisionClass *effectClass;
  CollisionEntry *best;
  CollisionEntry *entry;
  CollisionCallback callback;
  CollisionItem *item;
  ItemCallback itemCallback;
  u32 index;
  f32 closestDist;
  f32 distance;
  s32 shake;
  f64 magnitude;
  gCurEffectOwner = owner;
  gEffectBounced = 0;
  effectClass = owner->type;
  closestDist = *((f32 *) 0x2162CC);
  gEffectContactCount = 0;
  gCurEffectClass = effectClass;
  best = NULL;
  if (effectClass->mode == 4)
  {
    check_effect_camera_contact(owner);
    if ((gCurEffectClass->states[owner->state].flags & 1) && (owner->id != 0x21))
    {
      for_each_object(&D_2A793C);
    }
    if (gCurEffectClass->states[owner->state].flags & 4)
    {
      for_each_flagged_object(&D_2A7B60);
    }
    if (gEffectContactCount != 0)
    {
      for (index = 0; index < gEffectContactCount; index++)
      {
        best = &gEffectContacts[index];
        switch (best->kind)
        {
          case 3:
            if (!effect_hit_suppressed(owner))
          {
            shake = 2 * (owner->scale * 50);
            magnitude = (f64) shake;
            if (shake < 0)
            {
              magnitude += *((f64 *) 0x2162D0);
            }
            add_camera_shake((f32) magnitude, &owner->pos, 5, 0);
          }
            play_effect_sound(owner, 2);
            callback = gCurEffectClass->callback;
            if (callback != NULL)
          {
            callback(owner, 3, NULL);
          }
            break;

          case 1:
            callback = gCurEffectClass->callback;
            if (callback != NULL)
          {
            callback(owner, 2, best->item);
          }
            item = best->item;
            if (0)
            {
            }
            itemCallback = item->type->callback;
            if ((item->state != 0x10) && (itemCallback != NULL))
          {
            gEffectContactOwner = owner;
            itemCallback(best->item);
          }
            break;

          case 2:
            callback = gCurEffectClass->callback;
            if (callback != NULL)
          {
            callback(owner, 1, best->item);
          }
            break;

        }

      }

    }
  }
  else
  {
    sweep_effect_contacts(owner);
    if (gCurEffectClass->states[owner->state].flags & 1)
    {
      for_each_object(&D_2A706C);
    }
    raycast_effect_contacts(owner);
    if (gEffectContactCount != 0)
    {
      for (index = 0; index < gEffectContactCount; index++)
      {
        entry = &gEffectContacts[index];
        distance = vec3_length(owner->pos.x - entry->pos.x, owner->pos.y - entry->pos.y, owner->pos.z - entry->pos.z);
        if (distance < closestDist)
        {
          closestDist = distance;
          best = entry;
        }
      }

      if (best != NULL)
      {
        switch (best->kind)
        {
          case 0:
            resolve_effect_hit(owner, best);
            callback = gCurEffectClass->callback;
            if (callback != NULL)
          {
            callback(owner, 0, best->data);
          }
            break;

          case 1:
            resolve_effect_hit(owner, best);
            callback = gCurEffectClass->callback;
            if (callback != NULL)
          {
            callback(owner, 2, best->item);
          }
            break;

          case 3:
            if (!effect_hit_suppressed(owner))
          {
            if (gCurEffectClass->mode == 5)
            {
              shake = owner->scale * 100;
              magnitude = (f64) shake;
              if (shake < 0)
              {
                magnitude += *((f64 *) 0x2162D8);
              }
              add_camera_shake((f32) magnitude, &owner->pos, 3, best->id + 0x16);
              spawn_effect_actor(*((f32 *) 0x2162E0), &gCameraMotion, best->id, 0);
            }
            else
            {
              shake = owner->scale * 100;
              magnitude = (f64) shake;
              if (shake < 0)
              {
                magnitude += *((f64 *) 0x2162E8);
              }
              add_camera_shake((f32) magnitude, &owner->pos, 5, best->id + 0x16);
            }
          }
            play_effect_sound(owner, 2);
            owner->speed = 0.0f;
            callback = gCurEffectClass->callback;
            if (callback != NULL)
          {
            callback(owner, 3, NULL);
          }
            break;

          case 2:
          {
            CollisionCallback notify;
            do
            {
              gEffectContactPos = best->pos;
            }
            while (0);
            notify = gCurEffectClass->callback;
            gEffectContactIndex = best->id;
            if (notify != NULL)
            {
              notify(owner, 1, best->item);
            }
            break;
          }

        }

      }
    }
  }
  if ((owner->speed != 0.0f) && ((!(gCurEffectClass->states[owner->state].moveFlags & 2)) || (gEffectBounced == 0)))
  {
    owner->pos.x += owner->velocity.x * gEffectState.step;
    owner->pos.y += owner->velocity.y * gEffectState.step;
    owner->pos.z += owner->velocity.z * gEffectState.step;
  }
}

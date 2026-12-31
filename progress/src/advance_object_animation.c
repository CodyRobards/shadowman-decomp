s32 update_anim_entity(void);
s32 move_camera_along_shot_velocity(s32);
extern s32 gPendingCameraShotEntry;
extern s32 D_8007BE80;
inline static f32 inline_fn(f32 *value)
{
  return *value;
}

/**
 * Advances an object's animation and applies its motion-track delta: if
 * the object has an anim state at +0x68 whose config flags (pointed to
 * from animState+0x10) have bit 4 set, it updates the animation entity,
 * adds the motion delta (motion at object+0x6C, delta at +0x28..0x30) to
 * the object position (+0x24..0x2C), copies the new position into the
 * secondary vector at +0x58, and moves the camera along the shot
 * velocity when the object's shot entry (+0x88) is one of the two
 * special entries gPendingCameraShotEntry/D_8007BE80. Note update_anim_entity is
 * called with no argument in the target code ($a0 still holds object).
 * The byte-offset casts are kept as-is: spelling these accesses as
 * struct members changes SN64's scheduling and no longer matches.
 */
volatile unsigned int advance_object_animation(void *object)
{
  void *animState = *((void **) (((char *) object) + 0x68));
  if (animState != NULL)
  {
    s32 *configFlags = *((s32 **) (((char *) animState) + 0x10));
    update_anim_entity();
    if ((*configFlags) & 4)
    {
      void *motion;
      s32 shotEntryValue;
      s32 firstShotEntry;
      motion = *((void **) (((char *) object) + 0x6C));
      *((f32 *) (((char *) object) + 0x24)) += *((f32 *) (((char *) motion) + 0x28));
      shotEntryValue = *((s32 *) (((char *) object) + 0x88));
      *((f32 *) (((char *) object) + 0x28)) += *((f32 *) (((char *) motion) + 0x2C));
      firstShotEntry = gPendingCameraShotEntry;
      *((f32 *) (((char *) object) + 0x2C)) += inline_fn((f32 *) (((char *) motion) + 0x30));
      *((f32 *) (((char *) object) + 0x5C)) = inline_fn((f32 *) (((char *) object) + 0x28));
      *((f32 *) (((char *) object) + 0x58)) = *((f32 *) (((char *) object) + 0x24));
      *((f32 *) (((char *) object) + 0x60)) = *((f32 *) (((char *) object) + 0x2C));
      if ((firstShotEntry == (*((s32 *) (((char *) object) + 0x88)))) || (D_8007BE80 == (*((s32 *) (((char *) object) + 0x88)))))
      {
        move_camera_along_shot_velocity((*((s32 *) (((char *) object) + 0x88))));
      }
    }
  }
}

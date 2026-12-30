s32 load_texture_entry_with_eviction_retries(s32);
s32 evaluate_animation_joint(s32, s16 *, s32, s32, s32, void *);
extern s32 D_8006A500;
typedef struct 
{
  unsigned char pad_0[22];
  short field_16;
  unsigned char pad_18[24];
  int field_30;
  int field_34;
  unsigned char pad_38[6];
  short field_3E;
  int field_40;
  int field_44;
  void *field_48;
} __repair_record_arg1;
/**
 * Evaluates an animation set: first prepares the track of each of its three channels (skipping unused
 * -1 channels) via load_texture_entry_with_eviction_retries, clamps the channel-time field at +0x16 to at least 10, records the
 * owner in D_8006A500, then for each joint index evaluates the joint with evaluate_animation_joint,
 * advancing the joint and blend pointers and using the skeleton's override table entry as the parent
 * matrix when it is not -1 (never for index 0).
 */
void evaluate_animation_set(s32 owner, s16 *animSet)
{
  s32 index;
  s32 row_count;
  s32 *overrideEntry;
  s32 *overrideTable;
  s16 *channelBone;
  s16 boneIndex;
  s32 overrideIndex;
s32 __repair_phase_var_s0;
  
  s32 blend;
  s32 parentMatrix;
  void *skeleton;
  index = 0;
  {
    s32 sentinel1 = -1;
    for (channelBone = animSet; index < 3; index++, channelBone++)
    {
      boneIndex = *channelBone;
      if (boneIndex == sentinel1)
      {
      }
      else
      {
        load_texture_entry_with_eviction_retries(((__repair_record_arg1 *) animSet)->field_34 + ((*((s16 *) (((char *) ((boneIndex * 0x38) + ((__repair_record_arg1 *) animSet)->field_30)) + 0x2C))) * 0xC));
      }
    }
  }
  skeleton = ((__repair_record_arg1 *) animSet)->field_48;
  overrideTable = *((s32 **) (((char *) skeleton) + 0x18));
  parentMatrix = owner + 0x34;
  if (((__repair_record_arg1 *) animSet)->field_16 < 0xA)
  {
    ((__repair_record_arg1 *) animSet)->field_16 = 0xA;
  }
  index = 0;
  __repair_phase_var_s0 = ((__repair_record_arg1 *) animSet)->field_40;
  blend = ((__repair_record_arg1 *) animSet)->field_44;
  D_8006A500 = owner;
  if (((__repair_record_arg1 *) animSet)->field_3E > 0)
  {
    s32 sentinel2 = -1;
    do { overrideEntry = overrideTable; } while (0);
    do
    {
      overrideIndex = *overrideEntry;
      if ((overrideIndex != sentinel2) && (index != 0))
      {
        parentMatrix = ((__repair_record_arg1 *) animSet)->field_40 + (overrideIndex << 6);
      }
      evaluate_animation_joint(index, animSet, __repair_phase_var_s0, blend, parentMatrix, skeleton);
      if (blend != 0)
      {
        /*__repair_update_run*/do { blend += 0x30; } while (0);
      }
      overrideEntry += 1;
      index += 1;
      __repair_phase_var_s0 += 0x40;
    }
    while (index < ((__repair_record_arg1 *) animSet)->field_3E);
  }
}

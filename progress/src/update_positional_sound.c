s8 start_sound_voice(s16, s32, s32, s16, f32, s32);
s32 update_sound_voice(u8, s16, s32, s32, s32, f32);
f32 sound_volume_for_distance();
s32 transform_to_camera_space(void *, s32);
s32 stop_sound_voice();
s32 move_node_to_list_tail();
extern char gSoundTable[];
extern s32 gDefaultListHead;
extern s32 gObjectListHeads;
extern s32 D_800458F0;
extern s32 gUpdateFlags;
inline static s32 inline_fn(void *soundState)
{
  return *((s32 *) (((char *) soundState) + 4));
}

/**
 * Per-frame update of a positional sound task, run through its task-list
 * callback. It works out the sound's volume from its camera-relative
 * distance (quartered while D_800458F0 is set), starts the voice when the
 * volume reaches 0xFA1, sends a voice update when the volume moves by at
 * least 0x1F5, and stops the voice and moves the node back to its per-type
 * list when it becomes inaudible. The 0x800000 bit at soundState+4 marks a
 * playing voice; a type of 0x7F means the node belongs to no list, and
 * moving the node to gDefaultListHead marks it as playing.
 *
 * Node layout (soundState = node + 8): +0 world position pointer,
 * +4 voice id (s8) and flags (s32), +6 sound id (u16), +0xC last volume (s16).
 */
void update_positional_sound(void *node)
{
  s32 cameraPos[4];
  s32 clearedFlags;
  s32 unusedTemp;
  s32 setFlags;
  s32 listHead;
  s32 volume;
  s32 volumeDelta;
  s8 voiceId;
  void *soundState;
  soundState = ((char *) node) + 8;
  if (gUpdateFlags & 1)
  {
    transform_to_camera_space(&cameraPos, *((s32 *) (((char *) node) + 8)));
    volume = (s32) sound_volume_for_distance(&cameraPos, *((u32 *) (gSoundTable + ((*((u16 *) (((char *) soundState) + 6))) * 0xC))));
    if (D_800458F0 != 0)
    {
      volume = volume >> 2;
    }
    if (inline_fn(soundState) & 0x800000)
    {
      if ((volume < 0xFA1) == 0)
      {
        volumeDelta = (*((s16 *) (((char *) soundState) + 0xC))) - volume;
        if (volumeDelta < 0)
        {
          volumeDelta = -volumeDelta;
        }
        if (volumeDelta >= 0x1F5)
        {
          do { update_sound_voice(*((u8 *) (((char *) soundState) + 4)), (s16) (*((u16 *) (((char *) soundState) + 6))), 0, 0x3F, (s32) ((s16) volume), *((f32 *) 0x100698)); } while (0);
          *((s16 *) (((char *) soundState) + 0xC)) = (s16) volume;
        }
      }
      else
      {
        stop_sound_voice(*((s8 *) (((char *) soundState) + 4)));
        clearedFlags = inline_fn(soundState) & 0xFF7FFFFF;
        *((s32 *) (((char *) soundState) + 4)) = clearedFlags;
        if ((clearedFlags & 0x7F0000) != 0x7F0000)
        {
          listHead = *((s32 *) (((2 * (((s32) (clearedFlags << 9)) >> 0x19)) * 2) + gObjectListHeads));
          move_node_to_list_tail(node, listHead);
        }
      }
    }
    else
      if ((volume < 0xFA1) == 0)
    {
      voiceId = start_sound_voice((s16) (*((u16 *) (((char *) soundState) + 6))), 0, 0x3F, (s16) volume, *((f32 *) 0x10069C), 1);
      *((s8 *) (((char *) soundState) + 4)) = voiceId;
      if (voiceId != (-1))
      {
        *((s16 *) (((char *) soundState) + 0xC)) = (s16) volume;
        setFlags = (*((s32 *) (((char *) soundState) + 4))) | 0x800000;
        *((s32 *) (((char *) soundState) + 4)) = setFlags;
        if ((setFlags & 0x7F0000) != 0x7F0000)
        {
          listHead = gDefaultListHead;
          move_node_to_list_tail(node, listHead);
        }
      }
    }
  }
}

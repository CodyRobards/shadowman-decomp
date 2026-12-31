void *allocate_audio_message_buffer();
volatile unsigned short send_message(void *, void *, s32);
extern s8 D_8001FDA4[];
extern s16 D_8004DF18;
extern s32 gAudioMesgQueue;
extern s8 D_8004E050[];
/**
 * Allocates a free audio-message buffer and queues a sound request (type 4/subtype 5) on it: records
 * soundId as the current sound, maps it through the s8 table at D_8001FDA4 (+0x75, or -1 when the id
 * or table entry is -1) into the message, copies the three caller parameters into both the message and
 * the last-request record at D_8004E050, then sends the message to the audio queue. Does nothing if no
 * message buffer is free.
 */
void send_audio_sound_request(s32 arg0, s16 soundId, s32 arg2, s32 arg3)
{
  s16 mappedSoundId;
  s8 *message;
  message = allocate_audio_message_buffer();
  if (message != NULL)
  {
    D_8004DF18 = soundId;
    if ((soundId == (-1)) || (D_8001FDA4[soundId] == (-1)))
    {
      mappedSoundId = -1;
    }
    else
    {
      mappedSoundId = D_8001FDA4[soundId] + 0x75;
    }
    *((s16 *) (message + 8)) = mappedSoundId;
    *((s32 *) (message + 0)) = 4;
    *((s32 *) (message + 4)) = 5;
    *((s16 *) (message + 0xA)) = arg3;
    *((s16 *) (message + 0xE)) = arg2;
    *((s16 *) (message + 0xC)) = arg0;
    D_8004E050[2] = (s8) soundId;
    *((s16 *) (D_8004E050 + 4)) = arg3;
    D_8004E050[3] = (s8) arg2;
    *((s16 *) (D_8004E050 + 6)) = arg0;
    send_message(&gAudioMesgQueue, message, 1);
  }
}



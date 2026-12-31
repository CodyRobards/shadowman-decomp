s32 play_sound();
extern char gObjectTypeTable[];
extern void *gView;
extern s32 gLevelId;

/* One row of the object type table (0x14 bytes): only the word at +8 is
 * used here, as the position a type-3 sound event plays at. */
typedef struct
{
    u8 pad00[8];
    s32 position;
    u8 pad0C[8];
} ObjectTypeRow;

/* A 0x18-byte sound event in a stream; play_sound_event_record plays one
 * event and returns a pointer to the next. The command word at +0x14
 * selects the action:
 *   0: add the camera position to the event position, then play the
 *      sound at that position (falls through to command 1)
 *   1: play the sound at the event position
 *   2: play the sound with no position; voice mode 1 when the word at
 *      +4 is 0xBA, otherwise voice mode 0
 *   3: on levels 0x10-0x13, play the sound at the position stored for
 *      the object type index at +8 in the object type table
 * The sound id is the s16 overlaying the top half of the word at +4. */
typedef struct
{
    u8 pad00[4];
    s32 voiceFlagWord;
    union
    {
        f32 position[3];
        s32 objectIndex;
    } payload;
    s32 command;
} SoundEventRecord;

/**
 * Plays one sound event record and returns the pointer to the next
 * record in the stream (event + 0x18). Command 0 makes the event
 * position camera-relative before playing; command 2 is positionless
 * with a special voice mode for the 0xBA sound; command 3 resolves its
 * position through the object type table on levels 0x10-0x13.
 */
void *play_sound_event_record(SoundEventRecord *event)
{
    s32 command = event->command;
    switch ((s32)((u32)command))
    {
    case 0:
        event->payload.position[0] += *(f32 *)gView;
        event->payload.position[1] += *((f32 *)gView + 1);
        event->payload.position[2] += *((f32 *)gView + 2);
    case 1:
        play_sound(*(s16 *)((char *)event + 6), (s32)event->payload.position, 0);
        break;
    case 2:
        if (event->voiceFlagWord == 0xBA)
            play_sound(*(s16 *)((char *)event + 6), 0, 1);
        else
            play_sound(*(s16 *)((char *)event + 6), 0, 0);
        break;
    case 3:
        if ((u32)(gLevelId - 0x10) < 4)
        {
            s32 index = event->payload.objectIndex;
            play_sound(*(s16 *)((char *)event + 6), ((ObjectTypeRow *)gObjectTypeTable)[index].position, 0);
        }
        break;
    }
    return (char *)event + 0x18;
}

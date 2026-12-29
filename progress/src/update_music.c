/* A music request waiting to be consumed: the archive index to play, its volume, and an active
   flag the music code clears once the command has been taken. */
typedef struct 
{
  s32 type;
  s32 active;
  u8 pad[4];
  s16 index;
  u16 volume;
} MusicCommand;

/* State of the music state machine driven by update_music: the current state, the track playing
   or queued, fade/repeat bookkeeping, the open stream and the allocated sound slot. */
typedef struct 
{
  u32 state;
  s16 sound;
  u8 pad[2];
  MusicCommand *command;
  s32 stream;
  s16 volume;
  s16 requestedVolume;
  s16 loop;
  s16 track;
  s16 queuedTrack;
  u16 queuedVolume;
  s16 fadeTime;
  s16 fadeLeft;
  s16 repeats;
} MusicState;

/* Stream descriptor the music code fills in when a new track starts. */
typedef struct 
{
  s32 stream;
  volatile s32 unk04;
  u8 type;
  u8 pad[3];
  s32 unk0C;
} MusicStream;
extern MusicState gMusicState;
extern MusicStream gMusicStream;
extern u8 gSoundPlayer[];
extern s32 gMusicArchive;
extern f32 gAudioVolumes[];
extern s32 *gMusicSound;
s32 read_word(s32);
s32 asset_length(s32 *, s32);
s32 stream_create(s32);
void stream_set_offset(s32, s32);
void invalidate_dcache(s32, s32);
void sndp_set_sound(void *, s16);
s32 stream_is_active(void);
void stream_stop(void);
s32 stream_start(s32, s32, void *);
s32 sndp_sound_state(void *);
void sndp_free_sound(void *, s16);
s32 sndp_alloc_sound(void *, void *);
void alSndpSetPitch(void *, f32);
void alSndpSetVol(void *, s16);
void alSndpSetPan(void *, u8);
void alSndpPlay(void *);
void alSndpStop(void *);
inline static u16 inline_fn()
{
  return gMusicState.command->volume;
}

/**
 * Runs one tick of the music state machine (gMusicState): idle (0) latches a pending MusicCommand
 * or a queued track and opens its stream from the music archive, starting (4) hands the stream to
 * the audio thread and starts a sound slot, playing (1) applies the requested volume (fading a
 * looping track out) and drops into the stop states when the stream ends or a command arrives,
 * and stopping (3, 2) tears everything down, restarting the loop or returning to idle.
 */
void update_music(void)
{
    s32 trackEntry;
    void *player = gSoundPlayer;
    s32 index;
    s32 vol;
    u16 requested;
    s32 length;
    s32 offset;
    s32 stream;
    s32 streamId;
    s16 fadeTime;
    s32 frames[2];
    s16 playingTrack;
    switch (gMusicState.state)
    {
    case 0:
        if (gMusicState.command != NULL)
        {
            playingTrack = gMusicState.track;
            if ((playingTrack != -1) && (gMusicState.queuedTrack == -1))
            {
                gMusicState.queuedTrack = gMusicState.track;
                gMusicState.fadeTime = -1;
                gMusicState.queuedVolume = gMusicState.requestedVolume;
            }
            gMusicState.command->active = 0;
            index = gMusicState.command->index;
            requested = inline_fn();
            gMusicState.loop = 0;
            gMusicState.command = NULL;
            gMusicState.requestedVolume = requested;
        }
        else
        {
            if (gMusicState.queuedTrack == -1)
            {
                break;
            }
            index = gMusicState.queuedTrack;
            requested = gMusicState.queuedVolume;
            gMusicState.track = gMusicState.queuedTrack;
            gMusicState.queuedTrack = -1;
            gMusicState.loop = 1;
            gMusicState.fadeTime = -1;
            gMusicState.requestedVolume = requested;
        }
        length = asset_length(&gMusicArchive, index);
        trackEntry = gMusicArchive + (index * 12);
        trackEntry = read_word(trackEntry);
        offset = trackEntry;
        offset += gMusicArchive;
        stream = stream_create(gMusicState.stream);
        gMusicState.stream = stream;
        stream_set_offset(stream, offset + 8);
        invalidate_dcache(gMusicState.stream, length);
        gMusicState.state = 4;
        break;

    case 1:
        sndp_set_sound(player, gMusicState.sound);
        if (!stream_is_active())
        {
            alSndpStop(player);
            gMusicState.state = 2;
        }
        if (gMusicState.loop)
        {
            length = (s32) (gMusicState.requestedVolume * gAudioVolumes[1]);
            fadeTime = gMusicState.fadeTime;
            if (fadeTime != -1)
            {
                if ((--gMusicState.fadeLeft) <= 0)
                {
                    gMusicState.repeats = 1;
                    gMusicState.fadeLeft = 0;
                    gMusicState.state = 3;
                }
                if (fadeTime)
                {
                    length = (s32) (length * (((f32) gMusicState.fadeLeft) / fadeTime));
                }
                else
                {
                    length = 0;
                }
            }
        }
        else
        {
            length = (s32) (gMusicState.requestedVolume * gAudioVolumes[0]);
        }
        if (length != gMusicState.volume)
        {
            gMusicState.volume = length;
            alSndpSetVol(player, (s16) length);
        }
        if (gMusicState.command)
        {
            gMusicState.state = 3;
        }
        break;

    case 3:
        if (stream_is_active())
        {
            sndp_set_sound(player, gMusicState.sound);
            alSndpStop(player);
            gMusicState.state = 2;
        }
        else
        {
            gMusicState.track = -1;
            gMusicState.state = 0;
        }
        break;

    case 2:
        sndp_set_sound(player, gMusicState.sound);
        if (sndp_sound_state(player))
        {
            break;
        }
        if ((gMusicState.loop && (!gMusicState.command)) && (gMusicState.queuedTrack == -1))
        {
            if (gMusicState.repeats != -1)
            {
                gMusicState.repeats--;
            }
            if (gMusicState.repeats != 0)
            {
                stream_start(gMusicState.stream, 0x5622, frames);
                alSndpPlay(player);
                gMusicState.state = 1;
            }
            else
            {
                stream_stop();
                sndp_free_sound(player, gMusicState.sound);
                gMusicState.track = -1;
                gMusicState.state = 0;
            }
        }
        else
        {
            stream_stop();
            sndp_free_sound(player, gMusicState.sound);
            gMusicState.state = 0;
        }
        break;

    case 4:
        gMusicStream.unk04 = 0;
        streamId = gMusicState.stream;
        gMusicStream.type = 2;
        gMusicStream.unk0C = 0;
        gMusicStream.stream = streamId;
        gMusicSound[1] = stream_start(streamId, 0x5622, frames);
        gMusicState.sound = sndp_alloc_sound(player, &gMusicSound);
        if (gMusicState.sound >= 0)
        {
            sndp_set_sound(player, gMusicState.sound);
            if (gMusicState.loop)
            {
                alSndpSetPitch(player, 0.5f);
                gMusicState.volume = (s16) (gMusicState.requestedVolume * gAudioVolumes[1]);
            }
            else
            {
                alSndpSetPitch(player, 0.3535567820072174f);
                gMusicState.volume = (s16) (gMusicState.requestedVolume * gAudioVolumes[0]);
            }
            alSndpSetVol(player, gMusicState.volume);
            alSndpSetPan(player, 63);
            alSndpPlay(player);
            gMusicState.state = 1;
        }
        break;
    }
}

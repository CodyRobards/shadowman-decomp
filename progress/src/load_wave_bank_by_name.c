s32 init_stream_reader(void *, s32);
void close_stream(s32);
void read_stream_bytes(void *, s32, s32, s32);
void sprintf(void *, void *, s32);
s32 resolve_name_id(void *, void *);
void load_sound_by_name(s32, void *, s32, s32);
void seek_past_stream_magic(s32, s32);
extern u8 gSoundNameIdTable[];
extern u8 gWaveBankPathFormat[];
extern u8 gSoundArchive[];
extern s32 gWavePlaybackPosition;
extern u32 gWaveMarkerTimes[];
extern s32 gCurrentWaveMarkerIndex;

/**
 * Loads a wave bank from the sound archive by name: formats the archive path, looks up its entry id in
 * the name table, loads the sound, then reads the MARK chunk's marker times into gWaveMarkerTimes
 * (resetting the current marker index and playback position) so playback can fire events as each
 * marker is passed.
 */
void load_wave_bank_by_name(s32 bankName)
{
    u8 fileName[0x40];
    u32 headerWord;
    u32 markerByteCount;
    s32 entryId;
    s32 stream;
    u32 markerIndex;

    sprintf(fileName, gWaveBankPathFormat, bankName);
    entryId = resolve_name_id(fileName, gSoundNameIdTable) & 0xFFFF;
    if (entryId != 0xFFFF) {
        load_sound_by_name(0, fileName, 1, 0x7F);
        stream = init_stream_reader(gSoundArchive, entryId);
        read_stream_bytes(&headerWord, 4, 1, stream);
        seek_past_stream_magic(stream, 0x45564157);
        seek_past_stream_magic(stream, 0x4D41524B);
        read_stream_bytes(&markerByteCount, 4, 1, stream);
        markerByteCount = markerByteCount >> 2;
        markerIndex = 0;
        while (markerIndex < markerByteCount) {
            read_stream_bytes(&gWaveMarkerTimes[markerIndex], 4, 1, stream);
            markerIndex += 1;
        }
        gWaveMarkerTimes[markerIndex] = -1;
        close_stream(stream);
        gWavePlaybackPosition = 0;
        gCurrentWaveMarkerIndex = 0;
    }
}


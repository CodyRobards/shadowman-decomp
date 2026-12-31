typedef struct WaveMarkerFractionEntry {
    s32 command;
    f32 fraction;
} WaveMarkerFractionEntry;

extern f32 gWaveMarkerFraction;
extern s32 gScriptBusyFlag7;

/**
 * Script command handler reached through a table: sets the wave marker
 * fraction poll_wave_marker_fraction_passed() waits for, raises script
 * busy flag 7 (gScriptBusyFlags[7], cleared once the fraction passes),
 * and returns the next 8-byte cursor entry.
 */
void *set_wave_marker_fraction_and_advance(WaveMarkerFractionEntry *cursorEntry) {
    gWaveMarkerFraction = cursorEntry->fraction;
    gScriptBusyFlag7 = 1;
    return cursorEntry + 1;
}

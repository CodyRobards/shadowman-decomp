typedef struct { u32 w0; u32 w1; } MBWords;
typedef union { MBWords words; long long int align; } MBAcmd;
struct MBFilter;
typedef MBAcmd *(*MBHandler)(void *, s16 *, s32, s32, MBAcmd *);
typedef struct MBFilter { struct MBFilter *source; MBHandler handler; void *setParam; s16 inp; s16 outp; s32 type; } MBFilter;
typedef struct { MBFilter filter; s32 sourceCount; s32 maxSources; MBFilter **sources; } MBBus;

#define MBSH(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MBCLEAR(pkt, d, c) { MBAcmd *_a = (MBAcmd *)pkt; _a->words.w0 = MBSH(2, 24, 8) | MBSH(d, 0, 24); _a->words.w1 = (u32)(c); }
#define MBINTER(pkt, c) { MBAcmd *_a = (MBAcmd *)pkt; _a->words.w0 = (MBSH(8, 24, 8) | MBSH(0, 16, 8) | MBSH(0, 0, 16)); _a->words.w1 = MBSH(0, 16, 16) | MBSH(c, 0, 16); }
#define MBMIX(pkt, g, i_, o_) { MBAcmd *_a = (MBAcmd *)pkt; _a->words.w0 = (MBSH(12, 24, 8) | MBSH(0, 16, 8) | MBSH(g, 0, 16)); _a->words.w1 = MBSH(i_, 16, 16) | MBSH(o_, 0, 16); }

/**
 * Audio bus mixer handler (an MBHandler).
 *
 * Clears the two bus output buffers (at sample offsets 1088 and 1408),
 * then for each source filter on this bus: runs the source's handler to
 * render it, and appends interleave + mix commands that sum its output
 * into both cleared buffers at full gain (0x7fff). Returns the next free
 * audio command so the caller can keep appending.
 */
MBAcmd *mix_audio_bus_sources(void *busVoid, s16 *outputSamples, s32 outCount, s32 sampleOffset, MBAcmd *cmd) {
    MBAcmd *cmdOut = cmd;
    MBBus *bus = (MBBus *)busVoid;
    MBFilter **sources = bus->sources;
    s32 sourceIndex;

    MBCLEAR(cmdOut++, 1088, outCount << 1);
    MBCLEAR(cmdOut++, 1408, outCount << 1);

    for (sourceIndex = 0; sourceIndex < bus->sourceCount; sourceIndex++) {
        cmdOut = (sources[sourceIndex]->handler)(sources[sourceIndex], outputSamples, outCount, sampleOffset, cmdOut);
        MBINTER(cmdOut++, outCount << 1);
        MBMIX(cmdOut++, 0x7fff, 1728, 1088);
        MBMIX(cmdOut++, 0x7fff, 2048, 1408);
    }
    return cmdOut; /*ret*/
}

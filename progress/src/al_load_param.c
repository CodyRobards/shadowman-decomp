typedef struct { u32 start; u32 end; u32 count; s16 state[16]; } AdpcmLoop;
typedef struct { u32 start; u32 end; u32 count; } RawLoop;
typedef struct { s32 order; s32 npredictors; s16 book[1]; } AdpcmBook;
typedef struct {
    u8 *base;
    s32 len;
    u8 type;
    u8 flags;
    union {
        struct { AdpcmLoop *loop; AdpcmBook *book; } adpcm;
        struct { RawLoop *loop; } raw;
    } info;
} WaveTable;
typedef struct {
    void *source;
    void *handler;
    u8 pad8[0x10];
    u8 *lstate;
    struct { u32 start; u32 end; u32 count; } loop;
    WaveTable *table;
    s32 bookSize;
    void *dma;
    void *dmaState;
    s32 sample;
    s32 lastsam;
    s32 first;
    s32 memin;
} LoadFilter;
void copy_bytes(u8 *, u8 *, s32);
extern void D_00119480();
extern void D_001198C4();
extern void D_00119C48();

/**
 * libultra ALLoadFilter parameter handler. Param 5 installs a wave table: sets memin to the sample
 * base, resets sample, installs the format's pull handler (D_00119480=alAdpcmPull for ADPCM type 0,
 * D_001198C4=alRaw16Pull for raw16 type 1, D_00119C48=build_audio_load_commands for decoded-stream
 * type 2), sizes the ADPCM book, and copies loop points/state. Param 4 resets playback state and
 * restores memin/loop count from the current table.
 */
void al_load_param(void *filterBase, s32 paramId, void *paramValue)
{
    LoadFilter *loadFilter = (LoadFilter *)filterBase;

    switch (paramId) {
    case 5:
        loadFilter->table = (WaveTable *)paramValue;
        loadFilter->memin = (s32)loadFilter->table->base;
        loadFilter->sample = 0;
        switch (loadFilter->table->type) {
        case 0:
            loadFilter->handler = D_00119480;
            loadFilter->bookSize = 2 * loadFilter->table->info.adpcm.book->order * loadFilter->table->info.adpcm.book->npredictors * 8;
            if (loadFilter->table->info.adpcm.loop) {
                loadFilter->loop.start = loadFilter->table->info.adpcm.loop->start;
                loadFilter->loop.end = loadFilter->table->info.adpcm.loop->end;
                loadFilter->loop.count = loadFilter->table->info.adpcm.loop->count;
                copy_bytes((u8 *)loadFilter->table->info.adpcm.loop->state, loadFilter->lstate, 32);
            } else {
                loadFilter->loop.start = loadFilter->loop.end = loadFilter->loop.count = 0;
            }
            break;
        case 1:
            loadFilter->handler = D_001198C4;
            if (loadFilter->table->info.raw.loop) {
                loadFilter->loop.start = loadFilter->table->info.raw.loop->start;
                loadFilter->loop.end = loadFilter->table->info.raw.loop->end;
                loadFilter->loop.count = loadFilter->table->info.raw.loop->count;
            } else {
                loadFilter->loop.start = loadFilter->loop.end = loadFilter->loop.count = 0;
            }
            break;
        case 2:
            loadFilter->handler = D_00119C48;
            loadFilter->loop.start = loadFilter->loop.end = loadFilter->loop.count = 0;
            break;
        }
        break;
    case 4:
        loadFilter->lastsam = 0;
        loadFilter->first = 1;
        loadFilter->sample = 0;
        if (loadFilter->table) {
            loadFilter->memin = (s32)loadFilter->table->base;
            if (loadFilter->table->type == 0) {
                if (loadFilter->table->info.adpcm.loop) {
                    loadFilter->loop.count = loadFilter->table->info.adpcm.loop->count;
                }
            } else if (loadFilter->table->type == 1) {
                if (loadFilter->table->info.raw.loop) {
                    loadFilter->loop.count = loadFilter->table->info.raw.loop->count;
                }
            }
        }
        break;
    }
}

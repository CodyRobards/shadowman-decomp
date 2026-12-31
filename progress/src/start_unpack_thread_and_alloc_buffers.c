/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 alloc_zeroed_block(M2C_UNK, M2C_UNK, M2C_UNK *);     /* extern */
M2C_UNK init_asset_archives();                            /* extern */
M2C_UNK create_thread(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK D_100560;
extern M2C_UNK D_104500;
extern s32 gCompressedChunkBuffer;
extern s32 gDecompressedChunkBuffer;
extern s32 gSharedChunkTable;
extern s32 gUnpackStateBuffer;

/**
 * Boot-time setup for archive-entry unpacking, called during startup before the audio system starts.
 * Points every asset archive descriptor at its ROM blob (init_asset_archives), starts the entry-unpack
 * loader thread (entry point &D_104500 = entry_unpack_loader_loop at 0x80104500, thread id 2, priority
 * 0x75, 0x200-word stack; the D_ symbol must stay because the relocation compares by that name), then
 * allocates the shared zeroed buffers used by that thread and the chunked-stream reader:
 * gCompressedChunkBuffer and gDecompressedChunkBuffer (0x4200 each, 32-byte aligned),
 * gUnpackStateBuffer (0x314, 1
 */
void start_unpack_thread_and_alloc_buffers(void) {
    init_asset_archives();
    create_thread(&D_104500, 0x200, 0x75, 2);
    gCompressedChunkBuffer = alloc_zeroed_block(0x4200, 5, &D_100560);
    gDecompressedChunkBuffer = alloc_zeroed_block(0x4200, 5, &D_100560);
    gUnpackStateBuffer = alloc_zeroed_block(0x314, 4, &D_100560);
    gSharedChunkTable = alloc_zeroed_block(0x800, 4, &D_100560);
}


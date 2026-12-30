extern u8 gPadState[];
extern u8 D_80058F4C[];
extern s32 pfs_mount(void *, void *, u8);
extern s32 osPfsGetFileState(void *, u8, s32);
extern s32 __osPfsCountFreeBytes(void *, s32 *);
extern s32 pfs_identify_pak(void *);
extern s32 osPfsDeleteFile(void *, u16, s32, u8 *, u8 *);
extern s32 osPfsAllocFile(void *, u16, s32, u8 *, u8 *, s32, s32 *);
extern s32 osPfsReadWriteFile(void *, u8, u8, s32, s32, void *);

/* File identifier handed to the alloc/delete cases (+0x14 of the command):
 * the game/company codes and the file's ext/game name buffers. Only the
 * first word is unused by this dispatcher. */
typedef struct { s32 unk0; u32 gameCode; u16 companyCode; u8 extName[4]; u8 gameName[1]; } PfsFileId;

/* One Controller Pak file request from the pak thread (msg[2]): the word
 * slots are reused per case -- +0x08 is the file size for alloc (5) and the
 * byte length for read/write (6), +0x0C the read/write offset, +0x10 an
 * s32* out-slot (free bytes for case 2, allocated file number for case 5),
 * and +0x14 a void* that is a file-state buffer (1), a PfsFileId (4/5) or
 * the data buffer (6). */
typedef struct {
    s32 command;
    u8 channel;
    u8 fileNo;
    u8 pad06;
    u8 write;
    s32 sizeOrLength;
    s32 offset;
    s32 *outValue;
    void *arg;
} PfsFileCommand;

/**
 * Runs one Controller Pak file operation requested through the pak thread
 * message queue, dispatching on the command word: 0 mount, 1 get file
 * state, 2 count free bytes, 3 identify pak, 4 delete file, 5 allocate
 * file, 6 read/write file. All but the mount operate on the PFS state at
 * D_80058F4C (inside gPadState); returns the callee's result/error code.
 */
s32 dispatch_pfs_file_command(PfsFileCommand *cmd) {
    PfsFileId *fileId;
    s32 result;
    switch ((u32)cmd->command) {
    case 0:
        result = pfs_mount(gPadState, gPadState + 0x44, cmd->channel);
        break;
    case 1:
        result = osPfsGetFileState(D_80058F4C, cmd->fileNo, (s32)cmd->arg);
        break;
    case 2:
        result = __osPfsCountFreeBytes(D_80058F4C, cmd->outValue);
        break;
    case 3:
        result = pfs_identify_pak(D_80058F4C);
        break;
    case 4:
        fileId = (PfsFileId *)cmd->arg;
        result = osPfsDeleteFile(D_80058F4C, fileId->companyCode, fileId->gameCode, fileId->gameName, fileId->extName);
        break;
    case 5:
        fileId = (PfsFileId *)cmd->arg;
        result = osPfsAllocFile(D_80058F4C, fileId->companyCode, fileId->gameCode, fileId->gameName, fileId->extName, cmd->sizeOrLength, cmd->outValue);
        break;
    case 6:
        result = osPfsReadWriteFile(D_80058F4C, cmd->fileNo, cmd->write, cmd->offset, cmd->sizeOrLength, cmd->arg);
        break;
    }
    return result;
}

extern AssetArchive gModelArchive;
extern AssetArchive gGameArchive;
extern AssetArchive gTextureBankArchive;
extern AssetArchive gMenuArchive;
extern AssetArchive gLevelArchive;
extern AssetArchive gCameraArchive;
extern AssetArchive gSoundArchive;
extern AssetArchive gTextureArchive;
extern AssetArchive gEffectArchive;
extern AssetArchive gAnimationArchive;
extern AssetArchive gMusicArchive;
extern s32 gAudioBankSize;
extern void *gAudioBankRomAddress;
extern void *gAudioDmaBase;
extern char D_B1A8F6E0[];
extern char D_B1AA8E60[];
extern char D_B1A38330[];
extern char D_B1133AB0[];
extern char D_B10F55D0[];
extern char D_B0FADFC0[];
extern char D_B0E20520[];
extern char D_B0F8A6A0[];
extern char D_B113E450[];
extern char D_B11438C0[];
extern char D_B0B9E5F0[];
extern char D_B08C2010[];
extern char D_B004C000[];

/* Point each asset archive descriptor at its embedded blob and record how
   many entries the blob holds. Runs at startup, before the audio thread
   starts. The audio bank globals give its ROM address, its DMA base and
   its size. */
void init_asset_archives(void) {
    gAudioBankRomAddress = D_B1A8F6E0;
    gAudioDmaBase = D_B1AA8E60;
    gAudioBankSize = D_B1AA8E60 - D_B1A8F6E0;
    gLevelArchive.base = D_B1A38330;
    gGameArchive.base = D_B1133AB0;
    gModelArchive.base = D_B10F55D0;
    gMenuArchive.base = D_B0FADFC0;
    gTextureArchive.base = D_B0E20520;
    gEffectArchive.base = D_B0F8A6A0;
    gSoundArchive.base = D_B113E450;
    gMusicArchive.base = D_B11438C0;
    gTextureBankArchive.base = D_B0B9E5F0;
    gCameraArchive.base = D_B08C2010;
    gAnimationArchive.base = D_B004C000;
    gModelArchive.entryCount = 0x91;
    gLevelArchive.entryCount = 0xB6;
    gMenuArchive.entryCount = 0x72;
    gSoundArchive.entryCount = 0xE8;
    gTextureArchive.entryCount = 0x2F9;
    gCameraArchive.entryCount = 0x4A1;
    gMusicArchive.entryCount = 0x92;
    gEffectArchive.entryCount = 0x77;
    gAnimationArchive.entryCount = 0x258;
    gGameArchive.entryCount = 0x58;
    gTextureBankArchive.entryCount = 1;
}

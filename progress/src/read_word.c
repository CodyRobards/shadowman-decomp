s32 func_80104A4C(); s32 dma_copy(); s32 read_word(s32 arg0) { s32 *p; u8 buf[0x10]; s32 pad; if(arg0>=0)return *(s32*)arg0; p=(s32*)((((u32)(buf+0xf))>>4)<<4); dma_copy(arg0,(s32)p,4); return *p; }

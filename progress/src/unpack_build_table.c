s32 reset_huffman_table_entries(); s32 assign_canonical_huffman_codes();
/**
 * Rebuilds one Huffman table for unpack_stream from the bitstream in state (Unp: bits-left byte at +0,
 * input pointer at +4, bit buffer at +0x10): resets entryCount entries, reads a 4-bit symbol count
 * (clamped to 0x10), reads a 3-bit code length into each entry (+0xC, 0x10 stride), then assigns the
 * canonical codes by length. var_t4/var_t0 hold the 4-bit count, var_t0_2 the 3-bit code lengths.
 */
void unpack_build_table(void *table, s32 entryCount, void *state) {
u16 var_t0_2; s32 temp_a0,temp_a0_2,var_a3,var_a3_2,var_t0,var_t1,var_t1_2,var_t2,var_t4; u32 temp_a1_2,temp_v0_2; void *temp_v0_3,*var_t3;
reset_huffman_table_entries(table,entryCount&0xFF); var_t0=0; var_a3=1; var_t1=4;
do { if (*(u8*)((char*)state)==0) { { *(u32*)((char*)state+0x10)=(u32)(((*(u8*)((char*)(*(void**)((char*)state+4))+3))<<24)+((*(u8*)((char*)(*(void**)((char*)state+4))+2))<<16)+((*(u8*)((char*)(*(void**)((char*)state+4))+1))<<8)+(*(u8*)((char*)(*(void**)((char*)state+4))))); *(u8*)((char*)state)=0x10U; *(void**)((char*)state+4)=(void*)(*(void**)((char*)state+4)+2); } }
if ((*(u32*)((char*)state+0x10))&1) var_t0|=var_a3; var_a3*=2; temp_a0=var_t1-1; var_t1=temp_a0; *(u32*)((char*)state+0x10)>>=1; (*(u8*)((char*)state))-=1; } while((temp_a0&0xFF)!=0xFF);
var_t4=var_t0; temp_v0_2=var_t4&0xFF; if(temp_v0_2) { if(0x11U<=temp_v0_2)var_t4=0x10; var_t3=table; var_t2=0; if(var_t4&0xFF) { do { var_t0_2=0; do {var_a3_2=1;}while(0); var_t1_2=3; do { if(*(u8*)((char*)state)==0) { temp_v0_3=*(void**)((char*)state+4); *(u32*)((char*)state+0x10)=(u32)(((*(u8*)((char*)temp_v0_3+3))<<24)+((*(u8*)((char*)temp_v0_3+2))<<16)+((*(u8*)((char*)temp_v0_3+1))<<8)+(*(u8*)((char*)temp_v0_3))); *(u8*)((char*)state)=0x10U; *(void**)((char*)state+4)=(void*)(temp_v0_3+2); } temp_a1_2=*(u32*)((char*)state+0x10); if(temp_a1_2&1)var_t0_2|=var_a3_2; do {var_a3_2*=2;}while(0); temp_a0_2=var_t1_2-1; var_t1_2=temp_a0_2; *(u32*)((char*)state+0x10)=temp_a1_2>>1; (*(u8*)((char*)state))-=1; } while((temp_a0_2&0xFF)!=0xFF); *(u16*)((char*)var_t3+0xC)=var_t0_2; var_t2+=1; var_t3+=0x10; } while((u32)(var_t2&0xFF)<(u32)(var_t4&0xFF)); } assign_canonical_huffman_codes(table,var_t4&0xFF); }
}

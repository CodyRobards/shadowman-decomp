typedef s32 M2C_UNK; typedef s16 M2C_UNK16;
M2C_UNK setMem(M2C_UNK *, M2C_UNK, M2C_UNK);
extern M2C_UNK gBlockDescriptorTable; extern M2C_UNK *gBlockDescriptorPoolHead; extern s32 gCachedFreeDescriptor;
void init_block_descriptor_pool(void) {
 s32 temp_a1; s16 temp_v0, var_a2; s32 temp_v0_2;
  s32 temp;
 gBlockDescriptorPoolHead=&gBlockDescriptorTable; setMem(&gBlockDescriptorTable,0,0x7D0); var_a2=0;
 do {
  temp_a1=var_a2;
  if(temp_a1<0x63) {
   temp_v0_2=temp_a1*5;
   temp_v0_2 <<= 2;
   temp = temp_v0_2 + 0x10;
   *(void **)((s8 *)gBlockDescriptorPoolHead + temp)=(void *)((s8 *)gBlockDescriptorPoolHead + (temp_v0_2 + 0x14));
  }
  temp_v0=var_a2+1; var_a2=temp_v0;
  *((s8 *)gBlockDescriptorPoolHead+temp_a1*20+0xC)=0;
 } while(temp_v0<0x64);
 *((s8 *)gBlockDescriptorPoolHead+0xC)=2; gCachedFreeDescriptor=*(s32 *)((s8 *)gBlockDescriptorPoolHead+0x10);
}

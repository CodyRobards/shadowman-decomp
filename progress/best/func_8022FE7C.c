extern void *D_80059874; extern u16 D_80059880;
void func_8022FE7C(s32 arg0){
 u16 count; u16 key; u8 *base; u32 i,j; u8 *p; u16 *q;
 count=D_80059880;
 if(count==0){return;}
 base=D_80059874; i=0; p=base;
for (;;)
{
 if(*(s32*)(p+4)==arg0){
   u32 offset=i*8;
   j=i;
   key=*(u16*)p;
   if(j<count){q=(u16*)(base+(i*8)); __repair_rows: {j++;if(*q==key){*q=0xFFFF;*(s16*)((u8*)q+2)=0;}q=(u16*)((u8*)q+8);}
if (j<count) { do { goto __repair_rows; } while (0); }}
   return;
 }
 i++; p+=8;
 if(i<count)continue;
break;
}
}

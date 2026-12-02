extern u16 *D_80059874; extern s32 D_8005987C; extern u16 D_80059880;
s32 func_8022FCBC(s32 arg0,s16 arg1) {
s32 count, i, j, ok;
count=(arg0+0xFF)>>8;
D_8005987C=0; count=D_80059880; i=0; if(count!=0)do{i++;}while(i<count);
if(arg1&0x8000){i=D_80059880-1;while(i>=0){u16*e=(u16*)((u8*)D_80059874+i*8);if(e[0]==0xFFFF){ok=1;j=0;if(count!=0)do{if(((u16*)((u8*)D_80059874+(i+j)*8))[0]!=0xFFFF)ok=0;j++;}while(j<count);if(ok){j=0;if(count!=0)do{u16*p=(u16*)((u8*)D_80059874+(i+j)*8);p[0]=arg1;p[1]=count;j++;}while(j<count);return *(s32*)((u8*)e+4);}}i--;}return 0;}
i=0;if(D_80059880!=0)do{do { u16*e=(u16*)((u8*)D_80059874+i*8);if(e[0]==0xFFFF){ok=1;j=0;if(count!=0)do{if(((u16*)((u8*)D_80059874+(i+j)*8))[0]!=0xFFFF)ok=0;j++;}while(j<count);if(ok){j=0;if(count!=0)do{u16*p=(u16*)((u8*)D_80059874+(i+j)*8);p[0]=arg1;p[1]=count;j++;}while(j<count);return *(s32*)((u8*)e+4);}}i++; } while (0);}while(i<D_80059880);return 0;
}

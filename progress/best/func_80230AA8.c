s8 *func_8011BA20(s8*, s8); extern u8 *D_80059890; extern s32 D_80059898,D_8005989C; typedef struct{u16 a,b; s8 *data;} E;
s32 func_80230AA8(u32 arg0,s16 arg1){
u32 len=(arg0+0xFF)>>8, i=0,j; E *e; s32 ok;
D_80059898=0;
if(D_8005989C){do { i++; } while(i<(u32)D_8005989C); }
i=0;
loop_goto_1:
{
 if(D_8005989C) while(i<(u32)D_8005989C){e=(E*)(D_80059890+(i + (i * 7)));if(e->a==0xFFFF){ok=1;for(j=0;j<(len&0xFFFF);j++)if(((E*)(D_80059890+(i+j)*8))->a!=0xFFFF)ok=0;if(ok){for(j=0;j<(len&0xFFFF);j++){((E*)(D_80059890+(i+j)*8))->a=arg1;((E*)(D_80059890+(i+j)*8))->b=len;}func_8011BA20(e->data,0);return(s32)e->data;}}i++;}
}
if (0)
{
    goto loop_goto_1;
}
return 0;
}

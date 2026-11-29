extern void osCreateMesgQueue(void*,void*,s32); extern void func_80116FE0(s32,void*,s32); extern s32 func_80116D80(void*,void**,s32); extern void func_80116EB0(s32,void*,s32); extern void func_80118370(s32,s32); extern void func_80118630(s32,s32); extern void func_80115590(u32,s32,s32,s32); extern s32 D_8004B3FC;
#define BRK() __builtin_trap()
void func_8010635C(void){void*sp10;s32*p;
 osCreateMesgQueue(&D_8004B3FC,(u8*)&D_8004B3FC+0x18,1);func_80116FE0(8,&D_8004B3FC,0xBEEF);
 while(1){func_80116D80((u8*)&D_8004B3FC-0x184,&sp10,1);p=sp10;
 if((u32)p[0]>=2)BRK();
 if(*(s32*)((u8*)&D_8004B3FC+8)!=0)BRK();
 if(p[3]&1)BRK();if(p[2]&7)BRK();if(p[1]==0||(p[1]&1))BRK();if(p[2]>=0)BRK();
 func_80118630(p[2],p[1]);func_80115590(p[0],p[3],p[2],p[1]);func_80116D80(&D_8004B3FC,0,1);func_80118370(p[2],p[1]);func_80116EB0(p[4],sp10,1);}
}

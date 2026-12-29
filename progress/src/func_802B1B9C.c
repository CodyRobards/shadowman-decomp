f32 randomOffset(f32); f32 randomScaled(f32); s32 spawn_effect(s32, f32*, s32*, f32, f32, s32); s32 run_contact_callback(void*,s32); s32 play_effect_sound(void*,s32); extern s32 D_80036DE4; extern f32 gSweepState[];
void func_802B1B9C(void *arg0, s32 arg1, s32 arg2) {
 f32 sp18[3]; f32 temp_fs0; f32 temp;
 if (arg1 == 2) { run_contact_callback(arg0,arg2); *(s32*)((u8*)arg0+0x30)=0; return; }
 if (arg1 != 0) return;
 temp_fs0=*(f32*)0x21698C;
 sp18[0]=gSweepState[0x80/4]+randomOffset(temp_fs0);
 sp18[1]=gSweepState[0x84/4]+randomOffset(temp_fs0);
 sp18[2]=gSweepState[0x88/4]+randomOffset(temp_fs0);
 temp=randomScaled(*(f32*)0x216990)+*(f32*)0x216994;
 spawn_effect(0x34,sp18,&D_80036DE4,temp,randomScaled(*(f32*)0x216998)+*(f32*)0x21699C,3);
 play_effect_sound(arg0,2);
 *(s32*)((u8*)arg0+0x30)=0;
}

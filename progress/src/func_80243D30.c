typedef struct { unsigned char pad0[8]; s32 state; void *b; unsigned char pad10[8]; s32 lim; s32 d; unsigned char pad20[0x18]; s32 acc; } A;
extern s32 gFrameTicks;
extern s32 tick_countdown_timer(A *);
extern void complete_state_transition(A *);
extern void playSound(s32,void *,s32);
extern void transformVector(f32,f32,f32,void *,void *);
s32 func_80243D30(A *a) {
void *b=a->b; s32 mode=a->state;
switch(mode) {
case 1:
if(*(s16*)((char*)b+0x7A)==1) {
if(tick_countdown_timer(a)) { playSound(0x170,(char*)b+0x24,0); a->acc=0; a->state=2; }
} else a->state=0;
break;
case 0: break;
case 2: {
a->acc += gFrameTicks * 4;
if (a->lim < a->acc) a->state=3;
{ f32 out[3]; transformVector(0.0f,0.0f,gFrameTicks * 4,out,(char*)b+0x34);
*(f32*)((char*)b+0x24)-=out[0]; *(f32*)((char*)b+0x28)-=out[1]; *(f32*)((char*)b+0x2C)-=out[2]; }
break; }
case 3: complete_state_transition(a); *(s16*)((char*)b+0x7A)=0; break;
case 4: break;
}
return 1;
}

f32 powf(f32, f32);
extern volatile float gEffectDelta;
void func_802B6FA4(void *arg0, f32 arg1) {
 f32 scale=powf(arg1, gEffectDelta);
 *(f32*)((char*)arg0+0)*=scale;
 *(f32*)((char*)arg0+4)*=scale;
 *(f32*)((char*)arg0+8)*=scale;
}


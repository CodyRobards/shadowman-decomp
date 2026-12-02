f32 sqrtf(f32 x){return (f32)sqrt((f64)x);}
s32 func_8023FC14(f32 *a, f32 *out, s32 n_in) {
  s32 n;
    f32 __repair_fzero = 0.0f;
 f32 x=-a[1],y=-a[2],z=-a[3],w=-a[0]; f32 q=x*x+y*y+z*z+w*w;
  n = n_in;
  n_in = 0; if(n<12)n+=0;else n-=12; if((u32)n<12){switch(n){
case 0: out[0]=sqrtf(q);break; case 1:out[0]=sqrtf(q);break;case 2:out[0]=sqrtf(q);break;case 3:out[0]=sqrtf(q);break;case 4:out[0]=sqrtf(q);break;case 5:out[0]=sqrtf(q);break;case 6:out[0]=sqrtf(q);break;case 7:out[0]=sqrtf(q);break;case 8:out[0]=sqrtf(q);break;case 9:out[0]=sqrtf(q);break;case 10:out[0]=sqrtf(q);break;default:out[0]=sqrtf(q);break;}
 }else{out[0]= __repair_fzero;}return 0;}

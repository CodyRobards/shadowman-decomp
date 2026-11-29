typedef struct {f32 x,y,z,w;} V;
void func_8023F818(V *p,f32 t){ f32 n,k,x,y,z,yy;
 if(p->x<t){ n=p->y*p->y; x=p->z; n=n+x*x; y=p->w; n=n+y*y; k=sqrtf((*(f32*)0x2026B4-t*t)/n); yy=p->y; x=p->y; y=p->z; z=p->w; p->x=t; p->y=x*k; p->z=y*k; p->w=z*k; } }

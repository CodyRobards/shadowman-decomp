s32 get_node_count(void); extern s32 gNodes; extern void *gBody; extern void *gActor;
typedef struct { unsigned char pad[36]; float a,b,c;} R;
void set_body_position_from_node(s16 arg0){s32 op;void *t;void **base;int temp;u32 idx;idx=(u16)arg0;base=&gBody;(void)gActor;get_node_count();op=gNodes;temp=(idx*0x34)+op;t=(void*)temp;((R*)*base)->a=*(f32*)((s8*)t+4);((R*)*base)->b=*(f32*)((s8*)t+8)+*(f32*)0x213f48;((R*)*base)->c=*(f32*)((s8*)t+0xc);*(s16*)((s8*)gActor+0x16)=arg0;}

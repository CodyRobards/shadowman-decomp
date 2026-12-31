s32 get_node_count(void); extern s32 gNodes; extern void *gBody; extern void *gActor;
typedef struct { unsigned char pad[36]; float a,b,c;} R;
/**
 * Copies the position of path node nodeIndex (gNodes[nodeIndex], offsets +4/+8/+0xC) into the current
 * body (gBody) position at +0x24, adding the ROM float constant at 0x213F48 to the Y coordinate. Also
 * records nodeIndex into the current actor node (gActor) at +0x16, the reached-node slot the
 * actor-to-node helpers use. The get_node_count() call and its discarded result are part of the
 * original codegen.
 */
void set_body_position_from_node(s16 nodeIndex){s32 nodeBase;void *node;void **base;int nodeOffset;u32 nodeIndexU;nodeIndexU=(u16)nodeIndex;base=&gBody;(void)gActor;get_node_count();nodeBase=gNodes;nodeOffset=(nodeIndexU*0x34)+nodeBase;node=(void*)nodeOffset;((R*)*base)->a=*(f32*)((s8*)node+4);((R*)*base)->b=*(f32*)((s8*)node+8)+*(f32*)0x213f48;((R*)*base)->c=*(f32*)((s8*)node+0xc);*(s16*)((s8*)gActor+0x16)=nodeIndex;}

typedef struct { u8 dummy; u8 txsize; u8 rxsize; u8 cmd; u8 typeh; u8 typel; u8 status; u8 dummy1; } __OSContRequesFormat;
typedef struct { u16 type; u8 status; u8 errno; } OSContStatus;
extern u8 D_8004EDF0[];
extern u8 D_8004EDEC;
void func_80114438(u8 *pattern, OSContStatus *data) {
 u8 *ptr; u8 *countp=&D_8004EDEC; __OSContRequesFormat requestformat; int i; u8 bits=0;
 ptr=D_8004EDF0;
 for(i=0;i<*countp;i++,ptr+=sizeof(requestformat),data++) {
  requestformat=*((__OSContRequesFormat*)ptr);
  data->errno=((requestformat.rxsize&0xC0)>>4);
  if(data->errno!=0) continue;
  data->type=(requestformat.typel<<8)|requestformat.typeh;
  data->status=requestformat.status;
  bits|=(1<<i);
 }
 *pattern=bits;
}

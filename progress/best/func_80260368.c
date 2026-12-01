extern s32 D_80030630;
s32 func_80260368(s32 arg0) {
    s32 count=0;
    s32 i;
    u8 *p;
    u16 id;
    if (arg0 == 1) goto type_one;
    if (arg0 >= 2) goto check_two;
    if (arg0 == 0) goto type_zero;
    goto done;
check_two:
    if (arg0 == 2) goto type_two;
    goto done;
type_zero:
    i=0; p=(u8 *)&D_80030630;
    do {
        if (*(s16 *)p == 0x1A && (p[3]&0x38)) count++;
        i++; p+=0x20;
    } while(i<30);
    return count;
check_two_return:
    return count;
type_two:
    i=0; p=(u8 *)&D_80030630;
    do {
        if (*(s16 *)p == 0x1E && (p[3]&0x38)) count++;
        i++; p+=0x20;
    } while(i<30);
    return count;
type_one:
    i=0; p=(u8 *)&D_80030630;
    do {
        id=*(u16 *)p;
        if ((u16)(id-0xC)<2 && (p[3]&0x38)) count++;
        i++; p+=0x20;
    } while(i<30);
    return count;
done:
    return count;
}

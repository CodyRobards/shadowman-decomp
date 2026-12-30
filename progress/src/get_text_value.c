/**
 * Reads a menu text value as a float, converting from the numeric type
 * named by its valueType tag: 0=u8, 1=s8, 2=u16, 3=s16, 4=u32, 5=s32,
 * 6=u64, 7=s64, 8=f32. The u32 case reads the bits as s32 and adds
 * 2^32 (the double constant at 0x201DD8) when negative, reconstructing
 * the unsigned value before converting.
 */
f32 get_text_value(TextValueRef *value) {
    switch (value->valueType) {
    case 0:
        return *(u8 *)value->data;
    case 1:
        return *(s8 *)value->data;
    case 2:
        return *(u16 *)value->data;
    case 3:
        return *(s16 *)value->data;
    case 4:
    {
        s32 intValue = *(s32 *)value->data;
        double doubleValue = intValue;
        if (intValue < 0) {
            doubleValue += *(double *)0x201DD8;
        }
        return doubleValue;
    }
    case 5:
        return *(s32 *)value->data;
    case 6:
        return *(unsigned long long *)value->data;
    case 7:
        return *(long long *)value->data;
    case 8:
        return *(f32 *)value->data;
    }
}

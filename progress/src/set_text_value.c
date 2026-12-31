typedef struct MenuValueSlot {
    void *destination;
    u32 valueType;
    u8 pad08[0x14];
    f32 (*transform)(f32);
} MenuValueSlot;
u64 convert_f32_to_u64(f32);
s64 convert_f32_to_s64(f32);
#define FLOAT_TO_U32_AT(x, address) ({ f32 _x = (x); f32 _limit = *(f32 *)(address); u32 _result; if (!(_limit <= _x)) _result = (s32)_x; else { _result = (s32)(_x - _limit); _result |= 0x80000000; }; _result; })
/**
 * Stores a float into a menu item's typed destination (the write half of
 * get_text_value), switching on valueType: 0 u8, 1 s8, 2 u16, 3 s16,
 * 4 u32, 5 s32, 6 u64, 7 s64, 8 f32. If the item has a transform callback
 * at +0x1C (flags/limits live in the pad at +0x08..+0x17), the value is
 * passed through it first. Called by adjust_menu_item_value.
 */
void set_text_value(MenuValueSlot *item, f32 value)
{
    if (item->transform != NULL) value = item->transform(value);
    switch (item->valueType) {
    case 0: *(u8 *)item->destination = FLOAT_TO_U32_AT(value, 0x201E04); break;
    case 1: *(s8 *)item->destination = (s32)value; break;
    case 2: *(u16 *)item->destination = FLOAT_TO_U32_AT(value, 0x201E08); break;
    case 3: *(s16 *)item->destination = (s32)value; break;
    case 4: *(u32 *)item->destination = FLOAT_TO_U32_AT(value, 0x201E0C); break;
    case 5: *(s32 *)item->destination = (s32)value; break;
    case 6: *(u64 *)item->destination = (u64)value; break;
    case 7: *(s64 *)item->destination = (s64)value; break;
    case 8: *(f32 *)item->destination = value; break;
    }
}

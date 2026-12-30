/** Flags word (+0x08) of a menu value slot. */
#define MENU_VALUE_FLAG_MINIMUM  0x1  /* clamp the adjusted value up to minimum (+0x14) */
#define MENU_VALUE_FLAG_MAXIMUM  0x2  /* clamp the adjusted value down to maximum (+0x10) */
#define MENU_VALUE_FLAG_BITFLAGS 0x8  /* delta sets/clears bits instead of being added */

typedef struct MenuValueSlot {
    void *destination;
    u32 valueType;
    u16 flags;
    u16 pad0A;
    f32 step;
    f32 maximum;
    f32 minimum;
    u8 pad18[4];
    f32 (*transform)(f32);
} MenuValueSlot;

f32 get_text_value(MenuValueSlot *);
void set_text_value(MenuValueSlot *, f32);

inline static int is_negative(s32 value)
{
    return value < 0;
}

/**
 * Adjusts a menu item's value by delta (the caller passes +/- the item's
 * step at +0x0C) and stores the result back through set_text_value. With
 * MENU_VALUE_FLAG_BITFLAGS the delta's bits are set, or cleared when the
 * delta is negative, instead of being added. Otherwise the delta is added
 * and the result clamped to minimum/maximum when those flags are present.
 */
void adjust_menu_item_value(MenuValueSlot *item, f32 delta)
{
    f32 currentValue;
    f32 newValue;
    s32 currentInt;
    s32 deltaInt;
    u16 flags;

    currentValue = get_text_value(item);
    flags = item->flags;
    if (flags & MENU_VALUE_FLAG_BITFLAGS)
    {
        currentInt = (s32) currentValue;
        deltaInt = (s32) delta;
        if (deltaInt < 0)
        {
            if (is_negative(deltaInt))
            {
                deltaInt = -deltaInt;
            }
            currentInt &= ~deltaInt;
        }
        else
        {
            currentInt |= deltaInt;
        }
        newValue = (f32) currentInt;
    }
    else
    {
        newValue = currentValue + delta;
        if (flags & MENU_VALUE_FLAG_MINIMUM)
        {
            if (newValue < item->minimum)
            {
                newValue = item->minimum;
            }
        }
        if (item->flags & MENU_VALUE_FLAG_MAXIMUM)
        {
            if (item->maximum < newValue)
            {
                newValue = item->maximum;
            }
        }
    }
    set_text_value(item, newValue);
}

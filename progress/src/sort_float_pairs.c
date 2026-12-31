/**
 * Sorts each adjacent pair among the first six floats ascending in place: (values[0], values[1]),
 * (values[2], values[3]) and (values[4], values[5]). Called while reading stream/event records, where
 * each pair is a (min, max)-style range.
 */
void sort_float_pairs(f32 *values)
{
    f32 second;
    f32 first;
    f32 fourth;
    f32 third;
    f32 sixth;
    f32 fifth;

    first = values[0];
    second = values[1];
    if (second < first) {
        values[0] = second;
        values[1] = first;
    }
    third = values[2];
    fourth = values[3];
    if (fourth < third) {
        values[2] = fourth;
        values[3] = third;
    }
    fifth = values[4];
    sixth = values[5];
    if (sixth < fifth) {
        values[4] = sixth;
        values[5] = fifth;
    }
}

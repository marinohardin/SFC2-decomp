// HYPOTHESIS: a 20-byte value type (five dwords) with an equality test; class unknown.
struct fn_005109d2_Value {
    int m00;
    int m04;
    int m08;
    int m0c;
    int m10;
    bool fn_005109d2(const fn_005109d2_Value* other) const;
};

// FUNCTION: STARFLEETOP 0x005109d2
bool fn_005109d2_Value::fn_005109d2(const fn_005109d2_Value* other) const
{
    if (m00 == other->m00 && m04 == other->m04 && m08 == other->m08 && m0c == other->m0c && m10 == other->m10)
        return true;
    return false;
}

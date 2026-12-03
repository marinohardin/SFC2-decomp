// HYPOTHESIS: the class has no name or RTTI evidence; only the member at +4 is shown by the bytes.
class fn_004881a9_Object
{
public:
    bool fn_004881a9(const fn_004881a9_Object& other) const;

    int field_0;
    int field_4;
};

// FUNCTION: STARFLEETOP 0x004881a9
bool fn_004881a9_Object::fn_004881a9(const fn_004881a9_Object& other) const
{
    return field_4 < other.field_4;
}

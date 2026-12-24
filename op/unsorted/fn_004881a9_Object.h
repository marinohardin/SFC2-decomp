//	fn_004881a9_Object.h: the owner of 0x004881a9, which compares two eight-byte entries.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004881a9_Object_h
#define fn_004881a9_Object_h 1

// HYPOTHESIS: the class has no name or RTTI evidence; only the member at +4 is shown by the bytes.
class fn_004881a9_Object
{
public:
    bool fn_004881a9(const fn_004881a9_Object& other) const;

    int field_0;
    int field_4;
};

#endif // fn_004881a9_Object_h

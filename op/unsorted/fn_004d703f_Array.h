//	fn_004d703f_Array.h: the counted array of 16-byte records that 0x004d703f sorts.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004d703f_Array_h
#define fn_004d703f_Array_h 1

// HYPOTHESIS: the object is a counted array of 16-byte records at +4; the two callees
// are cdecl range helpers (sort, then compact) whose real names are unknown.
struct fn_004d703f_Array
{
    unsigned char m_count;
    unsigned char m_pad[3];
    char m_items[1][16];

    void fn_004d703f();
    float fn_004d707c(unsigned char index);
    unsigned char fn_004d7099(float value);
    float fn_004d70ce(unsigned char index);
};

#endif // fn_004d703f_Array_h

//	fn_00406c05_Source.h: the object whose parsing members 0x00406c05 calls.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00406c05_Source_h
#define fn_00406c05_Source_h 1

// HYPOTHESIS: the first argument is an object with two parsing members (0x00408393, 0x00408365); the original type is unknown.
class fn_00406c05_Source
{
public:
    float fn_00408393(const char* s, float def);
    int fn_00408365(const char* s, int def);
    // The "Num" column's parser; 0x00406c9b is given its address.
    bool fn_0040a834(int target, const char* s);
    int m0;
    char pad04[0x18];
    int m_1c;	// HYPOTHESIS: the number the "Num" column holds
};

#endif // fn_00406c05_Source_h

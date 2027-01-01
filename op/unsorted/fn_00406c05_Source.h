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
    // The other parsers 0x00406c9b is given the addresses of; target is the tShipSpecs read into.
    bool fn_0040a741(int target, const char* s);
    bool fn_0040a76a(int target, const char* s);
    bool fn_0040a788(int target, const char* s);
    bool fn_0040a7bb(int target, const char* s);
    bool fn_0040a7dc(int target, const char* s);
    bool fn_0040a7fd(int target, const char* s, int first, int second);
    bool fn_0040a84b(int target, const char* s, int value, int unused);
    bool fn_0040a870(int target, const char* s);
    bool fn_0040a8c1(int target, const char* s, int bay, int unused);
    bool fn_0040a921(int target, const char* s);
    int m0;
    char pad04[0x18];
    int m_1c;	// HYPOTHESIS: the number the "Num" column holds
    int m_20;	// HYPOTHESIS: 0x0040a84b stores its number argument here
    int m_24;	// HYPOTHESIS: and here the index of the weapon name it looked up
	int m_28;	// HYPOTHESIS: the index of the arc name 0x0040a870 looked up
};

#endif // fn_00406c05_Source_h

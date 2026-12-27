#ifndef fn_006ed560_object_h
#define fn_006ed560_object_h 1

// MATCH-ONLY: a unit that calls the string members at 0x005da180 defines the switch.
#ifdef FN_006ED560_OBJECT_FN_005DA180_STRING
#include "unsorted/fn_005da180_string.h"
#else
#include <string>
#endif

class fn_006ee3d0_result;
class fn_006ee740_result;

// HYPOTHESIS: an object 0x006ed560 (763 bytes, in the SDK's code) fills from a byte buffer
// and its length; 0x10b4 bytes, built by 0x006ed510. Its name and purpose are not known.
class fn_006ed560_object
{
public:
    fn_006ed560_object();
    ~fn_006ed560_object();
    bool fn_006ed560(const unsigned char *data, unsigned int size);
    void fn_006ed860( const unsigned long* in, int inIndex, unsigned long* out, int outIndex );
    // HYPOTHESIS: encrypts one block of eight bytes; not written yet.
    void fn_006ed940(const unsigned char *in, unsigned char *out);
    // HYPOTHESIS: decrypts one block of eight bytes; not written yet.
    void fn_006ede10(const unsigned char *in, unsigned char *out);
    void fn_006ee2e0();
    fn_006ee3d0_result fn_006ee3d0(long data, long size);
    fn_006ee740_result fn_006ee740(const unsigned char *data, long size);
    bool fn_006eead0(int size);

    // HYPOTHESIS: four substitution tables and the round keys, as 0x006ed860 reads them.
    unsigned long m_0x00[4][256];
    unsigned long m_0x1000[18];
    // HYPOTHESIS: two strings, destroyed by 0x005d9e48 through 0x005da20a (std::string's _Tidy).
    std::string m1048;
    std::string m1058;
    char m_0x1068[0x48];
    bool m_0x10b0;
};

#endif	// fn_006ed560_object_h

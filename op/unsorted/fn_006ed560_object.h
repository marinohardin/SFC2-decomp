//	fn_006ed560_object.h: the keyed object that runs over a byte buffer.
// Evidence:  calls (original names and file unknown)

#ifndef fn_006ed560_object_h
#define fn_006ed560_object_h 1

// MATCH-ONLY: a unit that calls the string members at 0x005da180 defines the switch.
#ifdef FN_006ED560_OBJECT_FN_005DA180_STRING
#include "unsorted/fn_005da180_string.h"
#else
#include <string>
#endif
#include "unsorted/fn_006ee3d0_result.h"
#include "unsorted/fn_006ee740_result.h"

#ifdef FN_006ED560_OBJECT_BYTE_STRINGS
// MATCH-ONLY: a string of bytes whose copy calls the library's assign (0x006dbde0) through a pointer to
// the member, or VC6 expands it: the original's copy constructor expands the first string's and calls
// the second's.
class fn_006ed560_bytes
{
public:
    fn_006ed560_bytes(const fn_006ed560_bytes &other) : m00(other.m00), m04(0), m08(0), m0c(0)
    {
        typedef std::basic_string<unsigned char> tBytes;
        typedef tBytes &(tBytes::*iAssign)(const tBytes &, unsigned int, unsigned int);
        iAssign assign = &tBytes::assign;
        (reinterpret_cast<tBytes *>(this)->*assign)(reinterpret_cast<const tBytes &>(other), 0, (unsigned int)-1);
    }

    char m00;	// the allocator
    unsigned char *m04;
    unsigned int m08;
    unsigned int m0c;
};
#endif

#ifdef FN_006ED560_OBJECT_EXPANDED_DTOR
// MATCH-ONLY: a string by its release alone, a call that may throw: 0x006d7740 sets an unwind state for
// it, and _Tidy is declared throw() in that unit.
class fn_006ed560_string
{
public:
    ~fn_006ed560_string() { reinterpret_cast<std::string *>(this)->_TidyThrowing(); }

    unsigned long m00[4];
};
#endif

// HYPOTHESIS: an object 0x006ed560 (763 bytes, in the SDK's code) fills from a byte buffer
// and its length; 0x10b4 bytes, built by 0x006ed510, run over a buffer by 0x006ee3d0 and
// destroyed by 0x005d9e48. Its name and purpose are not known.
class fn_006ed560_object
{
public:
    fn_006ed560_object();
#ifndef FN_006ED560_OBJECT_EXPANDED_DTOR	// MATCH-ONLY: 0x006d7740 expands the compiler's own
    ~fn_006ed560_object();
#endif
    bool fn_006ed560(const unsigned char *data, int size);
    void fn_006ed860( const unsigned long* in, int inIndex, unsigned long* out, int outIndex );
    // Encrypts one block of eight bytes.
    void fn_006ed940(const unsigned char *in, unsigned char *out);
    // Decrypts one block of eight bytes.
    void fn_006ede10(const unsigned char *in, unsigned char *out);
    void fn_006ee2e0();
    bool fn_006eead0(int size);	// makes a new key of that many bytes
    fn_006ee3d0_result fn_006ee3d0(long data, long size);
    fn_006ee740_result fn_006ee740(const unsigned char *data, long size);

    // HYPOTHESIS: the members' types, by the copy constructor (0x006da2e0): five tables copied one
    // after another, two strings, eighteen dwords copied one by one, and a byte. 0x006ed860 reads the
    // first four as substitution tables and the fifth as the round keys.
    unsigned long m_0x0000[256];
    unsigned long m_0x0400[256];
    unsigned long m_0x0800[256];
    unsigned long m_0x0c00[256];
    unsigned long m_0x1000[18];
    // HYPOTHESIS: two strings, destroyed by 0x005d9e48 through 0x005da20a (std::string's _Tidy).
#ifdef FN_006ED560_OBJECT_BYTE_STRINGS	// MATCH-ONLY: for the unit that copies them: strings of bytes, by their empty string (0x007b4be4)
    std::basic_string<unsigned char> m1048;
    fn_006ed560_bytes m1058;
#elif defined( FN_006ED560_OBJECT_EXPANDED_DTOR )	// MATCH-ONLY: the first string's release is expanded, the second's called
    std::basic_string<unsigned char> m1048;
    fn_006ed560_string m1058;
#else
    std::string m1048;
    std::string m1058;
#endif
    long m_0x1068;
    long m_0x106c;
    long m_0x1070;
    long m_0x1074;
    long m_0x1078;
    long m_0x107c;
    long m_0x1080;
    long m_0x1084;
    long m_0x1088;
    long m_0x108c;
    long m_0x1090;
    long m_0x1094;
    long m_0x1098;
    long m_0x109c;
    long m_0x10a0;
    long m_0x10a4;
    long m_0x10a8;
    long m_0x10ac;
    bool m_0x10b0;
};

#endif	// fn_006ed560_object_h

#ifndef fn_006f0760_object_h
#define fn_006f0760_object_h 1

// MATCH-ONLY: the switch of unsorted/fn_006ed560_object.h, for the same string members. They are
// claimed with strings of char, so a unit that calls them sees this class's strings as such; the
// others see strings of bytes, which the original's have to be by their empty string (0x007b4be4).
#ifdef FN_006ED560_OBJECT_FN_005DA180_STRING
#include "unsorted/fn_005da180_string.h"
typedef std::basic_string<char> fn_006f0760_bytes;
#elif defined( FN_006EED00_OBJECT_DTOR_EXPANDED )	// MATCH-ONLY: 0x006d73f0 calls the _Tidy claimed with char
#include "unsorted/fn_006db000_string.h"
typedef std::basic_string<char> fn_006f0760_bytes;
#else
#include <string>
typedef std::basic_string<unsigned char> fn_006f0760_bytes;
#endif

// HYPOTHESIS: an MD5 digest, 0xa8 bytes, the second member of fn_006f1ae0_object: made empty, fed
// byte strings, and asked for its value, a byte string, at the end. 0x006d5a60 calls 0x006f0760,
// 0x006f0bd0 and 0x006f07e0 on one object. It starts with a string of bytes still to be converted.
class fn_006f0760_object
{
public:
	fn_006f0760_object();
	void fn_006f07b0();
	void fn_006f0ef0();
	fn_006f0760_bytes fn_006f07e0();
	fn_006f0760_bytes fn_006f0910( const fn_006f0760_bytes& bytes, int size );
	fn_006f0760_bytes fn_006f08e0( const fn_006f0760_bytes& bytes );
	void fn_006f0bd0( const fn_006f0760_bytes& bytes );
	void fn_006f0bf0( const char* data, int size );
	void fn_006f0f10( const unsigned long* x );
	void dc_LoadBlock();

	fn_006f0760_bytes field_0;
	unsigned long	field_10[16];	// HYPOTHESIS: a 64-byte block as words
	unsigned long	field_50[4];
	unsigned char	field_60[0x40];
	__int64			field_a0;	// the count of bits
};

#endif	// fn_006f0760_object_h

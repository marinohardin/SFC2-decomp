#ifndef fn_006f0280_object_h
#define fn_006f0280_object_h 1

// MATCH-ONLY: the switch of unsorted/fn_006ed560_object.h, for the same string members.
#ifdef FN_006ED560_OBJECT_FN_005DA180_STRING
#include "unsorted/fn_005da180_string.h"
#else
#include <string>
#endif
#include "unsorted/WONAPI__BigInteger.h"

// HYPOTHESIS: a reader of big integers over its own copy of a byte buffer, 0x18 bytes: 0x006f06b0
// reads the next DER-encoded integer, 0x006f0520 one of a given number of bytes; the constructor's
// flag makes it step over a sequence's tag and length first.
class fn_006f0280_object
{
public:
	fn_006f0280_object( const unsigned char * data, int size, bool flag );
	// The constructor calls these two on itself: the next byte, and a length.
	unsigned char fn_006f0370();
	char fn_006f04c0();
	unsigned char fn_006f0420();
	bool fn_006f0520( int size, WONAPI::BigInteger& value );
	bool fn_006f06b0( WONAPI::BigInteger& value );

	std::basic_string<char>	m_0x00;
	unsigned int	m_0x10;	// the index of the next byte
	bool	m_0x14;	// cleared by a read past the end
};

#endif	// fn_006f0280_object_h

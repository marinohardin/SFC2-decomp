#ifndef fn_006f1ae0_object_h
#define fn_006f1ae0_object_h 1

// MATCH-ONLY: the switch of unsorted/fn_006ed560_object.h, for the same string members.
#ifdef FN_006ED560_OBJECT_FN_005DA180_STRING
#include "unsorted/fn_005da180_string.h"
#else
#include <string>
#endif

// HYPOTHESIS: an object 0x006eead0 builds to fill a byte string (0x006f1d30) that it then uses as
// a key; 0xd8 bytes, with three strings that its destructor releases. Its name is not known.
class fn_006f1ae0_object
{
public:
	fn_006f1ae0_object();
	void fn_006f1d30( std::basic_string<unsigned char>& bytes );

	std::basic_string<unsigned char> m_0x00;
	std::basic_string<unsigned char> m_0x10;
	char m_0x20[0x98];
	std::basic_string<unsigned char> m_0xb8;
	char m_0xc8[0x10];
};

#endif	// fn_006f1ae0_object_h

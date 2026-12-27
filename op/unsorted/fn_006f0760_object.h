#ifndef fn_006f0760_object_h
#define fn_006f0760_object_h 1

// MATCH-ONLY: the switch of unsorted/fn_006ed560_object.h, for the same string members.
#ifdef FN_006ED560_OBJECT_FN_005DA180_STRING
#include "unsorted/fn_005da180_string.h"
#else
#include <string>
#endif

// HYPOTHESIS: the state of an MD5 digest, 0xa8 bytes, the second member of fn_006f1ae0_object;
// probably the class that unsorted/fn_006f07e0_object.h declares. The string's character type is
// a guess.
class fn_006f0760_object
{
public:
	fn_006f0760_object();
	void fn_006f07b0();

	std::basic_string<unsigned char> field_0;
	unsigned char	field_10[0x40];
	unsigned long	field_50[4];
	unsigned char	field_60[0x40];
	unsigned long	field_a0[2];
};

#endif	// fn_006f0760_object_h

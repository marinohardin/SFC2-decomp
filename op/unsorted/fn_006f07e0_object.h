#ifndef fn_006f07e0_object_h
#define fn_006f07e0_object_h 1

#include "unsorted/fn_005da180_string.h"

// HYPOTHESIS: an MD5 digest that starts with a string of bytes still to be converted; probably the
// class of 0x006f0760. The result has a destructor; that it is a string is a guess.
class fn_006f07e0_object
{
public:
	std::basic_string<char> fn_006f07e0();
	std::basic_string<char> fn_006f0910( const std::basic_string<char>& bytes, unsigned int size );
	std::basic_string<char> fn_006f08e0( const std::basic_string<char>& bytes );
	void fn_006f0bd0( const std::basic_string<char>& bytes );
	void fn_006f0bf0( const char* data, unsigned int size );
	void fn_006f1980();

	std::basic_string<char> field_0;
	unsigned long	field_10[16];	// HYPOTHESIS: a 64-byte block as words
};

#endif	// fn_006f07e0_object_h

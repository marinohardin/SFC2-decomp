#ifndef tElement_006d56b0_h
#define tElement_006d56b0_h 1

#include <string>

#include "unsorted/WONAPI__BigInteger.h"

// HYPOTHESIS: the first member (or the base) of tElement_006d56b0; only the three strings that its
// destructor (0x006d57d0) frees are known.
class tObject_006d57d0
{
public:
	~tObject_006d57d0();

	std::basic_string<unsigned char> field_00;
	std::basic_string<unsigned char> field_10;
	char m_20[ 0xb8 - 0x20 ];
	std::basic_string<unsigned char> field_b8;
	char m_c8[ 0xd8 - 0xc8 ];
};

// HYPOTHESIS: the element of the lists of unsorted/fn_006DB000.cpp and unsorted/fn_006DD000.cpp;
// its members are known from its destructor (0x006d56b0) only.
class tElement_006d56b0
{
public:
	~tElement_006d56b0();

	tObject_006d57d0 field_00;
	WONAPI::BigInteger field_d8;
	WONAPI::BigInteger field_f8;
	WONAPI::BigInteger field_118;
	WONAPI::BigInteger field_138;
	WONAPI::BigInteger field_158;
	WONAPI::BigInteger field_178;
	char m_198[ 0x1a8 - 0x198 ];	// the size by the list nodes of 0x1b0 bytes that 0x006d9870 allocates
};

#endif	// tElement_006d56b0_h

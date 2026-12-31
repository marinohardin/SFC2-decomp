//	fn_006ddee0_Value.h: the value of 0x1a8 bytes that unsorted/fn_006DD000.cpp and
//	unsorted/fn_006D7000.cpp copy.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006ddee0_Value_h
#define fn_006ddee0_Value_h 1

#include "unsorted/fn_006db000_string.h"
#include "unsorted/WONAPI__BigInteger.h"

// The string copy as 0x006ddee0 has it for all but the first: _Tidy is called.
inline std::basic_string< char, std::char_traits< char >, std::allocator< char > >::basic_string( const basic_string& _X ) :
	_Al( _X._Al )
{
	_Tidy( false );
	fn_006dbde0( _X, 0, (size_type)-1 );
}

#ifdef FN_006DDEE0_VALUE_TIDY_CALLED	// MATCH-ONLY: 0x006d7100 calls _Tidy for the first string too
typedef std::basic_string< char, std::char_traits< char >, std::allocator< char > > fn_006ddee0_string;
#else
// MATCH-ONLY: a string whose copy has _Tidy expanded.
struct fn_006ddee0_string : public std::basic_string< char, std::char_traits< char >, std::allocator< char > >
{
	fn_006ddee0_string( const fn_006ddee0_string& other ) :
		std::basic_string< char, std::char_traits< char >, std::allocator< char > >( other, 0 )
	{
	}
};
#endif

// HYPOTHESIS: a value of 0x1a8 bytes that holds three strings and six big integers. Its class is
// not known, and the other members' types are only sizes. The part at +0x10 and the base up to
// +0xd8 are shown by where the copy stores its unwind states and how it addresses the members.
struct fn_006ddee0_Part
{
	std::basic_string< char, std::char_traits< char >, std::allocator< char > >	field_0;
	char	field_10[0x40];
	char	field_50[0x10];
	char	field_60[0x40];
	int	field_a0;
	int	field_a4;
};

struct fn_006ddee0_Base
{
	fn_006ddee0_string	field_0;
	fn_006ddee0_Part	field_10;
	std::basic_string< char, std::char_traits< char >, std::allocator< char > >	field_b8;
	int	field_c8;
	__int64	field_d0;
};

struct fn_006ddee0_Value : public fn_006ddee0_Base
{
	WONAPI::BigInteger	field_d8;
	WONAPI::BigInteger	field_f8;
	WONAPI::BigInteger	field_118;
	WONAPI::BigInteger	field_138;
	WONAPI::BigInteger	field_158;
	WONAPI::BigInteger	field_178;
	int	field_198;
	int	field_19c;
	bool	field_1a0;
	bool	field_1a1;
};

#endif	// fn_006ddee0_Value_h

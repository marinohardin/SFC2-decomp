//	fn_00619a00_owner.h: a serial port in the list 0x00619080 fills.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00619a00_owner_h
#define fn_00619a00_owner_h 1

#include "unsorted/Integer.h"
#include "unsorted/fn_0060f640_str.h"

// MATCH-ONLY: the string 0x0060f640 builds, in a struct whose assignment names 0x0060f790 as the
// symbol table does.
struct fn_00619a00_Name
{
	fn_00619a00_Name( const char* s ) : f0( s ) {}
	fn_00619a00_Name &operator=( const fn_00619a00_Name &other )
	{
		*(CryptoPP::Integer*)&f0 = *(const CryptoPP::Integer*)&other.f0;
		return *this;
	}

	fn_0060f640_str f0;
};

// HYPOTHESIS: a port's name and its number; 0x00619a00 is its assignment.
class fn_00619a00_owner
{
public:
	fn_00619a00_owner() : m00( 0 ), m0c( 0 ) {}
	fn_00619a00_owner &operator=( const fn_00619a00_owner &other );

	fn_00619a00_Name	m00;
	unsigned char	m0c;
};

#endif	// fn_00619a00_owner_h

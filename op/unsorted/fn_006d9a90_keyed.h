//	fn_006d9a90_keyed.h: the keyed object of fn_006ed560_object.h with its destructor expanded.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006d9a90_keyed_h
#define fn_006d9a90_keyed_h 1

#include "unsorted/fn_006ed560_object.h"

// MATCH-ONLY: a fn_006ed560_object by a name of its own, for the unit that expands its destructor
// (claimed at 0x005d9e48 in another unit): no copy of that symbol is emitted, and the strings are
// released by hand, because the original calls _Tidy for the second and expands it for the first, and
// sets no unwind state of the first's own.
class fn_006d9a90_keyed
{
public:
#ifdef FN_006D9A90_KEYED_CONSTRUCTOR	// MATCH-ONLY: for the unit whose 0x006d8110 builds one
	fn_006d9a90_keyed()
	{
		reinterpret_cast< fn_006ed560_object* >( this )->fn_006ed560_object::fn_006ed560_object();
	}
#endif
	~fn_006d9a90_keyed()
	{
		typedef std::string tText;
		reinterpret_cast< tText* >( m1058 )->tText::~tText();
		if( m104c == 0 )
			;
		else if( refcnt( m104c ) == 0 || refcnt( m104c ) == tText::_FROZEN )
			std::allocator< unsigned char >().deallocate( m104c - 1, m1054 + 2 );
		else
			--refcnt( m104c );
		m104c = 0, m1050 = 0, m1054 = 0;
	}
	static unsigned char& refcnt( const unsigned char* buffer ) { return ( (unsigned char*)buffer )[ -1 ]; }

	unsigned long m0000[ 0x1048 / 4 ];
	char m1048[ 0x4 ];	// the first string: its allocator, its buffer, its length and its room
	unsigned char* m104c;
	unsigned int m1050;
	unsigned int m1054;
	char m1058[ 0x10 ];	// the second string
	unsigned long m1068[ 0x4c / 4 ];
};

#endif	// fn_006d9a90_keyed_h

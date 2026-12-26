// unsorted/fn_005dc089_elem.h

#if !defined( fn_005dc089_elem_h )
#define fn_005dc089_elem_h

#include "unsorted/fn_005db910_owner.h"
#include "unsorted/fn_005dc089_value.h"

// HYPOTHESIS: a vector element of 0x16c bytes, copied by the _Construct at 0x005dc089. It is the
// class fn_005db910_owner under a second name: 0x005db1d5 fills the vector with that class's default.
struct fn_005dc089_elem
{
	// The copy constructor (0x005dc2a9) and the destructor (0x005db882) are claimed on the
	// struct's other two names.
	fn_005dc089_elem( const fn_005dc089_elem& source )
	{
		((fn_005dc089_value*)this)->fn_005dc089_value::fn_005dc089_value( (const fn_005dc089_value&)source );
	}
	~fn_005dc089_elem()
	{
		((fn_005db910_owner*)this)->fn_005db910_owner::~fn_005db910_owner();
	}
	// The class's own assignment, which keeps the vector's erase out of line.
	fn_005dc089_elem& operator=( const fn_005dc089_elem& source )
	{
		(fn_005db910_owner&)*this = (const fn_005db910_owner&)source;
		return *this;
	}
	// The equality and the order std::unique and std::sort use.
	bool operator==( const fn_005dc089_elem& other ) const
	{
		return ((fn_005db910_owner*)this)->fn_005db922( (fn_005db910_owner&)other );
	}
	bool operator<( const fn_005dc089_elem& other ) const
	{
		return ((fn_005db910_owner*)this)->fn_005dba35( (fn_005db910_owner&)other );
	}
	char field_00[0x16c];
};

#endif

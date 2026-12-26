// Unit:      unsorted/fn_00610000.cpp
// Functions: 0x00610000 to 0x00610f50, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <objbase.h>

#include "unsorted/fn_00619af0_owner.h"
#include "unsorted/fn_00614330_Owner.h"

#define c_tNetControl_8D00_DESTRUCTOR	// MATCH-ONLY: for 0x00610000
#define fn_0060f950_Object_DESTRUCTOR	// MATCH-ONLY: for 0x00610000
#include "unsorted/fn_0060f950_Object.h"
#include "unsorted/fn_00616000_DirectPlayHolder.h"

extern c_tNetControl_8D00 *g_00c3b628;

// HYPOTHESIS: the library's std::copy for the elements of field_13c, whose type is not known.
unsigned short *fn_00613d00( unsigned short *first, unsigned short *last, unsigned short *dest );

// MATCH-ONLY: the library's clear, with the copy by address. The linker shares one empty _Destroy
// (0x006dfe40) between the vectors of plain values, and the symbol table names it for unsigned
// short, hence the base class.
class fn_00610000_vector : public std::vector<unsigned short>
{
public:
	iterator	eraseRange( iterator first, iterator last )
	{
		iterator s = fn_00613d00( last, end(), first );
		_Destroy( s, end() );
		_Last = s;
		return first;
	}
	void	clearAll() { eraseRange( begin(), end() ); }
};

// HYPOTHESIS: 0x006169a0 is claimed on fn_00616000_DirectPlayHolder, which has this class's layout;
// the two are to be merged.
// HYPOTHESIS: every byte agrees; the one difference is the name of the callee 0x006141b0. It is
// claimed as ~fn_006141b0_class, and a library match names it ~twVolume, which is 0x00620ee0.
// FUNCTION: STARFLEETOP 0x00610000
fn_0060f950_Object::~fn_0060f950_Object()
{
	( (fn_00616000_DirectPlayHolder *)this )->fn_006169a0();
	if ( g_00c3b628 )
		g_00c3b628 = 0;
	if ( g_00c3b62c )
	{
		delete g_00c3b62c;
		g_00c3b62c = 0;
	}
	if ( field_ac )
		::operator delete( (void *)field_ac );
	( (fn_00612d10_erase_tree *)&field_11c )->clear();
	( (fn_00610000_vector *)&field_13c )->clearAll();
	DeleteCriticalSection( &field_168 );
	DeleteCriticalSection( &field_180 );
	DeleteCriticalSection( &field_198 );
	CoUninitialize();
}

// HYPOTHESIS: the error class with vtable 0x007b65f0, which has no name in the exe. It is the class
// unsorted/fn_00616000_Error.h declares without its base, so the two are to be merged.
class fn_006107f0_owner : public fn_00619af0_owner
{
public:
	fn_006107f0_owner( const fn_006107f0_owner& other );
};

// HYPOTHESIS: the compiler's implicit copy constructor, written out.
// FUNCTION: STARFLEETOP 0x006107f0
fn_006107f0_owner::fn_006107f0_owner( const fn_006107f0_owner& other )
	: fn_00619af0_owner( other )
{
}

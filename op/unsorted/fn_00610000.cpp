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
#include "unsorted/fn_00613f80_Target.h"
#include "unsorted/Integer.h"
#include "unsorted/fn_00616000_Error.h"
#include "unsorted/fn_00618830_owner.h"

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

void fn_006123b0( const char* pText );

typedef std::map<long, long> fn_006104d0_map;

// MATCH-ONLY: for 0x006104d0, which calls the library's insert (0x006135a0) and expands the rest.
template<> fn_006104d0_map::_Imp::_Pairib fn_006104d0_map::_Imp::insert( const value_type& _V );

// HYPOTHESIS: the string class's comparison with a C string, expanded wherever it is used: the
// original builds a named string, compares and destroys it before it tests the result.
inline bool fn_006104d0_equal( const fn_0060f640_str& a, const char* b )
{
	fn_0060f640_str other( b );
	return a.fn_0060f6f0( other );
}

// MATCH-ONLY: map's operator[] for 0x006104d0, written as the tree's insert; through the map, VC6
// leaves calls to the library's small functions that the original does not have.
inline long& fn_006104d0_at( fn_006104d0_map::_Imp& tree, const long& key )
{
	fn_006104d0_map::_Imp::_Pairib result = tree.insert( fn_006104d0_map::value_type( key, long() ) );
	return ( *result.first ).second;
}

// HYPOTHESIS: the map at +0x5c holds a description for each kind of connection (0x006135a0 is
// map<long, long>'s insert). An unknown name leaves the pointer unset, as in the original.
// FUNCTION: STARFLEETOP 0x006104d0
int fn_0060f950_Object::fn_006104d0( fn_0060f640_str* name )
{
	if ( field_40 )
		return 8;
	fn_00618830_owner *connectionDescription;
	if ( fn_006104d0_equal( *name, "IP" ) )
		connectionDescription = (fn_00618830_owner *)fn_006104d0_at( *(fn_006104d0_map::_Imp *)&field_5c, 1 );
	else if ( fn_006104d0_equal( *name, "IPX" ) )
		connectionDescription = (fn_00618830_owner *)fn_006104d0_at( *(fn_006104d0_map::_Imp *)&field_5c, 2 );
	else if ( fn_006104d0_equal( *name, "Modem" ) )
		connectionDescription = (fn_00618830_owner *)fn_006104d0_at( *(fn_006104d0_map::_Imp *)&field_5c, 3 );
	else if ( fn_006104d0_equal( *name, "Serial" ) )
		connectionDescription = (fn_00618830_owner *)fn_006104d0_at( *(fn_006104d0_map::_Imp *)&field_5c, 4 );
	else if ( fn_006104d0_equal( *name, "Null" ) )
	{
		field_40 = 5;
		return 0;
	}
	else if ( fn_006104d0_equal( *name, "DPSim" ) )
		connectionDescription = (fn_00618830_owner *)fn_006104d0_at( *(fn_006104d0_map::_Imp *)&field_5c, 6 );
	try
	{
		if ( connectionDescription == 0 )
			throw fn_00616000_Error( "connectionDescription", fn_00619a20_Context() );
		if ( !connectionDescription->fn_00618830() )
			throw fn_00616000_Error( "connectionDescription->mIsValid()", fn_00619a20_Context() );
		if ( field_40 == 0 )
			field_40 = connectionDescription->m_18;
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
		return 2;
	}
	return 0;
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

char* fn_004307c5();

#include "unsorted/fn_00610860_Object.h"









// FUNCTION: STARFLEETOP 0x00610810
long fn_0060f950_Object::fn_00610810()
{
	( (fn_00616000_DirectPlayHolder *)this )->fn_00614990();
	return 0;
}

// FUNCTION: STARFLEETOP 0x00610820
long fn_0060f950_Object::fn_00610820( int unused, std::vector< void* >* list, bool flag )
{
	unsigned long flags = 0x41;
	if ( !flag )
		flags = 0x51;
	return fn_00617960( fn_006149b0( list, flags, fn_004307c5(), "", 0 ) );
}

// MATCH-ONLY: the string's assignment is claimed as CryptoPP::Integer's (0x0060f790), which the
// casts name.
// FUNCTION: STARFLEETOP 0x00610860
long fn_0060f950_Object::fn_00610860( fn_0060f640_str* name, int b, fn_0060f640_str* password, int d, void* e, int f )
{
	if ( field_40 == 5 )
	{
		field_d8.m00 = 0;
		*(CryptoPP::Integer*)&field_d8.m04 = *(const CryptoPP::Integer*)&field_c0;
		field_d8.m10.fn_0060f810( "" );
		field_d8.m24 = true;
		field_d8.m20 = 1;
		return 0;
	}
	long hr = fn_00614f10( name, password, fn_004307c5(), d, e, f );
	if ( hr == 0 && field_c0.fn_0060f6e0() )
	{
		field_d8.m00 = 0;
		field_d8.m04.fn_0060f810( "" );
		field_d8.m10.fn_0060f810( "" );
		field_d8.m24 = false;
		field_d8.m20 = 0;
		int found = fn_00615520( &field_c0, &field_cc, 1, 0 );
		if ( found == 0 )
			hr = 0x8877003c;
	}
	if ( field_138 && hr == 0 )
	{
		{
			fn_0060f640_str group( "InternalSessionGroup" );
			hr = fn_00615ec0( group, 0x1000, &field_18 );
		}
		fn_00615ff0( field_18.field_00, field_d8.m00 );
	}
	if ( hr == 0 && field_bc )
		( (fn_00610860_Object *)field_bc )->v3( 0x1450 );
	fn_00618560();
	return fn_00617960( hr );
}

// FUNCTION: STARFLEETOP 0x00610f20
long fn_0060f950_Object::fn_00610f20( int unused, fn_00432c88_Object** out )
{
	*out = &field_08;
	return 0;
}

// FUNCTION: STARFLEETOP 0x00610f30
long fn_0060f950_Object::fn_00610f30( int unused, long* out )
{
	*out = g_00c3b62c->fn_00614380();
	return 0;
}

// FUNCTION: STARFLEETOP 0x00610f50
long fn_0060f950_Object::fn_00610f50( int a, fn_0060f640_str* b, unsigned short c, int d, int e )
{
	fn_00613f80_Target desc;
	long hr = ( (fn_00616000_DirectPlayHolder *)this )->fn_00616540( &desc );
	if ( hr == 0 )
	{
		if ( a == 0x1000 )
			desc.m04 |= 0x24;
		desc.m28 = c;
		fn_00617cd0( &desc, d, e );
		hr = ( (fn_00616000_DirectPlayHolder *)this )->fn_00616620( &desc );
	}
	return fn_00617960( hr );
}

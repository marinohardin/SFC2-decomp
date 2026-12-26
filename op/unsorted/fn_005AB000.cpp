// Unit:      unsorted/fn_005AB000.cpp
// Functions: 0x005ab111 to 0x005ab5a5, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>

#include "unsorted/tHexPoint.h"
#include "unsorted/fn_005bc938_elem.h"
#include "unsorted/fn_005ab63a_owner.h"
#include "unsorted/nAsyncMapProcedures__tEconomicReport.h"
#include "Common/MemberCallback.h"
#include "unsorted/fn_00463046_owner.h"
#include "unsorted/fn_005b776b_owner.h"
#include "unsorted/fn_005c478f_Holder.h"
#include "unsorted/nAsyncMapProcedures__tCreateBaseAIs.h"
#include "unsorted/tAICharacterParameters.h"
#include <vector>

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: a 32-byte element type whose copy constructor is at 0x005ab500.
struct fn_005ab500_elem
{
	fn_005ab500_elem(const fn_005ab500_elem&);

	// HYPOTHESIS: a tHexPoint (0x14 bytes) followed by three words; the class is not recovered.
	char pad00[0x14];
	int f14;
	int f18;
	int f1c;
};

// MATCH-ONLY: declared only, so that it is called out of line (0x005529c6).
template<> void std::vector<tAICharacterParameters>::push_back( const tAICharacterParameters & _X );

// MATCH-ONLY: the library's size, written out as a specialization so that it has source lines to
// claim; it stands ahead of its first use, out of address order.
// FUNCTION: STARFLEETOP 0x005ab496
template<> inline std::vector<tAICharacterParameters>::size_type std::vector<tAICharacterParameters>::size() const
{
	return (_First == 0 ? 0 : _Last - _First);
}

// Adds the parameters of one base's AI character to field_58: the ship's class and battle value
// follow from the flags of the element.
// HYPOTHESIS: the element is a hex point, two sets of flags (+0x14 and +0x18) and the race (+0x1c).
// FUNCTION: STARFLEETOP 0x005ab111
void nAsyncMapProcedures::tCreateBaseAIs::fn_005ab111( fn_005bc938_elem*& element )
{
	long value = ( (fn_005c478f_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c4e1c();

	tStrength strength;
	strength.field_0xc = strength.field_0x10 = 1;

	eClassTypes maxClass;
	eClassTypes minClass;
	int32 minBPV = 0;
	int32 maxBPV = 999999;

	fn_005ab500_elem*& hex = (fn_005ab500_elem*&)element;

	long race = hex->f1c;
	if( race == 0x17 )
		race = 0x10;

	if( hex->f14 > 0 )
	{
		if( hex->f14 & 1 )
		{
			minClass = (eClassTypes)0x10;
			maxClass = (eClassTypes)0x10;
			minBPV = 600;
			maxBPV = 900;
		}
		else if( hex->f14 & 2 )
		{
			minClass = (eClassTypes)0xf;
			maxClass = (eClassTypes)0xf;
			minBPV = 200;
			maxBPV = 375;
		}
		else if( hex->f14 & 4 )
		{
			minClass = (eClassTypes)0xe;
			maxClass = (eClassTypes)0xe;
			minBPV = 150;
			maxBPV = 275;
		}
		else if( hex->f14 & 8 )
		{
			minClass = (eClassTypes)0x13;
			maxClass = (eClassTypes)0x13;
			minBPV = 50;
			maxBPV = 60;
		}
		else if( hex->f14 & 0x10 )
		{
			minClass = (eClassTypes)0x13;
			maxClass = (eClassTypes)0x13;
			minBPV = 15;
			maxBPV = 25;
		}
	}

	if( hex->f18 > 0 )
	{
		if( hex->f18 & 7 )
		{
			minClass = (eClassTypes)0x12;
			maxClass = (eClassTypes)0x12;
			minBPV = 800;
			maxBPV = 1500;
		}
		else if( hex->f18 & 0x38 )
		{
			minClass = (eClassTypes)0x12;
			maxClass = (eClassTypes)0x12;
			minBPV = 150;
			maxBPV = 500;
		}
		else if( hex->f18 & 0x1c0 )
		{
			minClass = (eClassTypes)0x12;
			maxClass = (eClassTypes)0x12;
			minBPV = 50;
			maxBPV = 100;
		}
		else if( hex->f18 & 0xe00 )
		{
			minClass = (eClassTypes)0x12;
			maxClass = (eClassTypes)0x12;
			minBPV = 50;
			maxBPV = 100;
		}
	}

	tShipStrength ship( minClass, maxClass, minBPV, maxBPV );
	// MATCH-ONLY: push_back is reached through the folded copy claimed at 0x00463046.
	( (fn_00463046_owner*)&strength.field_0x14 )->fn_00463046( (int)&ship );

	std::vector<tAICharacterParameters>& parameters = (std::vector<tAICharacterParameters>&)field_58;
	tAICharacterParameters character( race, *(tHexPoint*)element, 3, value, strength, parameters.size() + 1000, 3, true, false );
	parameters.push_back( character );
}

// MATCH-ONLY: these stand for the library's inline size, capacity, copy, _Ucopy and allocate.
inline unsigned int fn_005ab2e7_size( const fn_005aae14_vector& v )
{
	return ( v.m_first == 0 ? 0 : v.m_last - v.m_first );
}

inline unsigned int fn_005ab2e7_capacity( const fn_005aae14_vector& v )
{
	return ( v.m_first == 0 ? 0 : v.m_end - v.m_first );
}

inline fn_005bc938_elem* fn_005ab2e7_copy( const fn_005bc938_elem* f, const fn_005bc938_elem* l, fn_005bc938_elem* x )
{
	for( ; f != l; ++x, ++f )
		x->FUN_005ab4d9( *f );
	return x;
}

inline fn_005bc938_elem* fn_005ab2e7_ucopy( const fn_005bc938_elem* f, const fn_005bc938_elem* l, fn_005bc938_elem* p )
{
	for( ; f != l; ++p, ++f )
		FUN_005ab4ac( p, *f );
	return p;
}

inline fn_005bc938_elem* fn_005ab2e7_Allocate( int n, fn_005bc938_elem* )
{
	if( n < 0 )
		n = 0;
	return (fn_005bc938_elem*)operator new( (unsigned int)n * sizeof( fn_005bc938_elem ) );
}

inline fn_005bc938_elem* fn_005ab2e7_allocate( unsigned int n, const void* )
{
	return fn_005ab2e7_Allocate( (int)n, (fn_005bc938_elem*)0 );
}

inline const fn_005bc938_elem* fn_005ab2e7_end( const fn_005aae14_vector& v )
{
	return v.m_last;
}

// MATCH-ONLY: the library's _Destroy, once with the call VC6 makes to the deleting destructor
// (with 0) and once with the destructor itself.
inline void fn_005ab2e7_destroy_tail( fn_005bc938_elem* f, fn_005bc938_elem* l )
{
	for( ; f != l; ++f )
		f->FUN_005ab527( 0 );
}

inline void fn_005ab2e7_destroy( fn_005bc938_elem* f, fn_005bc938_elem* l )
{
	for( ; f != l; ++f )
		f->FUN_005aae47();
}

// FUNCTION: STARFLEETOP 0x005ab2df
void nAsyncMapProcedures::tCreateBaseAIs::fn_005ab2df( const nDataStore::tBuffer* )
{
	fn_00719050();
}

// The library's vector assignment.
// FUNCTION: STARFLEETOP 0x005ab2e7
fn_005aae14_vector& fn_005aae14_vector::fn_005ab2e7( const fn_005aae14_vector& other )
{
	if( this == &other )
		;
	else if( fn_005ab2e7_size( other ) <= fn_005ab2e7_size( *this ) )
	{
		fn_005bc938_elem* s = fn_005ab2e7_copy( other.m_first, other.m_last, m_first );
		fn_005ab2e7_destroy_tail( s, m_last );
		m_last = m_first + fn_005ab2e7_size( other );
	}
	else if( fn_005ab2e7_size( other ) <= fn_005ab2e7_capacity( *this ) )
	{
		const fn_005bc938_elem* s = other.m_first + fn_005ab2e7_size( *this );
		fn_005ab2e7_copy( other.m_first, s, m_first );
		fn_005ab2e7_ucopy( s, fn_005ab2e7_end( other ), m_last );
		m_last = m_first + fn_005ab2e7_size( other );
	}
	else
	{
		fn_005ab2e7_destroy( m_first, m_last );
		operator delete( m_first );
		m_first = fn_005ab2e7_allocate( fn_005ab2e7_size( other ), (void*)0 );
		m_last = fn_005ab2e7_ucopy( other.m_first, other.m_last, m_first );
		m_end = m_last;
	}
	return *this;
}

// MATCH-ONLY: never called; makes VC6 emit the size specialization above (0x005ab496) out of line.
#pragma inline_depth( 0 )
unsigned int fn_005ab496_emit( const std::vector<tAICharacterParameters>& v )
{
	return v.size();
}
#pragma inline_depth()

// HYPOTHESIS: fn_005bc938_elem and fn_005ab500_elem are the same 32-byte element; the
// construct copies it with the copy constructor 0x005ab500.
// FUNCTION: STARFLEETOP 0x005ab4ac
void FUN_005ab4ac(fn_005bc938_elem *_P, const fn_005bc938_elem &_V)
{
	new ((void*)_P) fn_005ab500_elem(*(const fn_005ab500_elem*)&_V);
}

// HYPOTHESIS: the first 0x14 bytes are assigned with 0x005b69b0, taken to be tHexPoint's
// assignment; the three words after it are copied.
// FUNCTION: STARFLEETOP 0x005ab4d9
fn_005bc938_elem &fn_005bc938_elem::FUN_005ab4d9(const fn_005bc938_elem &_X)
{
	*(tHexPoint*)this = *(const tHexPoint*)&_X;
	((fn_005ab500_elem*)this)->f14 = ((const fn_005ab500_elem*)&_X)->f14;
	((fn_005ab500_elem*)this)->f18 = ((const fn_005ab500_elem*)&_X)->f18;
	((fn_005ab500_elem*)this)->f1c = ((const fn_005ab500_elem*)&_X)->f1c;
	return *this;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ab500
fn_005ab500_elem::fn_005ab500_elem(const fn_005ab500_elem& o)
{
	( (tHexPoint*)this )->tHexPoint::tHexPoint( *(const tHexPoint*)&o );
	f14 = o.f14;
	f18 = o.f18;
	f1c = o.f1c;
}

// FUNCTION: STARFLEETOP 0x005ab527
fn_005bc938_elem *fn_005bc938_elem::FUN_005ab527(unsigned char flags)
{
	FUN_005aae47();
	if( flags & 1 )
	{
		operator delete( this );
	}
	return this;
}

// FUNCTION: STARFLEETOP 0x005ab581
void fn_005ab581()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ab58d
void fn_005ab58d()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ab599
void fn_005ab599()
{
	atexit(fn_004bd431);
}

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// MATCH-ONLY: the cast names the callback by the class its own unit gives it.
// FUNCTION: STARFLEETOP 0x005ab5a5
nAsyncMapProcedures::tEconomicReport::tEconomicReport( tMapRelayS* param_1, void* param_2 ) :
	field_44( param_1 ),
	field_48( param_2 )
{
	fn_00718f10( 0x1c, new tMemberCallback<tEconomicReport,const nDataStore::tBuffer*>( this, reinterpret_cast<void (tEconomicReport::*)( const nDataStore::tBuffer* )>( &fn_005ab63a_owner::fn_005ab63a ) ) );
	fn_00719050();
}

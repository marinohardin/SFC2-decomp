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

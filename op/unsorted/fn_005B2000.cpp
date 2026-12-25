// Unit:      unsorted/fn_005B2000.cpp
// Functions: 0x005b2029 to 0x005b26e4, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMapProcedures__tProcessMap.h"
#include "unsorted/tMetaMapHex.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// HYPOTHESIS: the owner is unknown; it holds a tMetaMapHex at +0x90 and the value set below at +0x1d0.
class fn_005b2029_owner
{
public:
	void fn_005b2029( int param_1, int param_2 );

	char pad00[0x90];
	tMetaMapHex m_90;
	char pad160[0x70];
	int m_1d0;
};

// FUNCTION: STARFLEETOP 0x005b2029
void fn_005b2029_owner::fn_005b2029( int param_1, int param_2 )
{
	m_90.fn_0053a4ae( param_1, param_2 );
	if( m_90.fn_0053a33c() > 0 || m_90.fn_0053a35c() > 0 )
		m_1d0 = param_2;
}

// FUNCTION: STARFLEETOP 0x005b26c0
void fn_005b26c0()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005b26cc
void fn_005b26cc()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005b26d8
void fn_005b26d8()
{
	atexit(fn_004bd431);
}

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005b26e4
nAsyncMapProcedures::tProcessMap::tProcessMap( void* relay ) :
	field_44( relay )
{
	fn_00718f10( 4, new tMemberCallback<tProcessMap,const nDataStore::tBuffer*>( this, fn_005b2773 ) );
	fn_00719050();
}

// Unit:      unsorted/fn_005F6DC8.cpp
// Functions: 0x005f6dc8 to 0x005f6ea0, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncChatPanelProcedures__tInitialize.h"
#include "unsorted/fn_0055dca2_tree.h"
#include "Common/MemberCallback.h"
#include <stdlib.h>

void fn_004bd431();

// Defined in unsorted/tVerification.cpp (0x0055fd14).
template<> void fn_0055dd78_tree::_Init();

// MATCH-ONLY: opens the tree's protected _Init, the one body the exe keeps for this map and that one.
struct fn_005f6dc8_tree : fn_0055dd78_tree
{
	void fn_init() { _Init(); }
};

template<> inline void fn_0055dca2_tree::_Init()
{
	( (fn_005f6dc8_tree*)this )->fn_init();
}

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005f6dbc
void fn_005f6dbc()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005f6dc8
nAsyncChatPanelProcedures::tInitialize::tInitialize( void* relay, void* param_2 )
	: field_44( relay ), field_48( param_2 )
{
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005f6ef7 ) );
	fn_00718f10( 2, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005f6fa2 ) );
	fn_00718f10( 1, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005f7113 ) );
	fn_00719050();
}

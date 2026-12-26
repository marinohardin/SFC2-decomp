// Unit:      unsorted/tPlayerInfoPanel.cpp
// Functions: 0x005fe97e to 0x005fec3d, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "Common/BaseTypes.h"
#include "Common/MemberCallback.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_004D3143.h"

class tObject_005391b0;
class fn_004d3ef7_object;
fn_004d3ef7_object* fn_004d3278( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6, long arg7 );

namespace nSwitch
{
	class tAsyncProcedure;
};

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it; the original inlines it in 0x005fea63.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it at 0x005fe99a.
// MATCH-ONLY: the SDK declares no throw(); the operator delete in the body would otherwise keep
// the unwind state store (as in Source/MetaClient/MetaClientMap/MetaViewPortHandler.cpp).
// HYPOTHESIS: it belongs in Common/Thread/Optex.h, shared by the units, once they can move.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// The SDK's inline guard destructor, in the form tClientCharacter.cpp claims as the game's copy
// (0x00429a18).
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

#include "unsorted/tMetaClientPanel.h"
// The class tMetaClientPanel is in unsorted/tMetaClientPanel.h; empty lines keep the line numbers.




























#include "unsorted/tPlayerInfoPanel.h"





































// FUNCTION: STARFLEETOP 0x005fe97e
// FUNCTION: STARFLEETOP 0x005fe99a
tPlayerInfoPanel::~tPlayerInfoPanel()
{
}

// FUNCTION: STARFLEETOP 0x005fea19
bool tPlayerInfoPanel::fn_slot3()
{
	tOptex::tGuard guard( &field_b8 );
	fn_005d3c14();
	return false;
}

// FUNCTION: STARFLEETOP 0x005fea63
void tPlayerInfoPanel::fn_slot4()
{
	tOptex::tGuard guard( &field_b8 );
	fn_0071b620( 0, new tMemberCallback< tPlayerInfoPanel, nSwitch::tAsyncProcedure** >( this, fn_005ff6e1 ) );
	fn_0071b620( 1, new tMemberCallback< tPlayerInfoPanel, nSwitch::tAsyncProcedure** >( this, fn_005ff745 ) );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005feaf3
void tPlayerInfoPanel::fn_slot18()
{
	tOptex::tGuard guard( &field_b8 );
	for ( std::vector< std::string >::iterator it = field_e8.begin(); it != field_e8.end(); ++it )
	{
		const char* name = it->c_str();
		fn_004d3ef7_object* control = fn_004d3278( (long) name, 0, 0, 0, 0, fn_slot17(), fn_slot16() );
		( (fn_00571a58_owner*) &field_d8 )->fn_00571a69( (int) &control );
		fn_004d3340( it->c_str() );
	}
	for ( void** p = field_d8.m_first; p != field_d8.m_last; ++p )
	{
		void* item = fn_005ff67b( *p );
		( (fn_00571a58_owner*) &field_f8 )->fn_00571a69( (int) &item );
	}
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005febd1
void tPlayerInfoPanel::fn_slot19()
{
	tOptex::tGuard guard( &field_b8 );
	field_f8.fn_005ff7ac();
	field_d8.fn_005ff7ac();
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005fec24
void tPlayerInfoPanel::fn_slot14( long, long, long, long, long, long, long, long )
{
	field_b8.Enter();
	field_b8.Leave();
}

// FUNCTION: STARFLEETOP 0x005fec3d
void tPlayerInfoPanel::fn_slot15()
{
	tOptex::tGuard guard( &field_b8 );
	fn_005fed98();
	fn_005fee7f();
	fn_005fef88();
	fn_005ff141();
	fn_005ff35b();
	fn_005ff451();
	guard.Leave();
}

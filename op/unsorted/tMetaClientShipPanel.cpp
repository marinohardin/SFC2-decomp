#include "unsorted/tMetaClientShipPanelCreator.h"
#include "unsorted/fn_005f222a_owner.h"
#include "Common/MemberCallback.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tObject_0092deb4.h"

// The SDK's inline tOptex destructor, the body unsorted/tClientCharacter.cpp claims (0x004296c8).
// MATCH-ONLY: the SDK declares no throw(); the original sets no unwind state before the call.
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

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it; the original inlines it in 0x005f2139.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
    if( fNeedToLeave )
    {
        fOptex->Leave();
    }
}

// HYPOTHESIS: 0x00556ab0 is a destructor (it erases the object's nodes, frees them and zeroes the
// members) and 0x005f1f3c is the compiler-generated destructor of a class built on it. Neither
// class is named, so both are written as functions of the object pointer.
void __fastcall fn_00556ab0(void *object);

// FUNCTION: STARFLEETOP 0x005f1f3c
void __fastcall fn_005f1f3c(void *object)
{
	fn_00556ab0(object);
}

// MATCH-ONLY: the wrapper's Delete is claimed as a function of the object pointer (0x005f437f).
struct fn_005f437f_owner;
void __fastcall fn_005f437f(fn_005f437f_owner* owner);
template<> inline void tSingleAccessWrapper< fn_00556ab0_Member >::Delete() { fn_005f437f( (fn_005f437f_owner*) this ); }

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0042C000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer() { reinterpret_cast<tAccessPointer_0060422e*>( this )->Done(); }

// FUNCTION: STARFLEETOP 0x005f1f20
// FUNCTION: STARFLEETOP 0x005f1f46
tMetaClientShipPanel::~tMetaClientShipPanel()
{
    tOptex::tGuard guard( &field_b8 );

    if( field_158 )
    {
        delete field_158;
        field_158 = 0;
    }

    if( field_15c )
    {
        delete field_15c;
        field_15c = 0;
    }
}

// MATCH-ONLY: the cast names the folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x005f2068
bool tMetaClientShipPanel::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_slot7();
	{
		nDatabase::tID id = ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba();
		tNotifierAgent agent;
		agent.fn_005cc58a( *(const nSwitch::tUniqueName*)fn_slot8(), 5, id );
	}
	guard.Leave();
	return false;
}

// MATCH-ONLY: the three functions are claimed on a placeholder class with other argument types
// (unsorted/fn_005F2000.cpp); the original builds one callback type for all of them.
typedef void (tMetaClientShipPanel::*fn_005f2139_function)( nSwitch::tAsyncProcedure** );

// FUNCTION: STARFLEETOP 0x005f2139
void tMetaClientShipPanel::fn_slot4( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_0071b620( 2, new tMemberCallback< tMetaClientShipPanel, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_005f2139_function >( &fn_005f222a_owner::fn_005f222a ) ) );
	fn_0071b620( 4, new tMemberCallback< tMetaClientShipPanel, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_005f2139_function >( &fn_005f222a_owner::fn_005f228e ) ) );
	fn_0071b620( 5, new tMemberCallback< tMetaClientShipPanel, nSwitch::tAsyncProcedure** >( this, reinterpret_cast< fn_005f2139_function >( &fn_005f222a_owner::fn_005f22f2 ) ) );
	guard.Leave();
}

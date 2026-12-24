#include "unsorted/tMetaClientShipPanelCreator.h"
#include "unsorted/fn_005f222a_owner.h"
#include "Common/MemberCallback.h"
#include "Switch/AsyncProcedure.h"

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

// The members at +0xe0, +0x168, +0x17c and +0x1a4 are not destroyed yet (see the class).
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

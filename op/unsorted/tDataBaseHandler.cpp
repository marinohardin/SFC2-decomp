// Original file unknown. The class is known from RTTI.

#include "unsorted/tRelay.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabaseSingle.h"

// MATCH-ONLY: the original expands the scoped lock inline.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

#include "unsorted/tDataBaseHandler.h"
#include "Common/MemberCallback.h"

// The SDK constructor is inline in the relay units that instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}









#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00574538 _$E24
fn_004bd431_Object g_00574538_object;
// FUNCTION: STARFLEETOP 0x00574544
tDataBaseHandler::tDataBaseHandler()
{
	field_d0 = new nAsyncDatabaseProcedure::tAsyncDatabaseSingle;
}

// FUNCTION: STARFLEETOP 0x00574598
// FUNCTION: STARFLEETOP 0x005745b4
tDataBaseHandler::~tDataBaseHandler()
{
	if( field_d0 )
	{
		delete field_d0;
		field_d0 = 0;
	}
}

// MATCH-ONLY: the vftable at 0x007b2e94 identifies the common callback type.
// As in tMapRelayS::fn_slot4, each factory declares its concrete output type.
// Store the member address in the callback's common procedure slot.
// FUNCTION: STARFLEETOP 0x00574602
void tDataBaseHandler::fn_slot4( void )
{
	typedef tMemberCallback< tDataBaseHandler, nSwitch::tAsyncProcedure** > CallbackType;
	typedef CallbackType::iMemberFunction Factory;

	fn_0071b620( 0, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575066 ) ) );
	fn_0071b620( 2, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005750aa ) ) );
	fn_0071b620( 3, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005750ed ) ) );
	fn_0071b620( 4, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575130 ) ) );
	fn_0071b620( 5, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575173 ) ) );
	fn_0071b620( 6, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005751b6 ) ) );
	fn_0071b620( 7, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005751f9 ) ) );
	fn_0071b620( 8, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_0057523c ) ) );
	fn_0071b620( 9, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575282 ) ) );
	fn_0071b620( 10, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005752c5 ) ) );
	fn_0071b620( 11, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575308 ) ) );
	fn_0071b620( 12, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_0057534e ) ) );
	fn_0071b620( 13, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575394 ) ) );
	fn_0071b620( 14, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005753d7 ) ) );
	fn_0071b620( 15, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_0057541a ) ) );
	fn_0071b620( 16, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_0057545d ) ) );
	fn_0071b620( 17, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005754a0 ) ) );
	fn_0071b620( 18, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005754e3 ) ) );
	fn_0071b620( 19, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575526 ) ) );
	fn_0071b620( 20, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575569 ) ) );
	fn_0071b620( 21, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005755ac ) ) );
	fn_0071b620( 22, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005755ef ) ) );
	fn_0071b620( 23, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575632 ) ) );
	fn_0071b620( 24, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575675 ) ) );
	fn_0071b620( 25, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005756b8 ) ) );
	fn_0071b620( 26, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005756fb ) ) );
	fn_0071b620( 27, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_0057573e ) ) );
	fn_0071b620( 28, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575781 ) ) );
	fn_0071b620( 29, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005757c4 ) ) );
	fn_0071b620( 30, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575807 ) ) );
	fn_0071b620( 31, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_0057584a ) ) );
	fn_0071b620( 32, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_0057588d ) ) );
	fn_0071b620( 33, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005758d0 ) ) );
	fn_0071b620( 34, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575913 ) ) );
	fn_0071b620( 35, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575956 ) ) );
	fn_0071b620( 36, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575999 ) ) );
	fn_0071b620( 37, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005759dc ) ) );
	fn_0071b620( 38, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575a1f ) ) );
	fn_0071b620( 39, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575a62 ) ) );
	fn_0071b620( 40, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575aa5 ) ) );
	fn_0071b620( 41, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575ae8 ) ) );
	fn_0071b620( 42, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575b2b ) ) );
	fn_0071b620( 43, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575b6e ) ) );
	fn_0071b620( 44, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575bb1 ) ) );
	fn_0071b620( 45, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575bf4 ) ) );
	fn_0071b620( 46, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575c37 ) ) );
	fn_0071b620( 47, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575c7a ) ) );
	fn_0071b620( 48, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575cc0 ) ) );
	fn_0071b620( 49, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575d03 ) ) );
	fn_0071b620( 50, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575d46 ) ) );
	fn_0071b620( 51, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575d89 ) ) );
	fn_0071b620( 52, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575dcc ) ) );
	fn_0071b620( 53, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575e0f ) ) );
	fn_0071b620( 54, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575e52 ) ) );
	fn_0071b620( 55, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575e95 ) ) );
	fn_0071b620( 56, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575ed8 ) ) );
	fn_0071b620( 57, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575f1b ) ) );
	fn_0071b620( 58, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575f5e ) ) );
	fn_0071b620( 59, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575fa1 ) ) );
	fn_0071b620( 60, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575fe4 ) ) );
	fn_0071b620( 61, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00576027 ) ) );
	fn_0071b620( 62, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_0057606a ) ) );
	fn_0071b620( 63, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_005760ad ) ) );
	fn_0071b620( 64, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00574fdf ) ) );
	fn_0071b620( 65, new CallbackType( this, reinterpret_cast< Factory >( &tDataBaseHandler::fn_00575023 ) ) );
}

// FUNCTION: STARFLEETOP 0x00574f77
bool tDataBaseHandler::fn_00574f77()
{
	tOptex::tGuard guard( &field_b8 );
	fn_005d3c14();
	return false;
}

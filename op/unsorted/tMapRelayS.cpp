// Unit:      unsorted/tMapRelayS.cpp
// Functions: 0x005c0ba9 to 0x005c1185, 5 in op/UNITS.tsv

#include "unsorted/tMapRelayS.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tObject_005d27f1.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "Common/MemberCallback.h"

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it; the original inlines it in 0x005c0ce3.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005c0ba9
tMapRelayS::tMapRelayS() :
	m_d4( NULL ),
	field_d8( fn_005d27f1()->fn_005d2cad() )
{
	m_d4 = new tMapCtlrS( this );
}

// FUNCTION: STARFLEETOP 0x005c0c2e
// FUNCTION: STARFLEETOP 0x005c0c4a
tMapRelayS::~tMapRelayS()
{
	tOptex::tGuard guard( &field_b8 );
	if( m_d4 )
	{
		delete m_d4;
		m_d4 = NULL;
	}
}

typedef void (tMapRelayS::*fn_005c0ce3_function)( nSwitch::tAsyncProcedure** result );
typedef tMemberCallback< tMapRelayS, nSwitch::tAsyncProcedure** > fn_005c0ce3_callback;

// MATCH-ONLY: the casts give the factories, each claimed with the type of the object it builds,
// the base's argument type.
// FUNCTION: STARFLEETOP 0x005c0ce3
void tMapRelayS::fn_slot4( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_0071b620( 0, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c120e ) ) );
	fn_0071b620( 1, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c142b ) ) );
	fn_0071b620( 2, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c1255 ) ) );
	fn_0071b620( 3, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c1298 ) ) );
	fn_0071b620( 4, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c12db ) ) );
	fn_0071b620( 5, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c131e ) ) );
	fn_0071b620( 6, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c1361 ) ) );
	fn_0071b620( 7, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c13a2 ) ) );
	fn_0071b620( 8, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c13e8 ) ) );
	fn_0071b620( 9, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c1472 ) ) );
	fn_0071b620( 10, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c14b5 ) ) );
	fn_0071b620( 11, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c14f8 ) ) );
	fn_0071b620( 12, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c1531 ) ) );
	fn_0071b620( 13, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c1574 ) ) );
	fn_0071b620( 14, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c15ba ) ) );
	fn_0071b620( 15, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c15f3 ) ) );
	fn_0071b620( 16, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c1639 ) ) );
	fn_0071b620( 17, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c167f ) ) );
	fn_0071b620( 18, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c16c2 ) ) );
	fn_0071b620( 19, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c1705 ) ) );
	fn_0071b620( 20, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c1748 ) ) );
	fn_0071b620( 21, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c1781 ) ) );
	fn_0071b620( 22, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c17c7 ) ) );
	fn_0071b620( 23, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c180a ) ) );
	fn_0071b620( 24, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c11cb ) ) );
	fn_0071b620( 25, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c1851 ) ) );
	fn_0071b620( 26, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c1894 ) ) );
	fn_0071b620( 27, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c18d7 ) ) );
	fn_0071b620( 28, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c191b ) ) );
	fn_0071b620( 29, new fn_005c0ce3_callback( this, reinterpret_cast< fn_005c0ce3_function >( &tMapRelayS::fn_005c195f ) ) );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005c1185
bool tMapRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}

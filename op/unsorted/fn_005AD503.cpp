#include "Switch/AsyncProcedure.h"
#include "unsorted/tNotifierAgent.h"

#include "unsorted/fn_005b76c9_class.h"
// The class is in the header above; empty lines keep the line numbers.






// HYPOTHESIS: the relay the map initialize procedure is built with; only the virtuals the
// procedure calls, slots 8 and 9, are known. Its class name is not recovered.
class fn_005adca2_class
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual int32 vfunction8( int32 param_1 );
	// HYPOTHESIS: the address the census request goes to (0x005adb6d).
	virtual tSmartPtr<nSwitch::tAddress> vfunction9();
};

#include "unsorted/nAsyncMapProcedures__tInitialize.h"
// The class is in unsorted/nAsyncMapProcedures__tInitialize.h; empty lines keep the line numbers.











using namespace nAsyncMapProcedures;

#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/nStoredProcedureArguments__tAllMetaMapHexesRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0054b3b5_Vec.h"
#include "unsorted/fn_005b789c_owner.h"
#include "unsorted/fn_005b78b9_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest.h"
#include "unsorted/nStoredProcedureArguments__tTakeCensusRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdatePoliticalTensionMatrixRequest__tUpdatePoliticalTensionMatrixResponse.h"
#include "Common/Exceptions/BaseException.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tServCharacter.h"
#include "Common/Settings.h"
#include "unsorted/fn_005b776b_owner.h"
#include "unsorted/fn_005c42b0_Holder.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapMoveRequest.h"

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// These destructors are out of line (0x0053d691, 0x0053f4ea, 0x0045275f).
template<> std::vector< nDatabase::tID >::~vector();
template<> std::vector< tServCharacter >::~vector();
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >::~vector();
// So is this vector's copy constructor (0x00572ac3), which the matrix's implicit one calls.
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >::vector( const std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >& x );
// The resize is at the end of this unit.
template<> void std::vector< tMetaMapHex >::resize( size_type _N, const tMetaMapHex& _X );

// MATCH-ONLY: the vector's destructor is called by the name 0x0054b3b5 is claimed under, as in
// unsorted/fn_00565000.cpp.
template<> inline std::vector< tMetaMapHex >::~vector()
{
	( (fn_0054b3b5_Vec*)this )->fn_0054b3b5();
}

// FUNCTION: STARFLEETOP 0x005ad503
void nAsyncMapProcedures::tInitialize::fn_005ad503( int32 param_1, int32 param_2 )
{
	field_44->fn_005b75d2( param_1, param_2 );
	fn_00719200( 6 );
	nStoredProcedureArguments::tAllMetaMapHexesRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 6 ) );
	field_1c->fn_00714020( (nSwitch::tAddress*)field_4c.Get(), 0x27, &request );
}

// The callback for message 6, every hex of the map: hands them to the map controller in rows and
// asks the character relay for the characters.
// HYPOTHESIS: the original copies each hex once more after storing it and does not use the copy;
// what that copy was for is not recovered.
// MATCH-ONLY: the casts reach the map's width and height (0x005b789c, 0x005b78b9) and the
// procedure's address (0x00719490) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005ad580
void nAsyncMapProcedures::tInitialize::fn_005ad580( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tAllMetaMapHexesRequest::tResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	int width = ( (fn_005b789c_owner*)field_44 )->fn_005b789c();
	int height = ( (fn_005b78b9_owner*)field_44 )->fn_005b78b9();
	std::vector< tMetaMapHex > hexes;
	hexes.resize( width * height, tMetaMapHex( false ) );
	for( std::vector< tMetaMapHex >::iterator hex = response.m_0c.begin(); hex != response.m_0c.end(); ++hex )
	{
		int index = hex->fn_00539f50() * width + hex->fn_00539f04();
		hexes[index] = *hex;
		tMetaMapHex copy( hexes[index] );
	}
	field_44->fn_005b75fa( hexes );

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 7 ), false );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress(), 7, &request );
}

// The callback for message 7, the characters: hands each to the map controller and asks for the
// political tension matrix.
// MATCH-ONLY: the casts reach the response's characters (+0x10, 0x0058c2e1) and the procedure's
// address (0x00719490) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005ad744
void nAsyncMapProcedures::tInitialize::fn_005ad744( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	input >> response;

	fn_00719050();

	for( std::vector< tServCharacter >::iterator character = ( (std::vector< tServCharacter >&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).begin();
		character != ( (std::vector< tServCharacter >&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).end(); ++character )
	{
		field_44->fn_005b8a41( (fn_005430ad_owner&)*character, false );
	}

	nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 8 ) );
	field_1c->fn_00714020( field_4c.Get(), 0x2c, &request );
}

// The callback for message 8, the political tension matrix: gives it to the map controller. When it
// holds no vectors, sends the request 0x2d, whose answer is message 9; otherwise goes on.
// HYPOTHESIS: field_44 is the map controller, which 0x005b9980 is claimed on.
// MATCH-ONLY: the casts reach the response's matrix (+0x10, 0x0058c2e1) and the procedure's address
// (0x00719490) by the names the symbol table has; 0x005b9980 takes the matrix's address as a number.
// FUNCTION: STARFLEETOP 0x005ad831
void nAsyncMapProcedures::tInitialize::fn_005ad831( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest::tGetPoliticalTensionMatrixResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	tPoliticalTensionMatrix matrix;
	matrix = (const tPoliticalTensionMatrix&)( (tMetaClientMapQueue&)response ).fn_0058c2e1();
	if( matrix.field_0x48.size() == 0 )
	{
		fn_00719050();
		( (tMapCtlrS*)field_44 )->fn_005b9980( (unsigned long)&matrix );

		nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 9 ) );
		field_1c->fn_00714020( field_4c.Get(), 0x2d, &request );
	}
	else
	{
		( (tMapCtlrS*)field_44 )->fn_005b9980( (unsigned long)&matrix );
		fn_005adcf2();
		fn_005adb6d();
	}
}

// The callback for message 9, the answer to request 0x2d: gives the matrix to the map controller,
// has the controller work on it and sends the controller's matrix back as an update, whose answer
// is message 10.
// MATCH-ONLY: the casts are those of 0x005ad831 above.
// FUNCTION: STARFLEETOP 0x005ad971
void nAsyncMapProcedures::tInitialize::fn_005ad971( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest::tGetPoliticalTensionMatrixResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	( (tMapCtlrS*)field_44 )->fn_005b9980( (unsigned long)&( (tMetaClientMapQueue&)response ).fn_0058c2e1() );
	( (tMapCtlrS*)field_44 )->fn_005b9c7a();
	tPoliticalTensionMatrix matrix = ( (tMapCtlrS*)field_44 )->fn_005b9ec0();

	fn_00719050();

	nStoredProcedureArguments::tUpdatePoliticalTensionMatrixRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 10 ), matrix );
	field_1c->fn_00714020( field_4c.Get(), 0x2e, &request );
}

// The callback for message 10, the answer to the update: on success asks for the matrix again, as
// message 8; otherwise calls slot 2.
// MATCH-ONLY: the casts reach the response's result (0x006fd600) and the procedure's address
// (0x00719490) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005ada95
void nAsyncMapProcedures::tInitialize::fn_005ada95( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tUpdatePoliticalTensionMatrixRequest::tUpdatePoliticalTensionMatrixResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	if( (int32)( (nException::tBaseException&)response ).tBaseException::GetFile() == nSwitch::tResponse::kSuccess )
	{
		fn_00719360( 8 );
		nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 8 ) );
		field_1c->fn_00714020( field_4c.Get(), 0x2c, &request );
	}
	else
		vfunction3();
}

// Sends the census request, whose answer is message 11, to the address the relay gives.
// HYPOTHESIS: what the two values 100 mean is not recovered.
// MATCH-ONLY: the cast reaches the procedure's address (0x00719490) by the name the symbol table has.
// FUNCTION: STARFLEETOP 0x005adb6d
void nAsyncMapProcedures::tInitialize::fn_005adb6d()
{
	fn_00719360( 11 );
	nStoredProcedureArguments::tTakeCensusRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 11 ), 100, 100 );
	field_1c->fn_00714020( fpMyRelay->vfunction9().Get(), 0xf, &request );
}

// The callback for message 11, the answer to the census: calls slot 2, hands the controller the
// number its object at 0x005b776b holds, and asks for a move.
// HYPOTHESIS: the request is sent as the constructor leaves it.
// MATCH-ONLY: the casts reach the controller's object (0x005b776b) and its number (0x005c42b0) by
// the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005adbfe
void nAsyncMapProcedures::tInitialize::fn_005adbfe( const nDataStore::tBuffer* buffer )
{
	vfunction3();
	( (tMapCtlrS*)field_44 )->fn_005bb8c4( ( (fn_005c42b0_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c42b0() );
	( (tMapCtlrS*)field_44 )->fn_005bb9d5( ( (fn_005c42b0_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c42b0() );

	nStoredProcedureArguments::tMetaMapMoveRequest request;
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x31, &request );
}

// FUNCTION: STARFLEETOP 0x005adca2
void tInitialize::vfunction5()
{
	tNotifierAgent agent;
	agent.fn_005cc09f( fpMyRelay->vfunction8( 8 ) );
	field_44->fn_005b76c9();
}

// Sends the two messages the flags ask for to the map relay, then gives the controller the
// settings' news ranges.
// FUNCTION: STARFLEETOP 0x005adcf2
void nAsyncMapProcedures::tInitialize::fn_005adcf2()
{
	if( field_1c8 )
		field_1c->fn_00714000( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0x18, NULL );
	if( field_1c9 )
		field_1c->fn_00714000( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0x1d, NULL );

	( (tMapCtlrS*)field_44 )->fn_005b9610();

	float low;
	float high;
	fn_005d481f()->GetValue( "MetaMap/Politics/LowNewsRangeUpTo", &low );
	fn_005d481f()->GetValue( "MetaMap/Politics/HighNewsRangeNotBelow", &high );
	( (tMapCtlrS*)field_44 )->fn_005ba77c( low, high );
	( (tMapCtlrS*)field_44 )->fn_005ba598();
}

#include <vector>
#include "unsorted/tMetaMapHex.h"

// The library's insert (0x0054afd5) and range erase (0x0054af72) for the vector of map hexes,
// whose elements are 0xd0 bytes; the resize below calls them.
template<> void std::vector<tMetaMapHex>::insert( tMetaMapHex* _P, unsigned int _M, const tMetaMapHex& _X );
template<> tMetaMapHex* std::vector<tMetaMapHex>::erase( tMetaMapHex* _F, tMetaMapHex* _L );
// MATCH-ONLY: as in unsorted/fn_0054AD3E.cpp, so that VC6's copy of insert here is the claimed one.
void fn_0054b24c( tMetaMapHex* _P, const tMetaMapHex& _V );
namespace std { template<> inline void _Construct( tMetaMapHex* _P, const tMetaMapHex& _V ) { fn_0054b24c( _P, _V ); } }

// The library's vector::resize for the same vector.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005ade53
template<> void std::vector<tMetaMapHex>::resize( size_type _N, const tMetaMapHex& _X )
{
	if (size() < _N)
		insert( end(), _N - size(), _X );
	else if (_N < size())
		erase( begin() + _N, end() );
}

// MATCH-ONLY: never called; makes VC6 emit the resize above out of line.
void fn_005ade53_use( std::vector<tMetaMapHex> * hexes, const tMetaMapHex& value )
{
	hexes->resize( 0, value );
}

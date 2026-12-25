#define DATASTORE_OUT_OF_LINE_GET	// MATCH-ONLY: the original calls the out-of-line copy of tInput::Get (0x0042a309)
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tAddressMgr.h"

// MATCH-ONLY: the original's smart pointer default constructors are inline (SmartPtr.h only
// declares them).
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

// MATCH-ONLY: the original's smart pointer member access is inline as well.
template< typename tnPtr >
inline tnPtr* tSmartPtr<tnPtr>::operator->() const
{
	return fObject;
}

#include "unsorted/nStoredProcedureArguments__tPushMatchedMission.h"
// The class is in unsorted/nStoredProcedureArguments__tPushMatchedMission.h; empty lines keep the line numbers.

// MATCH-ONLY: the original's smart pointer copy constructor is inline as well.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}















namespace nStoredProcedureArguments
{
// FUNCTION: STARFLEETOP 0x00551189
nStoredProcedureArguments::tPushMatchedMission::tResponse::tResponse() :
	tStreamable( 0 )
{
}

// FUNCTION: STARFLEETOP 0x005511ca
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member; tResponse declares no destructor, so the compiler's own
// (0x005511e6, which has no source line either) is called, then the object is deleted when
// bit 0 of the flag is set.
tPushMatchedMission::tResponse* nStoredProcedureArguments::tPushMatchedMission::tResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tResponse::~tResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x005511e6 ??1tResponse@tPushMatchedMission@nStoredProcedureArguments@@UAE@XZ

// HYPOTHESIS: the third argument's type; the body does not read it.
// FUNCTION: STARFLEETOP 0x00551231
nStoredProcedureArguments::tPushMatchedMission::tResponse::tResponse( tSmartPtr<tObject_005d3679> address, int32 a2, int32 a3, bool a4, nDatabase::tID id ) :
	tStreamable( 0 ),
	m_0c( a4 ),
	m_10( address ),
	m_14( a2 ),
	m_18( id )
{
}

// FUNCTION: STARFLEETOP 0x005512c0
void nStoredProcedureArguments::tPushMatchedMission::tResponse::StreamOut( nDataStore::tOutput& output ) const
{
	if( m_10 && m_10->fn_00717a90() )
	{
		output << m_0c << m_14 << *m_10 << m_18;
	}
}

// FUNCTION: STARFLEETOP 0x0055131a
void nStoredProcedureArguments::tPushMatchedMission::tResponse::StreamIn( nDataStore::tInput& input )
{
	nSwitch::tAddress* address = new nSwitch::tAddress;
	m_0c = input.Get() != 0;
	input >> m_14 >> *address >> m_18;
	m_10 = address;
	m_10->fn_00717a90();
}

};

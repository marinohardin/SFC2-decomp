#define DATASTORE_INLINE_NUMBER_WRITE	// MATCH-ONLY: StreamOut inlines the int32 write
#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#define EXCEPTION_OUT_OF_LINE_BOUNDS_DTOR	// MATCH-ONLY: the destructor in the throw tables is 0x005b3315
#define DATASTORE_BUFFER_FILE "..\\Common\\DataStore\\DataStoreBuffer.cpp"	// MATCH-ONLY: StreamIn's inlined reads throw with the original's file and lines
#define VECTOR_BYTE_INLINE_RANGE_INSERT	// MATCH-ONLY: StreamOut expands the library's range insert
#include "unsorted/fn_00428430_vector.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tResponse.h"
#include "Switch/Switch.h"

// MATCH-ONLY: defined here because SmartPtr.h only declares it; the original inlines it.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}

// FUNCTION: STARFLEETOP 0x00716320
nSwitch::tRequestWithResponse::tRequestWithResponse()
	: field_0c( false ), field_10( NULL ), field_14( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00716370
nSwitch::tRequestWithResponse::tRequestWithResponse( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: field_0c( true ), field_10( NULL )
{
	fn_00716800( replyAddress, param_2 );
}

// The deleting destructor at 0x0059f77e lies in the game's address range and differs from this
// unit's copy in how it drops the argument of operator delete: it looks like a copy that a
// game unit emitted under the game's compile profile.
// FUNCTION: STARFLEETOP 0x0059f77e
// FUNCTION: STARFLEETOP 0x00716400
nSwitch::tRequestWithResponse::~tRequestWithResponse()
{
}

// MATCH-ONLY: the SDK's smart pointer assignments, defined here because SmartPtr.h only
// declares them; the original inlines them.
template< typename tnPtr >
inline tnPtr* tConstSmartPtr<tnPtr>::operator=( const tnPtr* pPtrCopy )
{
	if( fObject != pPtrCopy )
	{
		if( fObject != NULL )
		{
			fObject->Release();
		}

		if( pPtrCopy )
		{
			fObject = const_cast<tnPtr*>( pPtrCopy );
			fObject->AddRef();
		}
		else
		{
			fObject = NULL;
		}
	}

	return fObject;
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>& tSmartPtr<tnPtr>::operator=( const tSmartPtr<tnPtr>& copy )
{
	tConstSmartPtr<tnPtr>::operator=( copy.Get() );
	return *this;
}

template< typename tnPtr >
inline tnPtr* tSmartPtr<tnPtr>::operator=( tnPtr* pPtr )
{
	return tConstSmartPtr<tnPtr>::operator=( pPtr );
}

// MATCH-ONLY: the smart pointer's test and member access, inline in the original as well.
template< typename tnPtr >
inline bool tConstSmartPtr<tnPtr>::IsValid() const
{
	return fObject != NULL;
}

template< typename tnPtr >
inline tnPtr* tSmartPtr<tnPtr>::operator->() const
{
	return fObject;
}

// MATCH-ONLY: the SDK's inline read; DataStoreInput.h only declares it.
inline nDataStore::tInput& nDataStore::tInput::operator>>( int32s& value )
{
	Read( (byte*)&value, sizeof( value ) );

	return *this;
}

// MATCH-ONLY: leaves no code. Its call below takes a share of VC6's inline budget, so that both
// std::copy calls of the range insert stay calls, as in the original; what used that budget there
// is not recovered.
inline int fn_00716460_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// FUNCTION: STARFLEETOP 0x00716460
void nSwitch::tRequestWithResponse::StreamOut( nDataStore::tOutput& output ) const
{
	fn_00716460_budget( (const int*)this );
	if( !field_0c || ( field_10.IsValid() && field_10->fn_00717a90() ) )
	{
		output << field_0c;

		if( field_0c )
		{
			output << *field_10 << field_14;
		}
	}
}

// FUNCTION: STARFLEETOP 0x00716660
void nSwitch::tRequestWithResponse::vfunction3( nDataStore::tInput& input )
{
	input >> field_0c;

	if( field_0c )
	{
		nSwitch::tAddress* address = new nSwitch::tAddress;
		input >> *address >> field_14;
		field_10 = address;
	}

	if( field_0c )
	{
		field_10->fn_00717a90();
	}
}

// FUNCTION: STARFLEETOP 0x00716800
void nSwitch::tRequestWithResponse::fn_00716800( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
{
	field_0c = true;
	if( replyAddress )
	{
		field_10 = replyAddress;
	}
	field_14 = param_2;
}

// FUNCTION: STARFLEETOP 0x00716880
void nSwitch::tRequestWithResponse::vfunction6( nSwitch::tResponse& response )
{
	if( field_0c )
	{
		tSwitch::fn_00713b20()->fn_00714020( field_10, field_14, &response );
	}
}

// FUNCTION: STARFLEETOP 0x007168b0
void nSwitch::tRequestWithResponse::vfunction5( nSwitch::tResponse& response )
{
	if( field_0c )
	{
		tSwitch::fn_00713b20()->fn_00714000( field_10, field_14, &response );
	}
}

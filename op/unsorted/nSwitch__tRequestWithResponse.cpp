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

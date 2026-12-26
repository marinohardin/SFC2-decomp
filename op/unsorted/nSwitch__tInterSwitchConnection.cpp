// Unit:      unsorted/nSwitch__tInterSwitchConnection.cpp

#define SWITCH_CONNECTION_MEMBERS	// MATCH-ONLY: the members of tInterSwitchConnection instead of padding

#include "Common/DataStore/DataStoreBuffer.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "Switch/SwitchDirectory.h"

// Defined in unsorted/fn_0053B000.cpp.
template<> void std::vector< unsigned char >::reserve( size_type _N );

// MATCH-ONLY: the SDK's inline members of the buffer and its writer, which their headers only
// declare; the constructor 0x0071d960 expands them.
inline nDataStore::tBuffer::tBuffer( iBufferSize initSize )
{
	fBuffer.reserve( initSize );
}

inline nDataStore::tBuffer::~tBuffer()
{
}

// MATCH-ONLY: one more inline level around the buffer's allocation, for 0x0071d960: the original
// expands the constructor of its two tBuffer members and calls the one of the writer's buffer
// (0x0053b216), and the compiler makes that choice by how deep the call is nested.
// HYPOTHESIS: where the original has the extra level is not recovered.
inline nDataStore::tBuffer* fn_0071d960_newBuffer( int32u initSize )
{
	return new nDataStore::tBuffer( initSize );
}

inline nDataStore::tOutput::tOutput( int32u initSize )
	: fOutputFlags( fDefaultOutputFlags ), fCleanUpBuffer( true )
{
	fBuffer = fn_0071d960_newBuffer( initSize );
	if( !fBuffer )
	{
		nException::tValidationFailed failed( "fBuffer", "..\\Common\\DataStore\\DataStoreOutput.cpp", 33 );
		failed.ReportException();
	}
}

inline nDataStore::tBuffer* nDataStore::tOutput::Close( bool cleanUpBuffer )
{
	tBuffer* result = 0;
	if( fBuffer )
	{
		if( cleanUpBuffer )
			delete fBuffer;
		else
			result = fBuffer;
		fBuffer = 0;
	}
	return result;
}

inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

inline const nDataStore::tBuffer* nDataStore::tOutput::GetBuffer() const
{
	return fBuffer;
}

// MATCH-ONLY: the SDK's smart pointer default constructors, which SmartPtr.h only declares.
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

// MATCH-ONLY: the SDK's smart pointer assignment, which SmartPtr.h only declares; the original
// inlines it.
inline tSmartPtr<nSwitch::tSwitchDirectory>& tSmartPtr<nSwitch::tSwitchDirectory>::operator=( const tSmartPtr<nSwitch::tSwitchDirectory>& copy )
{
	nSwitch::tSwitchDirectory* pPtr = copy.fObject;
	if( fObject != pPtr )
	{
		if( fObject )
		{
			fObject->Release();
		}
		if( pPtr )
		{
			fObject = pPtr;
			pPtr->AddRef();
		}
		else
		{
			fObject = 0;
		}
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x0071d960
nSwitch::tInterSwitchConnection::tInterSwitchConnection() :
	field_0c( -2 ),
	field_2c( 4 )
{
	nDataStore::tOutput output;
	output << field_30;
	field_24 = (int8u)output.GetBuffer()->Size();
	fn_0071e2d0();
}

// FUNCTION: STARFLEETOP 0x0071dd50
void nSwitch::tInterSwitchConnection::vfunction2( tSmartPtr< tSwitchDirectory > directory, long switchID )
{
	field_08 = directory;
	field_0c = switchID;
}

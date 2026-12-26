// Unit:      unsorted/nSwitch__tInterSwitchConnection.cpp

#define SWITCH_CONNECTION_MEMBERS	// MATCH-ONLY: the members of tInterSwitchConnection instead of padding
#define DATASTORE_INLINE_NUMBER_WRITE	// MATCH-ONLY: 0x0071ddd0 inlines the int32u writes
#define DATASTORE_BUFFER_FILE "..\\Common\\DataStore\\DataStoreBuffer.cpp"	// MATCH-ONLY: the inlined read throws with the original's file and line

#include "Common/DataStore/DataStoreBuffer.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Switch/SwitchDirectory.h"
#include "unsorted/fn_0053f5ad_owner.h"
#include "unsorted/sfcstreams.h"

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

// The library's vector<unsigned char>::clear, which the buffer's Clear expands. MATCH-ONLY:
// specialized because the range erase it calls is claimed on fn_0053f5ad_owner (0x0053f5ad).
template<> inline void std::vector< int8u >::clear()
{
	( (fn_0053f5ad_owner*)this )->fn_0053f5ad( (char*)begin(), (char*)end() );
}

inline void nDataStore::tBuffer::Clear()
{
	fBuffer.clear();
}

// MATCH-ONLY: the buffer's first byte. The SDK's buffer converts itself to const byte*, which its
// header here does not declare.
inline const byte* fn_0071ddd0_bytes( const nDataStore::tBuffer& buffer )
{
	return ( (const std::vector< byte >*)( (const char*)&buffer + 0x08 ) )->begin();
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

inline nDataStore::tOutput::tOutput( tBuffer* buffer )
	: fOutputFlags( fDefaultOutputFlags ), fCleanUpBuffer( false ), fBuffer( buffer )
{
	if( !fBuffer )
	{
		nException::tValidationFailed failed( "fBuffer", "..\\Common\\DataStore\\DataStoreOutput.cpp", 41 );
		failed.ReportException();
	}
}

inline nDataStore::tOutput& nDataStore::tOutput::operator<<( const tBuffer& buffer )
{
	int32u size = buffer.Size();
	Write( (const byte*)&size, sizeof( size ) );

	for( iPos i = 0; i < size; i++ )
	{
		Put( buffer.Get( i ) );
	}

	return *this;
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

// MATCH-ONLY: the SDK's smart pointer constructor and pointer assignment, which SmartPtr.h only
// declares; vfunction12 and vfunction10 inline them.
inline tSmartPtr<nSwitch::tInterSwitchConnection>::tSmartPtr( nSwitch::tInterSwitchConnection* pObject ) :
	tConstSmartPtr<nSwitch::tInterSwitchConnection>( pObject )
{
}

inline nSwitch::tSwitchDirectory* tSmartPtr<nSwitch::tSwitchDirectory>::operator=( nSwitch::tSwitchDirectory* pPtr )
{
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
			return fObject;
		}
		fObject = 0;
	}
	return fObject;
}

// The SDK's inline members of tOptex and its guard, as in unsorted/fn_0071B690.cpp; Optex.h only
// declares them. The destructor 0x0071db50 expands ~tOptex; Enter, Leave and the _Destroy of the
// buffers' vectors stay calls there because the compiler stops expanding, which needs the bodies of
// Enter, TryEnter and Leave in view.
inline tOptex::~tOptex()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}

		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}

		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

namespace OSSPECIFIC
{
	extern LONG (*OS_InterlockedCompareExchange)( LPLONG Destination, LONG Exchange, LONG Comperand );
}

inline bool tOptex::TryEnter()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return false;
	}

	if( fUseCriticalSections )
	{
		return false;
	}

	int32u threadId = ::GetCurrentThreadId();

	bool thisThreadOwnsTheOptex = false;
	int32u spinCount = fpSharedInfo->fSpinCount;

	do
	{
		thisThreadOwnsTheOptex = ( 0 == ( *( OSSPECIFIC::OS_InterlockedCompareExchange ) )( &fpSharedInfo->fLockCount, 1, 0 ) );

		if( thisThreadOwnsTheOptex )
		{
			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
		else
		{
			if( fpSharedInfo->fThreadId == threadId )
			{
				::InterlockedIncrement( &fpSharedInfo->fLockCount );
				fpSharedInfo->fRecurseCount++;
				thisThreadOwnsTheOptex = TRUE;
			}
		}
	} while( !thisThreadOwnsTheOptex && ( spinCount-- > 0 ) );

	return( thisThreadOwnsTheOptex );
}

inline void tOptex::Wait()
{
	::WaitForSingleObject( fEvent, INFINITE );
}

inline void tOptex::Enter()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return;
	}

	if( fUseCriticalSections )
	{
		::EnterCriticalSection( &( fpSharedInfo->fCriticalSection ) );
		return;
	}

	if( TryEnter() )
	{
		return;
	}

	int32u threadId = ::GetCurrentThreadId();

	if( ::InterlockedIncrement( &fpSharedInfo->fLockCount ) == 1 )
	{
		fpSharedInfo->fThreadId = threadId;
		fpSharedInfo->fRecurseCount = 1;
	}
	else
	{
		if( fpSharedInfo->fThreadId == threadId )
		{
			fpSharedInfo->fRecurseCount++;
		}
		else
		{
			Wait();

			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
	}
}

inline void tOptex::Leave()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else
		{
			--fpSharedInfo->fRecurseCount;
			if( fpSharedInfo->fRecurseCount > 0 )
			{
				::InterlockedDecrement( &fpSharedInfo->fLockCount );
			}
			else
			{
				fpSharedInfo->fThreadId = 0;
				if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
				{
					::SetEvent( fEvent );
				}
			}
		}
	}
}

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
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

// HYPOTHESIS: every byte agrees; the differences are the names of two callees. 0x00702d80 is claimed
// as ~tRefCount (unsorted/tRefCount.cpp), which the library matches name as another class's
// destructor. 0x006dfe40 is the empty _Destroy that the vectors of plain values share; the buffers
// call it for unsigned char, and the symbol table names it for other element types only.
// FUNCTION: STARFLEETOP 0x0071db50
nSwitch::tInterSwitchConnection::~tInterSwitchConnection()
{
	// Taking both locks waits for any thread that still holds one of them.
	tOptex::tGuard guard( &field_a4 );
	tOptex::tGuard guard2( &field_10 );
}

// FUNCTION: STARFLEETOP 0x0071dd50
void nSwitch::tInterSwitchConnection::vfunction2( tSmartPtr< tSwitchDirectory > directory, long switchID )
{
	field_08 = directory;
	field_0c = switchID;
}

// FUNCTION: STARFLEETOP 0x0071ddd0
void nSwitch::tInterSwitchConnection::vfunction8( const tAddress& address, int32 param_2, const nDataStore::tBuffer* buffer )
{
	tOptex::tGuard guard( &field_a4 );

	field_b8.Clear();

	nDataStore::tOutput output( &field_b8 );
	tInterSwitchHeader header( address, param_2 );
	output << header;
	if( buffer )
	{
		output << *buffer;
	}
	else
	{
		output << (int32u)0;
	}

	vfunction14( field_b8.Size(), fn_0071ddd0_bytes( field_b8 ) );
}

// FUNCTION: STARFLEETOP 0x0071e060
void nSwitch::tInterSwitchConnection::vfunction10()
{
	if( field_0c != -2 && field_08 )
	{
		field_08.Get()->fn_0071fa30( field_0c );
		field_08 = (tSwitchDirectory*)0;
	}
}

// FUNCTION: STARFLEETOP 0x0071e090
void nSwitch::tInterSwitchConnection::vfunction11( int32u size, const byte* data )
{
	tOptex::tGuard guard( &field_10 );

	if( !field_08 )
	{
		return;
	}

	while( size > 0 )
	{
		int32u used = fn_0071e510( size, data );
		size -= used;
		data += used;
	}
}

// FUNCTION: STARFLEETOP 0x0071e220
void nSwitch::tInterSwitchConnection::vfunction12()
{
	// MATCH-ONLY: the smart pointer's access is folded with tSFCStream::mGetVersionNumber
	// (0x006d2800), the name the linked program's call has.
	nLog::report( nLog::info << "Connection assigned to switch ID: "
		<< ( (tSwitchDirectory*)( (tSFCStream*)&field_08 )->mGetVersionNumber() )->fn_0071f640( this ) );
}

// FUNCTION: STARFLEETOP 0x0071e2a0
int32 nSwitch::tInterSwitchConnection::vfunction13()
{
	return field_88 - field_8c.Size();
}

// The SDK's inline members of the buffer's reader, which DataStoreInput.h only declares.
inline nDataStore::tInput::tInput( const tBuffer* buffer )
	: fInputFlags( fDefaultInputFlags ), fCleanUpBuffer( false ), fGetPos( 0 ), fBuffer( buffer )
{
	if( !fBuffer )
	{
		nException::tValidationFailed failed( "fBuffer", "..\\Common\\DataStore\\DataStoreInput.cpp", 43 );
		failed.ReportException();
	}
}

inline nDataStore::tBuffer* nDataStore::tInput::Close( bool cleanUpBuffer )
{
	tBuffer* result = 0;
	if( fBuffer )
	{
		if( cleanUpBuffer )
			delete const_cast<tBuffer*>( fBuffer );
		else
			result = const_cast<tBuffer*>( fBuffer );
		fBuffer = 0;
	}
	return result;
}

// MATCH-ONLY: the library's clear of the buffer's byte vector, with its range erase expanded, as
// 0x0071e2d0 has it (tBuffer::Clear above calls the erase out of line). The linker shares one empty
// _Destroy (0x006dfe40) between the vectors of plain values, and the symbol table names it for
// unsigned short, hence the base class.
class fn_0071e2d0_vector : public std::vector< int16u >
{
public:
	void fn_0071e2d0_clear()
	{
		int16u* last = (int16u*)std::copy( (const byte*)end(), (const byte*)end(), (byte*)begin() );
		_Destroy( last, end() );
		_Last = last;
	}
};

// MATCH-ONLY: leaves no code. Its call below takes a share of VC6's inline budget, so that std::copy
// and _Destroy stay calls in the last of the three clears, as in the original; what used that budget
// there is not recovered.
inline int fn_0071e2d0_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

inline void fn_0071e2d0_clearBuffer( nDataStore::tBuffer& buffer )
{
	( (fn_0071e2d0_vector*)( (char*)&buffer + 0x08 ) )->fn_0071e2d0_clear();
}

// Moves on to the next state and sets how many bytes it waits for: the header's size, the header,
// the packet's size, the packet.
// FUNCTION: STARFLEETOP 0x0071e2d0
void nSwitch::tInterSwitchConnection::fn_0071e2d0()
{
	if( ++field_2c >= 4 )
	{
		field_2c = 0;
	}

	switch( field_2c )
	{
	case 0:
		field_88 = field_24;
		fn_0071e2d0_clearBuffer( field_8c );
		break;

	case 1:
		{
			nDataStore::tInput input( &field_8c );
			input >> field_30;
			fn_0071e2d0_clearBuffer( field_8c );
			field_88 = sizeof( field_28 );
		}
		break;

	case 2:
		{
			nDataStore::tInput input( &field_8c );
			input >> field_28;
			fn_0071e2d0_clearBuffer( field_8c );
			field_88 = field_28;
		}
		break;

	case 3:
		vfunction16();
		break;
	}

	if( field_88 > 256000 )
	{
		nLog::warning << "Recv large packet, size = " << field_88 << nLog::report;
	}
	fn_0071e2d0_budget( (const int*)this );
}

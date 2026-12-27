#include "Common/Callback.h"
#include "Common/Exceptions/Validate.h"
#include "Common/SmartPtr.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Thread/Thread.h"

#include <list>
#include <vector>

#include "Switch/SwitchDirectory.h"
// The classes are in Switch/SwitchDirectory.h; empty lines keep the line numbers.
#include "unsorted/nSwitch__tInvalidSwitchID.h"
#include "unsorted/fn_0042a0e4_guard.h"
#include "unsorted/tJobManager.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"

// MATCH-ONLY: the pipe list's Lock is a body the linker shares; the symbol table names it for the
// job manager's list, so 0x0071f1d0 uses the pointer under that type.
typedef std::list< tJobManager::tJob > fn_0071bcf0_list;
typedef tSingleAccessWrapper< fn_0071bcf0_list > fn_0071bcf0_wrapper;

template< typename tPtrType >
inline void tSingleAccessWrapper<tPtrType>::Done() const
{
	fPointerOptex.Leave();
}

template<> inline fn_0071bcf0_list* tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::operator->()
{
	tOptex::tGuard guard( &fAccess );
	return fPointer;
}

// MATCH-ONLY: tOptex::tGuard with its destructor in view. The original expands that destructor in
// Done only and calls it (0x00429a18) everywhere else in 0x0071f1d0 and 0x0071f3b0.
class fn_0071f1d0_guard
{
public:
	fn_0071f1d0_guard( tOptex* optex ) : fOptex( optex ) { fNeedToLeave = true; fOptex->Enter(); }
	~fn_0071f1d0_guard() { if( fNeedToLeave ) fOptex->Leave(); }

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

template<> inline void tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::Done()
{
	fn_0071f1d0_guard guard( &fAccess );
	if( fPointer != NULL )
	{
		fPointerGuard->Done();
		fPointer = NULL;
	}
}

// MATCH-ONLY: the destructor's own copy of Done, whose guard's constructor (0x0042a0e4) is a call.
template<> inline tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::~tAccessPointer()
{
	fn_0042a0e4_guard guard( &fAccess );
	if( fPointer != NULL )
	{
		fPointerGuard->Done();
		fPointer = NULL;
	}
}

// MATCH-ONLY: the scalar's assignment with its SetVal (0x00722760) kept a call, which VC6 would
// expand here.
class fn_00722760_scalar : public tInterlockedScalar< nSwitch::tSwitchDirectory::eShutdownMode >
{
public:
	void fn_00722760( const nSwitch::tSwitchDirectory::eShutdownMode& newValue );
	void Set( nSwitch::tSwitchDirectory::eShutdownMode value )
	{
		tResourceGuard::tGuard guard( fResourceGuard );
		fn_00722760( value );
	}
	// MATCH-ONLY: the scalar's conversion to its value, a call (0x007226f0) in 0x0071f3b0.
	nSwitch::tSwitchDirectory::eShutdownMode fn_007226f0() const;
	// MATCH-ONLY: the scalar's postfix step with the same SetVal, for 0x0071f640.
	__forceinline long Step()
	{
		tResourceGuard::tGuard guard( fResourceGuard );
		long prevValue = GetVal();
		fn_00722760( (nSwitch::tSwitchDirectory::eShutdownMode)( prevValue + 1 ) );
		return prevValue;
	}
};
namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x0071f160
bool nSwitch::tSwitchDirectory::fn_0071f160()
{
	if( fCentralSwitch )
		return true;

	// The reconstructed SmartPtr header defines Get but only declares IsValid.
	if( !fpDefaultPipe.Get() )
	{
		nException::tValidationFailed failed( "fpDefaultPipe.IsValid()", __FILE__, 99 );
		failed.ReportException();
	}
	return fpDefaultPipe.Get()->vfunction3();
}

// HYPOTHESIS: every byte agrees; the difference is the name of the guard's destructor (0x00429a18),
// which a fuzzy library match in the harness's evidence gives to another class.
// FUNCTION: STARFLEETOP 0x0071f1d0
void nSwitch::tSwitchDirectory::fn_0071f1d0()
{
	( (fn_00722760_scalar&)fShutdownMode ).Set( kShutingDown );
	if( fCentralSwitch )
	{
		fn_0071bcf0_wrapper::iPtr pipes = ( (fn_0071bcf0_wrapper&)field_58 ).Lock();
		for( PipeList::iterator it = ( (PipeList*)pipes.operator->() )->begin(); it != ( (PipeList*)pipes.operator->() )->end(); ++it )
		{
			if( it->Get() )
				it->Get()->vfunction4();
		}
		pipes.Done();
	}
	if( fpDefaultPipe.Get() )
		fpDefaultPipe.Get()->vfunction4();
}

// HYPOTHESIS: every byte agrees; the difference is the guard destructor's name, as in 0x0071f1d0.
// FUNCTION: STARFLEETOP 0x0071f3b0
bool nSwitch::tSwitchDirectory::fn_0071f3b0()
{
	if( ( (const fn_00722760_scalar&)fShutdownMode ).fn_007226f0() == kShutdownComplete )
		return true;

	if( ( (const fn_00722760_scalar&)fShutdownMode ).fn_007226f0() != kShutingDown )
	{
		nException::tValidationFailed failed( "fShutdownMode == kShutingDown", __FILE__, 140 );
		failed.ReportException();
	}

	bool done = true;
	if( fCentralSwitch )
	{
		fn_0071bcf0_wrapper::iPtr pipes = ( (fn_0071bcf0_wrapper&)field_58 ).Lock();
		for( PipeList::iterator it = ( (PipeList*)pipes.operator->() )->begin(); done && it != ( (PipeList*)pipes.operator->() )->end(); ++it )
		{
			if( it->Get() )
				done = it->Get()->vfunction5();
		}
		pipes.Done();
	}
	if( done )
	{
		if( fpDefaultPipe.Get() )
			done = fpDefaultPipe.Get()->vfunction5();
	}
	if( done )
	{
		if( field_10 > 0 )
			done = false;
		else
			fShutdownMode = kShutdownComplete;
	}
	return done;
}

// FUNCTION: STARFLEETOP 0x0071f630
void nSwitch::tSwitchDirectory::fn_0071f630( long value )
{
	field_30 = value;
}

}

// What 0x0071f640 needs; the functions above do not see it.
#include "Common/DataStore/DataStoreOutput.h"
#include "Switch/ObjectDirectory.h"
#include "unsorted/fn_00720d50_vector.h"
#include "unsorted/fn_0071eb90_connection.h"
#include "unsorted/fn_00727690_objm30.h"
#include "unsorted/nSwitch__tAssignCentralDirectoryID.h"
#include "unsorted/nSwitch__tAssignSwitchID.h"
#include "unsorted/sfcstreams.h"
#include "unsorted/tLanguageTag.h"

// MATCH-ONLY: declared only, so that the shared constructor (0x007227b0) stays a call.
template<> tConstSmartPtr<tLanguageTag>::tConstSmartPtr( const tLanguageTag* pObject );
template<> tConstSmartPtr<tLanguageTag>::~tConstSmartPtr();

// The SDK defines these members of the writer inline; 0x0071f640 expands them.
inline nDataStore::tOutput::tOutput( int32u initSize )
	: fOutputFlags( fDefaultOutputFlags ), fCleanUpBuffer( true )
{
	fBuffer = new tBuffer( initSize );
	// The inlined SDK assertion retains DataStoreOutput.cpp as its source.
	if( !fBuffer )
	{
		nException::tValidationFailed failed( "fBuffer", "..\\Common\\DataStore\\DataStoreOutput.cpp", 33 );
		failed.ReportException();
	}
}

inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

inline const nDataStore::tBuffer* nDataStore::tOutput::GetBuffer() const
{
	return fBuffer;
}

// MATCH-ONLY: the pipe list's access pointer as 0x0071f640 has it: every guard's constructor and
// destructor is a call, and the pointer's destructor calls the shared Done (0x0072cae0). Without
// __forceinline here and on Step, VC6 leaves the address's smart pointer destructor a call.
class fn_0071f640_pointer
{
public:
	fn_0071f640_pointer( fn_0071f640_pointer* )
	{
	}
	__forceinline ~fn_0071f640_pointer()
	{
		// By its address, so that the specialization above is not expanded.
		void (fn_0071bcf0_wrapper::iPtr::*done)() = &fn_0071bcf0_wrapper::iPtr::Done;
		( ( (fn_0071bcf0_wrapper::iPtr*)this )->*done )();
	}
	__forceinline fn_00720d50_vector* operator->()
	{
		fn_0042a0e4_guard guard( (tOptex*)&fAccess );
		return fPointer;
	}
	__forceinline void Done()
	{
		fn_0042a0e4_guard guard( (tOptex*)&fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fPointerOptex.Leave();
			fPointer = NULL;
		}
	}

private:
	struct tAccess
	{
		int32u	fOptex[ sizeof( tOptex ) / 4 ];
		~tAccess()
		{
			( (tOptex*)this )->tOptex::~tOptex();
		}
	};
	struct tWrapper
	{
		fn_00720d50_vector*	fpPointer;
		mutable tOptex		fPointerOptex;
	};

	tAccess				fAccess;
	fn_00720d50_vector*	fPointer;
	const tWrapper*		fPointerGuard;
};

namespace nSwitch
{

// Adds a connection to the list, gives it the next switch ID and tells it that ID and the address
// of the central directory. The casts name the callees by the classes that claim them.
// FUNCTION: STARFLEETOP 0x0071f640
long nSwitch::tSwitchDirectory::fn_0071f640( tSmartPtr< tInterSwitchConnection > connection )
{
	tAddress address( -1, 0, false );

	// MATCH-ONLY: Lock returns its pointer through a hidden argument; written out here, it can build
	// the pointer class above in place.
	typedef fn_0071f640_pointer* (fn_0071bcf0_wrapper::*iPipesLock)( fn_0071f640_pointer* );
	fn_0071bcf0_wrapper::iPtr (fn_0071bcf0_wrapper::*lock)() = &fn_0071bcf0_wrapper::Lock;
	fn_0071f640_pointer pipes = ( ( (fn_0071bcf0_wrapper&)field_58 ).*(iPipesLock)lock )( &pipes );
	pipes->push_back( connection );
	pipes.Done();

	long switchID = ( (fn_00722760_scalar&)field_70 ).Step();
	// MATCH-ONLY: the smart pointer's access is folded with tSFCStream::mGetVersionNumber
	// (0x006d2800), the name the linked program's call has.
	( (fn_0071eb90_connection*)( (tSFCStream*)&connection )->mGetVersionNumber() )->vfunction2( (tLanguageTag*)this, switchID );

	tAssignSwitchID assignSwitchID;
	assignSwitchID.field_0c = switchID;
	nDataStore::tOutput switchOutput;
	switchOutput << assignSwitchID;
	connection.Get()->vfunction8( address, 0, switchOutput.GetBuffer() );

	tAssignCentralDirectoryID assignDirectory;
	( (fn_00727690_objm30*)&assignDirectory.field_10 )->fn_00716ff0( (int)( (tObjectDirectory*)field_50.Get() )->fn_slot24().Get() );
	nDataStore::tOutput directoryOutput;
	directoryOutput << assignDirectory;
	connection.Get()->vfunction8( address, 1, directoryOutput.GetBuffer() );

	return switchID;
}

// FUNCTION: STARFLEETOP 0x0071fa30
void nSwitch::tSwitchDirectory::fn_0071fa30( long switchID )
{
	if( ( (const fn_00722760_scalar&)fShutdownMode ).fn_007226f0() )
	{
		nLog::report( nLog::warning << "Close Switch " << switchID << " receved during shutdown" );
		return;
	}
	tThreadPool::Instance()->QueueWorkItem( field_0c, switchID );
}

// FUNCTION: STARFLEETOP 0x0071fd50 ??0tInvalidSwitchID@nSwitch@@QAE@ABV01@@Z

// MATCH-ONLY: emits the compiler's copy constructor of tInvalidSwitchID (0x0071fd50), which the
// original's unit has for what it throws; no throwing function of this unit is written yet.
void fn_0071fd50_emit( const nSwitch::tInvalidSwitchID& error )
{
	throw error;
}

// FUNCTION: STARFLEETOP 0x0071fe60
std::list< tCallback< long >* >::iterator nSwitch::tSwitchDirectory::fn_0071fe60( tCallback< long >* callback )
{
	field_e8.push_front( callback );
	return field_e8.begin();
}

// FUNCTION: STARFLEETOP 0x0071fed0
void nSwitch::tSwitchDirectory::fn_0071fed0( std::list< tCallback< long >* >::iterator it )
{
	field_e8.erase( it );
}

// FUNCTION: STARFLEETOP 0x00720220
void nSwitch::tSwitchDirectory::fn_00720220()
{
	for( std::list< tCallback< long >* >::iterator it = field_e8.begin(); it != field_e8.end(); ++it )
	{
		(*it)->Callback( 0 );
	}
}

}

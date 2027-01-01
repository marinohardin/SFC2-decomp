#define INTERLOCKED_OUT_OF_LINE_CONVERSION	// MATCH-ONLY: the central switch's flag is read by a call (0x005d8f12)
#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: 0x00720540 calls the string's assign (0x00403b49),
#define XSTRING_OUT_OF_LINE_CONSTRUCTOR_CHARS	// its constructor from text (0x0040a9ca)
#define XSTRING_OUT_OF_LINE_DESTRUCTOR	// and _Tidy (0x005da20a); the destructor is the game's (0x005f762d)
#define XSTRING_OUT_OF_LINE_TIDY
#define XSTRING_TIDY_FRIEND
#define TLANGUAGETAG_OWN_SMART_POINTER	// MATCH-ONLY: the smart pointer of tLanguageTag is specialized below
#include "unsorted/fn_0041a2f0_ostream.h"
#include "Common/Callback.h"
#include "Common/Exceptions/Validate.h"
#include "Common/SmartPtr.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Thread/Thread.h"
#include <list>
#include <vector>
template<> unsigned long tInterlockedType< unsigned long >::SetVal( const unsigned long& newValue );	// MATCH-ONLY: meant to keep it a call (0x00722760) in 0x0071ff00; VC6 still expands it in the decrements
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

#include "unsorted/fn_0071f1d0_guard.h"

// MATCH-ONLY: the SDK's conversion of a scalar, for the functions that expand it; the header's is left
// out, so that the others call the <bool> one (0x005d8f12) and no copy of it is emitted.
template< typename tType >
class fn_0071f3b0_value : public tInterlockedType< tType >
{
public:
	tType Get() const { tResourceGuard::tGuard guard( fResourceGuard ); return fValue; }
};


// MATCH-ONLY: Done (0x0072cae0) is declared only, so that no copy of it is emitted here; where the
// original expands it, it goes by a name of its own.
template<> void tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::Done();
class fn_0072cae0_wrapper : public fn_0071bcf0_wrapper
{
public:
	void ExpandedDone() const { fPointerOptex.Leave(); }
};
class fn_0072cae0_pointer : public fn_0071bcf0_wrapper::iPtr
{
public:
	void ExpandedDone();
};

inline void fn_0072cae0_pointer::ExpandedDone()
{
	fn_0071f1d0_guard guard( &fAccess );
	if( fPointer != NULL )
	{
		( (const fn_0072cae0_wrapper*)fPointerGuard )->ExpandedDone();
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

#include "unsorted/fn_00722760_scalar.h"



namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x0071f160
bool nSwitch::tSwitchDirectory::fn_0071f160()
{
	if( ( (const fn_0071f3b0_value< bool >&)fCentralSwitch ).Get() )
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
	if( ( (const fn_0071f3b0_value< bool >&)fCentralSwitch ).Get() )
	{
		fn_0071bcf0_wrapper::iPtr pipes = ( (fn_0071bcf0_wrapper&)field_58 ).Lock();
		for( PipeList::iterator it = ( (PipeList*)pipes.operator->() )->begin(); it != ( (PipeList*)pipes.operator->() )->end(); ++it )
		{
			if( it->Get() )
				it->Get()->vfunction4();
		}
		( (fn_0072cae0_pointer&)pipes ).ExpandedDone();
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
	if( ( (const fn_0071f3b0_value< bool >&)fCentralSwitch ).Get() )
	{
		fn_0071bcf0_wrapper::iPtr pipes = ( (fn_0071bcf0_wrapper&)field_58 ).Lock();
		for( PipeList::iterator it = ( (PipeList*)pipes.operator->() )->begin(); done && it != ( (PipeList*)pipes.operator->() )->end(); ++it )
		{
			if( it->Get() )
				done = it->Get()->vfunction5();
		}
		( (fn_0072cae0_pointer&)pipes ).ExpandedDone();
	}
	if( done )
	{
		if( fpDefaultPipe.Get() )
			done = fpDefaultPipe.Get()->vfunction5();
	}
	if( done )
	{
		if( ( (const fn_0071f3b0_value< unsigned long >&)field_10 ).Get() > 0 )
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
#include "unsorted/tLanguageTag.h"

// MATCH-ONLY: both smart pointers whole, with their members declared only, so that the shared
// constructors (0x007227b0, 0x00722050), assignment (0x0072d490, defined in
// unsorted/fn_0072D000.cpp) and destructor (0x00729470) stay calls.
template<> class tConstSmartPtr<tLanguageTag>
{
public:
	tConstSmartPtr();
	tConstSmartPtr( const tLanguageTag* pObject );
	~tConstSmartPtr();
	tLanguageTag* operator=( const tLanguageTag* pPtr );

	const tLanguageTag* Get() const { return fObject; }

protected:
	tLanguageTag* fObject;
};
template<> tRefCount* tSmartPtr<tRefCount>::operator=( tRefCount* pPtr );	// defined in unsorted/fn_005D8000.cpp
template<> class tSmartPtr<tLanguageTag> : public tConstSmartPtr<tLanguageTag>
{
public:
	tSmartPtr();
	__forceinline tSmartPtr( tLanguageTag* pObject ) : tConstSmartPtr<tLanguageTag>( pObject ) {}
	tSmartPtr( const tSmartPtr<tLanguageTag>& copy );
	~tSmartPtr();
	// The assignment is claimed for tRefCount (0x005d8f63).
	tLanguageTag* operator=( tLanguageTag* pPtr ) { return (tLanguageTag*)( *(tSmartPtr<tRefCount>*)this = (tRefCount*)pPtr ); }
};

#include "Common/DataStore/DataStoreOutput.h"
#include "Switch/ObjectDirectory.h"
#include "unsorted/fn_00720d50_vector.h"
#include "unsorted/fn_0071eb90_connection.h"
#include "unsorted/fn_00717300_owner.h"
#include "unsorted/fn_00727690_objm30.h"
#include "unsorted/nSwitch__tPacket.h"
#include "unsorted/nSwitch__tAssignCentralDirectoryID.h"
#include "unsorted/nSwitch__tAssignSwitchID.h"
#include "unsorted/sfcstreams.h"

// The SDK's inline assignment, which hands the pointer to the base's (0x0072d490, shared by the linker
// and claimed for tLanguageTag).
template<> inline nSwitch::tInterSwitchConnection* tSmartPtr<nSwitch::tInterSwitchConnection>::operator=( nSwitch::tInterSwitchConnection* pPtr )
{
	return (nSwitch::tInterSwitchConnection*)( *(tConstSmartPtr<tLanguageTag>*)this = (const tLanguageTag*)pPtr );
}

// MATCH-ONLY: the writer under a name of its own, with the SDK's inline constructor and destructor,
// which the original expands; under the writer's name the unit would emit a copy of ~tOutput
// (0x0053b307) unlike the original's. The check names the original's file and line.
class fn_0071f640_output
{
public:
	fn_0071f640_output( int32u initSize = 0 )
		: fOutputFlags( tFlags::Get() ), fCleanUpBuffer( true )
	{
		fBuffer = new nDataStore::tBuffer( initSize );
		if( !fBuffer )
		{
			nException::tValidationFailed failed( "fBuffer", "..\\Common\\DataStore\\DataStoreOutput.cpp", 33 );
			failed.ReportException();
		}
	}
	~fn_0071f640_output()
	{
		Get().Close( fCleanUpBuffer );
	}
	nDataStore::tOutput& Get()
	{
		return *(nDataStore::tOutput*)this;
	}
	const nDataStore::tBuffer* GetBuffer() const
	{
		return fBuffer;
	}

private:
	struct tFlags : public nDataStore::tOutput
	{
		static iOutputFlags Get() { return fDefaultOutputFlags; }
	};

	int32u					fOutputFlags;
	bool					fCleanUpBuffer;
	nDataStore::tBuffer*	fBuffer;
};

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

// MATCH-ONLY: the same pointer as 0x0071faa0 has it: the guards' constructor is expanded and only
// their destructor is a call.
class fn_0071faa0_pointer
{
public:
	fn_0071faa0_pointer( fn_0071faa0_pointer* )
	{
	}
	__forceinline ~fn_0071faa0_pointer()
	{
		// By its address, so that the specialization above is not expanded.
		void (fn_0071bcf0_wrapper::iPtr::*done)() = &fn_0071bcf0_wrapper::iPtr::Done;
		( ( (fn_0071bcf0_wrapper::iPtr*)this )->*done )();
	}
	__forceinline fn_00720d50_vector* operator->()
	{
		tOptex::tGuard guard( (tOptex*)&fAccess );
		return fPointer;
	}
	__forceinline void Done()
	{
		tOptex::tGuard guard( (tOptex*)&fAccess );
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

// MATCH-ONLY: the same pointer as 0x0071ff00 has it: its destructor holds its own copy of Done, whose
// guard's constructor (0x0042a0e4) is a call; the other guards' constructor is expanded.
class fn_0071ff00_pointer
{
public:
	fn_0071ff00_pointer( fn_0071ff00_pointer* )
	{
	}
	__forceinline ~fn_0071ff00_pointer()
	{
		fn_0042a0e4_guard guard( (tOptex*)&fAccess );
		if( fPointer )
		{
			fPointerGuard->fPointerOptex.Leave();
			fPointer = NULL;
		}
	}
	__forceinline fn_00720d50_vector& operator*()
	{
		tOptex::tGuard guard( (tOptex*)&fAccess );
		return *fPointer;
	}
	__forceinline fn_00720d50_vector* operator->()
	{
		tOptex::tGuard guard( (tOptex*)&fAccess );
		return fPointer;
	}
	__forceinline void Done()
	{
		tOptex::tGuard guard( (tOptex*)&fAccess );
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
	fn_0071f640_output switchOutput;
	switchOutput.Get() << assignSwitchID;
	connection.Get()->vfunction8( address, 0, switchOutput.GetBuffer() );

	tAssignCentralDirectoryID assignDirectory;
	( (fn_00727690_objm30*)&assignDirectory.field_10 )->fn_00716ff0( (int)( (tObjectDirectory*)field_50.Get() )->fn_slot24().Get() );
	fn_0071f640_output directoryOutput;
	directoryOutput.Get() << assignDirectory;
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

// Sends the packet to the switch the address names: through the object directory when that is this
// switch or none, through the connection's own pipe on the central switch, and otherwise through the
// default pipe. The casts name the callees by the classes that claim them.
// HYPOTHESIS: every byte agrees; the difference is the name of tInvalidSwitchID's constructor
// (0x00726e40), which a fuzzy library match in the harness's evidence gives to other classes.
// FUNCTION: STARFLEETOP 0x0071faa0
void nSwitch::tSwitchDirectory::fn_0071faa0( const tAddress* destination, int flags, const nDataStore::tStreamable* object )
{
	const fn_00717300_owner* address = (const fn_00717300_owner*)destination;

	address->fn_00717300();
	if( address->fn_00717300() != ( (const fn_00722760_scalar&)field_30 ).fn_007226f0() && address->fn_00717300() != -1 )
	{
		if( fCentralSwitch )
		{
			// MATCH-ONLY: Lock's hidden argument written out, as in 0x0071f640.
			typedef fn_0071faa0_pointer* (fn_0071bcf0_wrapper::*iPipesLock)( fn_0071faa0_pointer* );
			fn_0071bcf0_wrapper::iPtr (fn_0071bcf0_wrapper::*lock)() = &fn_0071bcf0_wrapper::Lock;
			fn_0071faa0_pointer pipes = ( ( (fn_0071bcf0_wrapper&)field_58 ).*(iPipesLock)lock )( &pipes );
			if( address->fn_00717300() >= pipes->size() )
				throw tInvalidSwitchID( address->fn_00717300(), __FILE__, 262 );

			tConstSmartPtr< tInterSwitchConnection > connection( pipes->begin()[ address->fn_00717300() ] );
			pipes.Done();
			if( connection.Get() )
				const_cast< tInterSwitchConnection* >( connection.Get() )->vfunction8( *destination, flags, (const nDataStore::tBuffer*)object );
			else
				nLog::report( nLog::warning << "Packet to be sent to (" << (long)address->fn_00717300() << "," << (long)address->fn_00717440() << ") was deleted because that switch is closed" );
		}
		else
		{
			if( !fpDefaultPipe.Get() )
			{
				nException::tValidationFailed failed( "fpDefaultPipe.IsValid()", __FILE__, 284 );
				failed.ReportException();
			}
			fpDefaultPipe.Get()->vfunction8( *destination, flags, (const nDataStore::tBuffer*)object );
		}
	}
	else
		( (tObjectDirectory*)field_50.Get() )->fn_slot18( *destination, flags, (const nDataStore::tBuffer*)object );
}

// The compiler's copy constructor of tInvalidSwitchID, for what 0x0071faa0 throws.
// FUNCTION: STARFLEETOP 0x0071fd50 ??0tInvalidSwitchID@nSwitch@@QAE@ABV01@@Z

// FUNCTION: STARFLEETOP 0x0071fd90
void nSwitch::tSwitchDirectory::fn_0071fd90( const tAddress& address, int32 param_2, const nDataStore::tBuffer& buffer )
{
	if( ( (const fn_0071f3b0_value< eShutdownMode >&)fShutdownMode ).Get() )
	{
		nLog::report( nLog::warning << "Packet received during shutdown" );
		return;
	}
	tThreadPool::Instance()->QueueWorkItem( field_08, (int32)new tPacket( address, param_2, &buffer ) );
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

// The callback for a connection that has closed: it drops the switch's pipe from the list and tells the
// object directory. The casts name the callees by the classes that claim them.
// HYPOTHESIS: the original calls SetVal (0x00722760) in all three steps of the count; this build
// expands it in the two decrements, and so has one more stack slot and this, the count and the switch
// ID in other registers (ebx, esi, edi for edi, ebx, esi). With the stand-in of 0x00720250 for all three
// steps the frame, those registers and the first 0x120 bytes agree, but this is not loaded into edi
// again after the size check: the list pointers and a zero take edi. Tried there without effect: Lock
// called directly, begin() for operator[], a member that makes the slot 22 call. The prefix form of a
// step swaps ebx and edi.
// The three calls, the frame and the catch block then agree, but the harness scores that build 5.56%
// (it loses its place after the size check), so the version here stays. What is left there is the
// weight of this in the register allocation: a second slot 22 call, as a test, gives the original's two
// loads of edi after the size check, the list pointers in [ebp+8] and the plain zeros, but puts this
// before the count and swaps ebx and edi. Also without effect there: the real operators with SetVal
// only declared, the plain vector type, accessors without __forceinline, operator* through operator->,
// a reference to field_50 taken before the third check, field_50's pointer read without Get.
// FUNCTION: STARFLEETOP 0x0071ff00
void nSwitch::tSwitchDirectory::fn_0071ff00( long switchID )
{
	field_10++;
	try
	{
		if( switchID == 0 )
		{
			if( ( (const fn_00722760_scalar&)fShutdownMode ).fn_007226f0() != kShutingDown )
			{
				nLog::report( nLog::info << "Abnormal loss of connection to Central Switch!" );
				fn_00720220();
			}
		}
		else
		{
			// MATCH-ONLY: Lock's hidden argument written out, as in 0x0071f640.
			typedef fn_0071ff00_pointer* (fn_0071bcf0_wrapper::*iPipesLock)( fn_0071ff00_pointer* );
			fn_0071bcf0_wrapper::iPtr (fn_0071bcf0_wrapper::*lock)() = &fn_0071bcf0_wrapper::Lock;
			fn_0071ff00_pointer pSwitchDir = ( ( (fn_0071bcf0_wrapper&)field_58 ).*(iPipesLock)lock )( &pSwitchDir );

			if( !fCentralSwitch )
			{
				nException::tValidationFailed failed( "fCentralSwitch", __FILE__, 383 );
				failed.ReportException();
			}
			if( !( switchID > 0 && switchID < pSwitchDir->size() ) )
			{
				nException::tValidationFailed failed( "switchID > 0 && switchID < pSwitchDir->size()", __FILE__, 384 );
				failed.ReportException();
			}
			if( !(*pSwitchDir)[ switchID ].Get() )
			{
				nException::tValidationFailed failed( "(*pSwitchDir)[switchID].IsValid()", __FILE__, 387 );
				failed.ReportException();
			}

			(*pSwitchDir)[ switchID ] = (tInterSwitchConnection*)NULL;
			pSwitchDir.Done();

			( (tObjectDirectory*)field_50.Get() )->fn_slot22( switchID );
			nLog::report( nLog::info << "Connection to switch " << switchID << " closed" );
		}
	}
	catch( ... )
	{
		field_10--;
		throw;
	}
	field_10--;
}

// FUNCTION: STARFLEETOP 0x00720220
void nSwitch::tSwitchDirectory::fn_00720220()
{
	for( std::list< tCallback< long >* >::iterator it = field_e8.begin(); it != field_e8.end(); ++it )
	{
		(*it)->Callback( 0 );
	}
}

// MATCH-ONLY: the count's postfix step down with the stand-in for SetVal (0x00722760), a call in the
// last step of 0x00720250.
class fn_00720250_count : public fn_00722760_scalar
{
public:
	long Decrement()
	{
		tResourceGuard::tGuard guard( fResourceGuard );

		long prevValue = GetVal();
		fn_00722760( (nSwitch::tSwitchDirectory::eShutdownMode)( prevValue - 1 ) );
		return( prevValue );
	}
};

// The callback for a received packet: it hands the packet to the object directory when its address
// names this switch or none, and otherwise passes it on through that switch's connection.
// The casts name the callees by the classes that claim them.
// FUNCTION: STARFLEETOP 0x00720250
void nSwitch::tSwitchDirectory::fn_00720250( long value )
{
	tPacket* packet = (tPacket*)value;

	( (fn_00722760_scalar&)field_10 ).Step();	// MATCH-ONLY: the step with SetVal's stand-in
	try
	{
		const fn_00717300_owner* address = (const fn_00717300_owner*)&packet->field_8;

		address->fn_00717300();
		int32u localSwitchID = ( (const fn_00722760_scalar&)field_30 ).fn_007226f0();
		if( address->fn_00717300() != localSwitchID && address->fn_00717300() != -1 )
		{
			if( fCentralSwitch )
			{
				// MATCH-ONLY: Lock's hidden argument written out, as in 0x0071f640.
				typedef fn_0071faa0_pointer* (fn_0071bcf0_wrapper::*iPipesLock)( fn_0071faa0_pointer* );
				fn_0071bcf0_wrapper::iPtr (fn_0071bcf0_wrapper::*lock)() = &fn_0071bcf0_wrapper::Lock;
				fn_0071faa0_pointer pSwitchDir = ( ( (fn_0071bcf0_wrapper&)field_58 ).*(iPipesLock)lock )( &pSwitchDir );
				if( !( address->fn_00717300() < pSwitchDir->size() ) )
				{
					nException::tValidationFailed failed( "packet->fAddress.GetSwitchID() < pSwitchDir->size()", __FILE__, 450 );
					failed.ReportException();
				}

				tConstSmartPtr< tInterSwitchConnection > connection( pSwitchDir->begin()[ address->fn_00717300() ] );
				pSwitchDir.Done();
				if( !connection.Get() )
					nLog::report( nLog::error << "Packet routed to a closed connection, packet thrown out" );
				else
					const_cast< tInterSwitchConnection* >( connection.Get() )->vfunction8( packet->field_8, packet->field_50, &packet->field_54 );
			}
			else
			{
				nException::tValidationFailed failed( "false", __FILE__, 470 );
				failed.ReportException();
			}
		}
		else
			( (tObjectDirectory*)field_50.Get() )->fn_slot18( packet->field_8, packet->field_50, &packet->field_54 );
	}
	catch( ... )
	{
		// The original expands SetVal in this step only.
		delete packet;
		field_10--;
		throw;
	}
	delete packet;
	( (fn_00720250_count&)field_10 ).Decrement();
}

}

// What 0x00720540 needs; the functions above do not see it.
// MATCH-ONLY: only the constructor and the destructor, declared, so that the shared constructor
// (0x006dbb20) stays a call.
namespace std
{
template<> class vector< int16u >
{
public:
	explicit vector( const allocator< int16u >& _Al );
	~vector();

private:
	allocator< int16u > allocator;
	int16u* _First;
	int16u* _Last;
	int16u* _End;
};
}

#define DELAYED_RESULT_MEMBERS
#include "unsorted/tDelayedResult.h"
#define FN_005D8703_PTR_BASE tSmartPtr< tLanguageTag >
#include "unsorted/fn_005d8703_ptr.h"
#include "unsorted/fn_007221c0_owner.h"
#include "unsorted/fn_007226f0_owner.h"
#include "unsorted/fn_00721100_pair.h"
#define GET_CONNECTION_IP_DESTRUCTOR
#include "unsorted/nSwitch__tGetConnectionIP.h"
#define SIMULATOR_AS_POINTER
#include "unsorted/tSimulator.h"

// MATCH-ONLY: the empty request pointer; its constructor is folded with nTestSim::tSimulator's
// (0x006e7e80), the name the symbol table has.
typedef nTestSim::tSimulator fn_00720540_null;
__forceinline nTestSim::tSimulator::~tSimulator()
{
	( (fn_005d8703_ptr*)this )->fn_005d8703_ptr::~fn_005d8703_ptr();
}

// MATCH-ONLY: the map's value_type, whose constructor (0x00721100) is claimed as a member that returns
// this; it hands that pointer on, so that the caller uses the call's result.
class fn_00720540_pair
{
public:
	__forceinline fn_00720540_pair( const int32& key, const fn_00720540_null& value, const fn_00721100_pair*& pair )
	{
		pair = ( (fn_00721100_pair*)this )->fn_00721100( key, (tRefCount* const&)value );
	}
	__forceinline ~fn_00720540_pair()
	{
		( (fn_005d8703_ptr*)&second )->fn_005d8703_ptr::~fn_005d8703_ptr();
	}

private:
	int32 first;
	void* second;
};

// HYPOTHESIS: a node of the map of requests, with the library's layout.
struct fn_00720540_node
{
	fn_00720540_node*	_Left;
	fn_00720540_node*	_Parent;
	fn_00720540_node*	_Right;
	int32				first;
	tRefCount*			second;
	int					_Color;
};

// HYPOTHESIS: the map of requests by switch ID.
class fn_00720540_map
{
public:
	// The library's insert, by its address: the symbol table names it for vectors of tDatabaseObject*,
	// the name of 0x007060e0.
	std::pair< fn_00720540_node*, bool > fn_00720ee0( const fn_00721100_pair& _X );

	// The library's operator[].
	tRefCount*& operator[]( const int32& _Kv )
	{
		const fn_00721100_pair* pair;
		fn_00720540_node* _P = ( fn_00720540_pair( _Kv, fn_00720540_null(), pair ), fn_00720ee0( *pair ) ).first;
		return _P->second;
	}
};

// MATCH-ONLY: the requests' access pointer, whose destructor (0x007221c0) is a call.
class fn_00720540_pointer
{
public:
	fn_00720540_pointer( fn_00720540_pointer* )
	{
	}
	~fn_00720540_pointer()
	{
		( (fn_007221c0_owner*)this )->fn_007221c0_owner::~fn_007221c0_owner();
	}
	fn_00720540_map& operator*()
	{
		fn_0042a0e4_guard guard( (tOptex*)fAccess );
		return *fPointer;
	}
	void Done()
	{
		// By its address, so that the specialization above is not expanded.
		void (fn_0071bcf0_wrapper::iPtr::*done)() = &fn_0071bcf0_wrapper::iPtr::Done;
		( ( (fn_0071bcf0_wrapper::iPtr*)this )->*done )();
	}

private:
	int32u				fAccess[ sizeof( tOptex ) / 4 ];
	fn_00720540_map*	fPointer;
	const void*			fPointerGuard;
};

// MATCH-ONLY: the writer with its constructor (0x00576d28) a call and its destructor expanded, as
// fn_0071f640_output above.
class fn_00720540_output
{
public:
	fn_00720540_output()
	{
		( (nDataStore::tOutput*)this )->tOutput::tOutput( (int32u)0 );
	}
	~fn_00720540_output()
	{
		Get().Close( fCleanUpBuffer );
	}
	nDataStore::tOutput& Get()
	{
		return *(nDataStore::tOutput*)this;
	}
	const nDataStore::tBuffer* GetBuffer() const
	{
		return fBuffer;
	}

private:
	int32u					fOutputFlags;
	bool					fCleanUpBuffer;
	nDataStore::tBuffer*	fBuffer;
};

// MATCH-ONLY: the text a connection returns, with its destructor expanded; and the connection's slot 8
// with the returned string's address written out, so that it can build this class. The caller uses the
// address the call returns, hence the reference.
class fn_00720540_text
{
public:
	class iConnection
	{
	public:
		virtual void vfunction1();
		virtual void vfunction2();
		virtual void vfunction3();
		virtual void vfunction4();
		virtual void vfunction5();
		virtual void vfunction6();
		virtual void vfunction7();
		virtual void vfunction8();
		virtual const std::string* vfunction9( fn_00720540_text* text );
	};
	__forceinline fn_00720540_text( const tLanguageTag* connection, const std::string*& result )
	{
		result = ( (iConnection*)connection )->vfunction9( this );
	}
	__forceinline ~fn_00720540_text()
	{
		fn_005da20a_text::Tidy( (std::string*)this );
	}

private:
	int32u fString[ sizeof( std::string ) / 4 ];
};

namespace nSwitch
{

// Asks for the IP address of a switch's connection. The central switch answers from its own list; any
// other sends the request to it, once per switch, and returns the result that is waited for.
// HYPOTHESIS: the insert (0x00720ee0) and the smart pointer's destructor (0x005d8703) are called by
// names of our own: the names the libraries' templates have are used for 0x007060e0 and 0x00729470.
// The request's destructor is 0x00714750, which slot 0 of its vftable calls.
// FUNCTION: STARFLEETOP 0x00720540
fn_005d8703_ptr nSwitch::tSwitchDirectory::fn_00720540( int32u switchID )
{
	if( fCentralSwitch )
	{
		// MATCH-ONLY: Lock's hidden argument written out, as in 0x0071f640.
		typedef fn_0071f640_pointer* (fn_0071bcf0_wrapper::*iPipesLock)( fn_0071f640_pointer* );
		fn_0071bcf0_wrapper::iPtr (fn_0071bcf0_wrapper::*lock)() = &fn_0071bcf0_wrapper::Lock;
		fn_0071f640_pointer pSwitchDir = ( ( (fn_0071bcf0_wrapper&)field_58 ).*(iPipesLock)lock )( &pSwitchDir );
		if( !( switchID < pSwitchDir->size() ) )
		{
			nException::tValidationFailed failed( "switchID < pSwitchDir->size()", __FILE__, 493 );
			failed.ReportException();
		}

		fn_005d8703_ptr result( (tLanguageTag*)new tDelayedResult< std::string > );
		if( switchID < pSwitchDir->size() )
		{
			tSmartPtr< tLanguageTag > connection( (tLanguageTag*)pSwitchDir->begin()[ switchID ].Get() );
			if( !connection.Get() )
			{
				nException::tValidationFailed failed( "connection.IsValid()", __FILE__, 499 );
				failed.ReportException();
			}
			if( connection.Get() )
			{
				const std::string* text;
				fn_00720540_text( connection.Get(), text ), ( (tDelayedResult< std::string >*)result.Get() )->SetResult( *text );
			}
		}
		return fn_005d8703_ptr( (tLanguageTag*)result.Get() );
	}
	else
	{
		typedef fn_00720540_pointer* (fn_0071bcf0_wrapper::*iRequestsLock)( fn_00720540_pointer* );
		fn_0071bcf0_wrapper::iPtr (fn_0071bcf0_wrapper::*lock)() = &fn_0071bcf0_wrapper::Lock;
		fn_00720540_pointer requests = ( ( (fn_0071bcf0_wrapper&)field_d0 ).*(iRequestsLock)lock )( &requests );
		fn_005d8703_ptr result( (tLanguageTag*)(*requests)[ *(const int32*)&switchID ] );
		if( !result.Get() )
		{
			result = (tLanguageTag*)new tDelayedResult< std::string >;
			(tSmartPtr< tRefCount >&)(*requests)[ *(const int32*)&switchID ] = (tRefCount*)result.Get();
		}
		requests.Done();

		tAddress from( ( (const fn_007226f0_owner&)field_30 ).fn_007226f0(), 0, false );
		tAddress to( 0, 0, false );
		tGetConnectionIP request( from, 3, switchID );
		fn_00720540_output output;
		output.Get() << request;
		fpDefaultPipe.Get()->vfunction8( to, 2, output.GetBuffer() );
		return result;
	}
}

}

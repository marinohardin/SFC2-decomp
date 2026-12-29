// Unit:      unsorted/nSwitch__tProxyObjectDirectory.cpp
// Functions: 0x00723f90 to 0x00724d70, 11 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/nSwitch__tProxyObjectDirectory.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Switch/Switch.h"
#include "unsorted/fn_00715500_Object.h"
#include "unsorted/fn_00727690_objm30.h"
#include "unsorted/fn_00727a30_owner.h"
#include "unsorted/fn_00727a40_owner.h"
#include "unsorted/nSwitch__tMessageCache.h"
#include "unsorted/nSwitch__tPublishUniqueName.h"
#include "unsorted/nSwitch__tUnPublishUniqueName.h"
#include "unsorted/tJobManager.h"

#include <list>

// Declared only: the original calls the game's copy (0x00461164).
namespace std { template<> ostream& operator<<( ostream& _O, const char* _X ); }

// HYPOTHESIS: 0x00716040 writes an address to a stream, like an operator<<; not recovered.
std::ostream& __cdecl fn_00716040( std::ostream& stream, int32u* address );

// MATCH-ONLY: the writer under a name of its own, with the SDK's inline constructor and destructor,
// which the original expands; under the writer's name the unit would emit a copy of ~tOutput
// (0x0053b307) unlike the original's. The check names the original's file and line.
class fn_00724000_output
{
public:
	fn_00724000_output( int32u initSize ) :
		fOutputFlags( tFlags::Get() ),
		fCleanUpBuffer( true ),
		fBuffer( new nDataStore::tBuffer( initSize ) )
	{
		if( !fBuffer )
		{
			nException::tValidationFailed failed( "fBuffer", "..\\Common\\DataStore\\DataStoreOutput.cpp", 33 );
			failed.ReportException();
		}
	}
	~fn_00724000_output()
	{
		Close( fCleanUpBuffer );
	}
	nDataStore::tBuffer* Close( bool cleanUpBuffer )
	{
		nDataStore::tBuffer* buffer = fBuffer;
		if( fBuffer != NULL )
		{
			if( cleanUpBuffer )
			{
				delete buffer;
				buffer = NULL;
			}
			fBuffer = NULL;
		}
		return buffer;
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

// The SDK's inline smart pointer constructor; SmartPtr.h only declares it.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}
// MATCH-ONLY: the same for the addresses, with the base's work done in the derived constructor, before
// the base's: VC6 expands only one level at the start of 0x007245d0, where the original expands both.
// The base's constructor has nothing left to do; only the derived one below may call it.
template<> __forceinline tConstSmartPtr<nSwitch::tAddress>::tConstSmartPtr( const nSwitch::tAddress* )
{
}
template<> __forceinline tSmartPtr<nSwitch::tAddress>::tSmartPtr( nSwitch::tAddress* pObject ) :
	tConstSmartPtr<nSwitch::tAddress>( ( *(nSwitch::tAddress**)this = pObject, pObject ? pObject->AddRef() : (void)0, pObject ) )
{
}

// MATCH-ONLY: the wrapper whose Lock (0x0071bcf0) the original shares, folded, with the
// directory's own wrappers; the evidence names only this one.
typedef std::list< tJobManager::tJob > fn_0071bcf0_list;
typedef tSingleAccessWrapper< fn_0071bcf0_list > fn_0071bcf0_wrapper;

// The SDK's inline members, which their headers only declare.
template< typename tPtrType >
inline void tSingleAccessWrapper<tPtrType>::Done() const
{
	fPointerOptex.Leave();
}

// MATCH-ONLY: tOptex::tGuard under a name of its own, for Done: the original expands ~tGuard there
// and calls the game's copy (0x00429a18) elsewhere.
class fn_00724250_guard
{
public:
	__forceinline fn_00724250_guard( tOptex* optex ) : fOptex( optex )
	{
		fNeedToLeave = true;
		fOptex->Enter();
	}
	__forceinline ~fn_00724250_guard()
	{
		if( fNeedToLeave )
			fOptex->Leave();
	}

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

template<> __forceinline void tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::Done()
{
	fn_00724250_guard guard( &fAccess );
	if( fPointer != NULL )
	{
		fPointerGuard->Done();
		fPointer = NULL;
	}
}

template<> inline tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::~tAccessPointer()
{
	tOptex::tGuard guard( &fAccess );
	if( fPointer != NULL )
	{
		fPointerGuard->Done();
		fPointer = NULL;
	}
}

// MATCH-ONLY: leaves no code. Its calls between the two exits of 0x00724250 take shares of VC6's
// inline budget, so that the guard's constructor (0x0042a0e4) stays a call at the first exit and is
// expanded at the second, as in the original; what used that budget is not recovered.
inline int fn_00724250_budget( const int* p )
{
	return p[0];
}

// FUNCTION: STARFLEETOP 0x00723f90
nSwitch::tProxyObjectDirectory::tProxyObjectDirectory( tDataHandler *owner )
	: tObjectDirectory( owner )
{
}

// FUNCTION: STARFLEETOP 0x00723fc0
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
nSwitch::tProxyObjectDirectory* nSwitch::tProxyObjectDirectory::scalar_deleting_destructor( unsigned char flags )
{
	this->tProxyObjectDirectory::~tProxyObjectDirectory();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x00723fe0
nSwitch::tProxyObjectDirectory::~tProxyObjectDirectory()
{
}

// The casts name the callees by the classes that claim them: the name's assignment (0x00715500) and
// the address's (0x00716ff0). 0x00714000 is declared with a tStreamable, but gets the writer's
// buffer, as in 0x007232f0.
// FUNCTION: STARFLEETOP 0x00724000
tSmartPtr<nSwitch::tAddress> nSwitch::tProxyObjectDirectory::fn_slot15( const tUniqueName& name, int32u arg2, bool arg3,
							const tAddress* arg4 )
{
	tSmartPtr<tAddress> address = tObjectDirectory::fn_slot15( name, arg2, arg3, arg4 );
	if( !arg3 && f_e0.Get() )
	{
		tPublishUniqueName message;
		( (fn_00727690_objm30*)&message.field_3c )->fn_00716ff0( (int)address.Get() );
		( (fn_00715500_Object*)&message.field_0c )->fn_00715500( (int32u)&name );

		fn_00724000_output output( 0UL );
		output.Get() << message;
		tSwitch::fn_00713b20()->fn_00714000( f_e0.Get(), 0, (const nDataStore::tStreamable*)output.GetBuffer() );
		fn_00716040( nLog::info << "Central Directory informed of ", (int32u*)&name ) << " going public" << nLog::report;
	}
	// MATCH-ONLY: the pointer's constructor, not the copy constructor (0x0054ad3e): the original
	// expands the copy here and calls it in 0x00724d70.
	return tSmartPtr<tAddress>( address.Get() );
}

// Looks a name up; one the directory does not know gets a message cache until its address arrives.
// The casts name the callees by the classes that claim them.
// FUNCTION: STARFLEETOP 0x00724250
tConstSmartPtr<nSwitch::tAddress> nSwitch::tProxyObjectDirectory::fn_slot21( const tUniqueName& name, int32u arg2 )
{
	fn_0071bcf0_wrapper::iPtr names = ( (fn_0071bcf0_wrapper&)f_e4 ).Lock();
	fn_00727a40_owner* pNameInfo = fn_slot29( name );
	if( pNameInfo )
	{
		names.Done();
		return pNameInfo->fn_00727a40();
	}
	else
	{
		tSmartPtr<tAddress> address = fn_slot15( name, (int32u)new tMessageCache, true, NULL );
		fn_slot32( (int32u)&name );
		fn_00724250_budget( (const int*)this ); fn_00724250_budget( (const int*)this ); fn_00724250_budget( (const int*)this ); fn_00724250_budget( (const int*)this );
		fn_00724250_budget( (const int*)this ); fn_00724250_budget( (const int*)this ); fn_00724250_budget( (const int*)this ); fn_00724250_budget( (const int*)this );
		fn_00724250_budget( (const int*)this ); fn_00724250_budget( (const int*)this ); fn_00724250_budget( (const int*)this ); fn_00724250_budget( (const int*)this );
		fn_00724250_budget( (const int*)this );
		return address;
	}
}

// Tells the central directory that a name is closed, with the address it had and this directory's.
// The casts name the callees by the classes that claim them.
// FUNCTION: STARFLEETOP 0x00724450
void nSwitch::tProxyObjectDirectory::fn_slot27( fn_00727a40_owner* entry )
{
	tAddress oldAddress( *entry->fn_00727a40() );
	tObjectDirectory::fn_slot27( entry );

	tUnPublishUniqueName message( *(const tUniqueName*)( (fn_00727a30_owner*)entry )->fn_00727a30(), oldAddress, *f_bc );
	tSwitch::fn_00713b20()->fn_00714020( f_e0.Get(), 1, &message );
	fn_00716040( nLog::info << "Central Directory informed of ", (int32u*)( (fn_00727a30_owner*)entry )->fn_00727a30() ) << " closing" << nLog::report;
}

// FUNCTION: STARFLEETOP 0x007245b0
void nSwitch::tProxyObjectDirectory::fn_slot11( int32u arg )
{
	tObjectDirectory::fn_slot11( arg );
	fn_slot33();
}

#include "unsorted/fn_0042a0e4_guard.h"
#include "unsorted/fn_00717300_owner.h"
#include "unsorted/fn_00725570_owner.h"
#include "unsorted/fn_00725a90_owner.h"

// MATCH-ONLY: tOptex under a name of its own, with the SDK's inline destructor in view: 0x00724940
// expands it, the unit's other functions call the game's copy (0x004296c8).
struct fn_00724940_optex
{
	struct tSharedInfo
	{
		int32u				fSpinCount;
		long				fLockCount;
		int32u				fThreadId;
		long				fRecurseCount;
		CRITICAL_SECTION	fCriticalSection;
	};

	__forceinline ~fn_00724940_optex()
	{
		if( fUse != 0 )
		{
			if( fUseCriticalSections && fpSharedInfo != NULL )
				::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
			if( fEvent != NULL )
				::CloseHandle( fEvent );
			if( fFileMapping == NULL )
			{
				::operator delete( fpSharedInfo );
			}
			else
			{
				::UnmapViewOfFile( fpSharedInfo );
				::CloseHandle( fFileMapping );
			}
		}
	}

	int32			fUse;
	bool			fInitComplete;
	bool			fUseCriticalSections;
	void*			fEvent;
	void*			fFileMapping;
	tSharedInfo*	fpSharedInfo;
};

// MATCH-ONLY: tOptex::tGuard where the original expands the constructor and calls the destructor.
class fn_00724940_guard
{
public:
	__forceinline fn_00724940_guard( tOptex* optex ) : fOptex( optex )
	{
		fNeedToLeave = true;
		fOptex->Enter();
	}
	__forceinline ~fn_00724940_guard()
	{
		( (tOptex::tGuard*)this )->tGuard::~tGuard();
	}

private:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

// MATCH-ONLY: the access pointer Lock (0x0071bcf0) builds, under a name of its own, with the
// expansions of 0x00724940.
template< typename tnPtrType >
class fn_00724940_pointer
{
public:
	fn_00724940_pointer( fn_00724940_pointer* )
	{
	}
	__forceinline ~fn_00724940_pointer()
	{
		fn_00724250_guard guard( (tOptex*)&fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fPointerOptex.Leave();
			fPointer = NULL;
		}
	}
	__forceinline tnPtrType* operator->()
	{
		fn_00724940_guard guard( (tOptex*)&fAccess );
		return fPointer;
	}

private:
	struct tWrapper
	{
		tnPtrType*		fpPointer;
		mutable tOptex	fPointerOptex;
	};

	fn_00724940_optex	fAccess;
	tnPtrType*			fPointer;
	const tWrapper*		fPointerGuard;
};

// MATCH-ONLY: the same with the expansions of 0x00724bb0.
template< typename tnPtrType >
class fn_00724bb0_pointer
{
public:
	fn_00724bb0_pointer( fn_00724bb0_pointer* )
	{
	}
	__forceinline ~fn_00724bb0_pointer()
	{
		fn_0042a0e4_guard guard( (tOptex*)&fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fPointerOptex.Leave();
			fPointer = NULL;
		}
	}
	__forceinline tnPtrType* operator->()
	{
		fn_00724250_guard guard( (tOptex*)&fAccess );
		return fPointer;
	}
	__forceinline void Done()
	{
		fn_00724250_guard guard( (tOptex*)&fAccess );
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
		__forceinline ~tAccess()
		{
			( (tOptex*)this )->tOptex::~tOptex();
		}
	};
	struct tWrapper
	{
		tnPtrType*		fpPointer;
		mutable tOptex	fPointerOptex;
	};

	tAccess			fAccess;
	tnPtrType*		fPointer;
	const tWrapper*	fPointerGuard;
};

// MATCH-ONLY: the wrapper's inline members as 0x00724bb0 expands them, under a name of their own.
class fn_00724bb0_wrapper
{
public:
	__forceinline bool IsValid() const
	{
		bool valid = false;
		fPointerOptex.Enter();
		if( fpPointer != NULL )
			valid = true;
		fPointerOptex.Leave();
		return valid;
	}
	__forceinline void Delete()
	{
		fPointerOptex.Enter();
		fn_00725a90_owner* pointer = fpPointer;
		if( pointer != NULL )
		{
			pointer->fn_00725a90();
			::operator delete( pointer );
			fpPointer = NULL;
		}
		fPointerOptex.Leave();
	}

private:
	fn_00725a90_owner*	fpPointer;
	mutable tOptex		fPointerOptex;
};

// MATCH-ONLY: the map's iterator step, by the copy the original calls.
template<> inline void std::map< nSwitch::tUniqueName, fn_00727a40_owner* >::_Imp::iterator::_Inc()
{
	( (fn_00725570_owner*)this )->fn_00725570();
}

#include "unsorted/fn_006dc5c0_tree.h"

// MATCH-ONLY: the map around fn_006dc5c0_tree, whose begin() the original shares (0x006dc5c0).
typedef std::map< nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock > fn_006dc5c0_map;

// MATCH-ONLY: the access pointer's operator-> as 0x007245d0 has it, with the guard's constructor and
// destructor called.
template< typename tnPtrType >
class fn_007245d0_pointer
{
public:
	__forceinline tnPtrType* operator->()
	{
		fn_0042a0e4_guard guard( (tOptex*)fAccess );
		return fPointer;
	}

private:
	int32u		fAccess[ sizeof( tOptex ) / 4 ];
	tnPtrType*	fPointer;
};

// MATCH-ONLY: fn_00724000_output where the original calls Close (0x0053b311) instead of expanding it.
class fn_007245d0_output
{
public:
	__forceinline fn_007245d0_output( int32u initSize ) :
		fOutputFlags( tFlags::Get() ),
		fCleanUpBuffer( true ),
		fBuffer( new nDataStore::tBuffer( initSize ) )
	{
		if( !fBuffer )
		{
			nException::tValidationFailed failed( "fBuffer", "..\\Common\\DataStore\\DataStoreOutput.cpp", 33 );
			failed.ReportException();
		}
	}
	__forceinline ~fn_007245d0_output()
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

// Takes the central directory's address and publishes to it every name whose address is not a
// temporary one. The casts name the callees by the classes that claim them.
// FUNCTION: STARFLEETOP 0x007245d0
void nSwitch::tProxyObjectDirectory::fn_slot12( tSmartPtr<tAddress> arg )
{
	typedef std::map< tUniqueName, fn_00727a40_owner* > iNames;
	typedef fn_00724bb0_pointer< iNames > iNamesPtr;
	typedef fn_007245d0_pointer< iNames > iNamesAccess;
	// MATCH-ONLY: Lock written out as in 0x00724940.
	typedef iNamesPtr* (fn_0071bcf0_wrapper::*iNamesLock)( iNamesPtr* );
	fn_0071bcf0_wrapper::iPtr (fn_0071bcf0_wrapper::*lock)() = &fn_0071bcf0_wrapper::Lock;

	// MATCH-ONLY: the pointer's constructor, not the copy constructor, as in 0x00724000; the cast is
	// arg.Get(), which VC6 does not expand here.
	tObjectDirectory::fn_slot12( tSmartPtr<tAddress>( *(tAddress**)&arg ) );

	iNamesPtr names = ( ( (fn_0071bcf0_wrapper&)f_e4 ).*(iNamesLock)lock )( &names );
	for( fn_006dc5c0_map::iterator it = ( (fn_006dc5c0_map*)( (iNamesAccess&)names ).operator->() )->begin(); (iNames::iterator&)it != ( (iNamesAccess&)names )->end(); ++( (iNames::iterator&)it ) )
	{
		tConstSmartPtr<tAddress> address = ( (iNames::iterator&)it )->second->fn_00727a40();
		// MATCH-ONLY: as in 0x00724250; they keep the destructor of the pointer returned (0x00579eca) a call.
		fn_00724250_budget( (const int*)this ); fn_00724250_budget( (const int*)this ); fn_00724250_budget( (const int*)this ); fn_00724250_budget( (const int*)this );
		fn_00724250_budget( (const int*)this ); fn_00724250_budget( (const int*)this );
		if( !const_cast<tAddress*>( address.Get() )->fn_00717950() )
		{
			tPublishUniqueName message;
			( (fn_00715500_Object*)&message.field_0c )->fn_00715500( (int32u)&( (iNames::iterator&)it )->first );
			( (fn_00727690_objm30*)&message.field_3c )->fn_00716ff0( (int)address.Get() );

			fn_007245d0_output output( 0UL );
			output.Get() << message;
			tSwitch::fn_00713b20()->fn_00714000( f_e0.Get(), 0, (const nDataStore::tStreamable*)output.GetBuffer() );
			fn_00716040( nLog::info << "Central Directory informed of ", (int32u*)&( (iNames::iterator&)it )->first ) << " going public" << nLog::report;
		}
	}
	fn_slot33();
}

// Forgets the central directory: every name another switch holds gets a message cache and is passed
// to slot 32. The casts name the callees by the classes that claim them.
// FUNCTION: STARFLEETOP 0x00724940
void nSwitch::tProxyObjectDirectory::fn_slot13( void )
{
	typedef std::map< tUniqueName, fn_00727a40_owner* > iNames;
	typedef fn_00724940_pointer< iNames > iNamesPtr;
	// MATCH-ONLY: Lock returns its pointer through a hidden argument; written out here, it can build
	// the pointer class above in place.
	typedef iNamesPtr* (fn_0071bcf0_wrapper::*iNamesLock)( iNamesPtr* );
	fn_0071bcf0_wrapper::iPtr (fn_0071bcf0_wrapper::*lock)() = &fn_0071bcf0_wrapper::Lock;

	iNamesPtr names = ( ( (fn_0071bcf0_wrapper&)f_e4 ).*(iNamesLock)lock )( &names );
	tObjectDirectory::fn_slot13();
	for( iNames::iterator it = names->begin(); it != names->end(); ++it )
	{
		fn_00727a40_owner* pNameInfo = it->second;
		tSmartPtr<tAddress> address = pNameInfo->fn_00727a40();
		if( ( (const fn_00717300_owner*)address.Get() )->fn_00717300() != f_c0 )
		{
			tSmartPtr<tAddress> newAddress = fn_slot15( *(const tUniqueName*)( (fn_00727a30_owner*)pNameInfo )->fn_00727a30(), (int32u)new tMessageCache, true, NULL );
			fn_slot32( (int32u)( (fn_00727a30_owner*)pNameInfo )->fn_00727a30() );
		}
	}
}

// Once the central directory and this switch's number are known, passes each name kept at +0x12c to
// slot 32 and deletes the list.
// FUNCTION: STARFLEETOP 0x00724bb0
void nSwitch::tProxyObjectDirectory::fn_slot33( void )
{
	typedef std::vector< tUniqueName > iNames;
	typedef fn_00724bb0_pointer< iNames > iNamesPtr;
	// MATCH-ONLY: Lock written out as in 0x00724940.
	typedef iNamesPtr* (fn_0071bcf0_wrapper::*iNamesLock)( iNamesPtr* );
	fn_0071bcf0_wrapper::iPtr (fn_0071bcf0_wrapper::*lock)() = &fn_0071bcf0_wrapper::Lock;

	if( ( (fn_00724bb0_wrapper&)f_12c ).IsValid() && f_e0.Get() && f_c0 != -1 )
	{
		iNamesPtr names = ( ( (fn_0071bcf0_wrapper&)f_12c ).*(iNamesLock)lock )( &names );
		for( iNames::iterator it = names->begin(); it != names->end(); ++it )
		{
			fn_slot32( (int32u)it );
		}
		names.Done();
		( (fn_00724bb0_wrapper&)f_12c ).Delete();
	}
}

#include "unsorted/nSwitch__tFindUniqueName.h"

// MATCH-ONLY: the vector whose insert (0x007255c0) is claimed in unsorted/fn_00725000.cpp, as an
// explicit specialization that only declares it: this unit is built for speed and would emit a copy
// of the library's body.
namespace std
{
template<> class vector< fn_00725a90_elem, allocator< fn_00725a90_elem > >
{
public:
	typedef fn_00725a90_elem* iterator;
	typedef unsigned int size_type;

	void insert( iterator _P, size_type _M, const fn_00725a90_elem& _X );
	iterator end() { return ( _Last ); }
	void push_back( const fn_00725a90_elem& _X ) { insert( end(), 1, _X ); }

protected:
	char allocator;
	iterator _First, _Last, _End;
};
}

// MATCH-ONLY: the access pointer with the expansions of 0x00724d70: those of 0x00724bb0, but the
// destructor expands the guard's constructor and calls its destructor.
template< typename tnPtrType >
class fn_00724d70_pointer
{
public:
	fn_00724d70_pointer( fn_00724d70_pointer* )
	{
	}
	__forceinline ~fn_00724d70_pointer()
	{
		fn_00724940_guard guard( (tOptex*)&fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fPointerOptex.Leave();
			fPointer = NULL;
		}
	}
	__forceinline tnPtrType* operator->()
	{
		fn_00724250_guard guard( (tOptex*)&fAccess );
		return fPointer;
	}
	__forceinline void Done()
	{
		fn_00724250_guard guard( (tOptex*)&fAccess );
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
		__forceinline ~tAccess()
		{
			( (tOptex*)this )->tOptex::~tOptex();
		}
	};
	struct tWrapper
	{
		tnPtrType*		fpPointer;
		mutable tOptex	fPointerOptex;
	};

	tAccess			fAccess;
	tnPtrType*		fPointer;
	const tWrapper*	fPointerGuard;
};

// MATCH-ONLY: the wrapper's inline members as 0x00724d70 expands them: Delete calls the vector's
// deleting destructor (0x00725a30), which 0x00724bb0 expands. IsValid is fn_00724bb0_wrapper's: with
// both on one class the compiler keeps the optex's address, which the original computes again.
class fn_00724d70_wrapper
{
public:
	__forceinline void Delete()
	{
		fPointerOptex.Enter();
		if( fpPointer != NULL )
		{
			fpPointer->fn_00725a30( 1 );
			fpPointer = NULL;
		}
		fPointerOptex.Leave();
	}
	__forceinline void SetPointer( fn_00725a90_owner* copy )
	{
		Delete();

		fpPointer = copy;
	}

private:
	fn_00725a90_owner*	fpPointer;
	mutable tOptex		fPointerOptex;
};

// Asks the central directory for a name; while that directory or this switch's number is unknown,
// keeps the name at +0x12c for slot 33. The casts name the callees by the classes that claim them.
// FUNCTION: STARFLEETOP 0x00724d70
void nSwitch::tProxyObjectDirectory::fn_slot32( int32u arg )
{
	typedef std::vector< fn_00725a90_elem > iNames;
	typedef fn_00724d70_pointer< iNames > iNamesPtr;
	// MATCH-ONLY: Lock written out as in 0x00724940.
	typedef iNamesPtr* (fn_0071bcf0_wrapper::*iNamesLock)( iNamesPtr* );
	fn_0071bcf0_wrapper::iPtr (fn_0071bcf0_wrapper::*lock)() = &fn_0071bcf0_wrapper::Lock;

	if( f_e0.Get() && f_c0 != -1 )
	{
		tFindUniqueName message( f_bc, 3 );
		( (fn_00715500_Object*)&message.field_18 )->fn_00715500( arg );
		tSwitch::fn_00713b20()->fn_00714020( f_e0.Get(), 2, &message );
	}
	else
	{
		fn_00724d70_wrapper& wrapper = (fn_00724d70_wrapper&)f_12c;
		if( !( (fn_00724bb0_wrapper&)f_12c ).IsValid() )
		{
			wrapper.SetPointer( (fn_00725a90_owner*)new std::vector< tUniqueName > );
		}
		iNamesPtr names = ( ( (fn_0071bcf0_wrapper&)wrapper ).*(iNamesLock)lock )( &names );
		names->push_back( *(const fn_00725a90_elem*)arg );
		names.Done();
	}
}

// The compiler's adjustor thunk of the deleting destructor, for the base at +0xb4.
// FUNCTION: STARFLEETOP 0x00725b60 ??_EtProxyObjectDirectory@nSwitch@@WLE@AEPAXI@Z

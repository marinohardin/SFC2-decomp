// Unit:      Switch/ObjectDirectory.cpp
// Functions: 0x00728120 to 0x0072a2f0, 22 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#define INTERLOCKED_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: slot 20 calls the <bool> assignment (0x005d8e25)
#define INTERLOCKED_OUT_OF_LINE_SET_VAL	// MATCH-ONLY: slot 11 calls the <long> SetVal (0x00722760)
#define SWITCH_ADDRESS_COMPARE_CONST	// MATCH-ONLY: slot 30 calls the address's 0x00718030
#define FN_0041A2F0_OSTREAM_POINTER	// MATCH-ONLY: slot 23 calls the stream's pointer writer (0x005ca5da)
#include "unsorted/fn_0041a2f0_ostream.h"
#include "Switch/ObjectDirectory.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/OSVersion.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a0e4_guard.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_00717300_owner.h"
#include "unsorted/fn_00725570_owner.h"
#include "unsorted/fn_00727680_owner.h"
#include "unsorted/fn_00727690_objm30.h"
#include "unsorted/fn_00727690_owner.h"
#include "unsorted/fn_00727a30_owner.h"
#include "unsorted/fn_00727a40_owner.h"
#include "unsorted/fn_0072d210_type.h"
#include "unsorted/fn_0072d370_type.h"
#include "unsorted/nSwitch__tMessageCache.h"
#include "unsorted/nSwitch__tPacket.h"
#include "unsorted/tJobManager.h"
#include "unsorted/tLanguageTag.h"

#include <list>

#include "unsorted/tInterlockedScalar_long_assign.h"







// MATCH-ONLY: the SDK's smart pointer copy constructor, defined here because SmartPtr.h only
// declares it; the original inlines it.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

// MATCH-ONLY: the same for the constructor from a plain pointer.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}

#include "unsorted/fn_007226f0_owner.h"







// MATCH-ONLY: the smart pointer assignment from a plain pointer, which the original inlines;
// SmartPtr.h only declares it.
template<>
inline nSwitch::tAddress* tSmartPtr<nSwitch::tAddress>::operator=( nSwitch::tAddress* pPtr )
{
	if( fObject != pPtr )
	{
		if( fObject )
			fObject->Release();
		if( pPtr )
		{
			fObject = pPtr;
			fObject->AddRef();
		}
		else
			fObject = NULL;
	}
	return fObject;
}

// MATCH-ONLY: the SDK's smart pointer destructor, which the original expands in the compiler's
// ~tSmartPtr (0x00729470); Release is named on tRefCount, where it is claimed.
template<>
inline tConstSmartPtr<tLanguageTag>::~tConstSmartPtr()
{
	if( fObject )
		( (tRefCount*)fObject )->Release();
}

// MATCH-ONLY: nothing else in this unit keeps a reference to the compiler's ~tSmartPtr, so without
// this array delete, which takes its address, the unit would not emit it.
void fn_00729470_emit( tSmartPtr<tLanguageTag>* pointers )
{
	delete [] pointers;
}

// The assignment 0x007296c0 calls, defined in unsorted/fn_0072D000.cpp.
template<> tLanguageTag* tConstSmartPtr<tLanguageTag>::operator=( const tLanguageTag* pPtr );

// MATCH-ONLY: the SDK's smart pointer assignment, which the original inlines; SmartPtr.h only
// declares it.
template<>
inline tConstSmartPtr<tLanguageTag>& tConstSmartPtr<tLanguageTag>::operator=( const tConstSmartPtr<tLanguageTag>& copy )
{
	operator=( copy.Get() );
	return *this;
}
template<>
inline tSmartPtr<tLanguageTag>& tSmartPtr<tLanguageTag>::operator=( const tSmartPtr<tLanguageTag>& copy )
{
	tConstSmartPtr<tLanguageTag>::operator=( copy );
	return *this;
}

// MATCH-ONLY: the library's vector::erase for the packets' vector, with _Destroy (0x0072a7e0) called
// through a pointer: VC6 expands a plain call of it in 0x007296c0, where the original does not.
#include "unsorted/fn_0072a7e0_vector.h"
typedef void (fn_0072a7e0_vector::*fn_0072a7e0_member)( tSmartPtr<nSwitch::tPacket>*, tSmartPtr<nSwitch::tPacket>* );
template<>
inline std::vector< tSmartPtr<tLanguageTag> >::iterator std::vector< tSmartPtr<tLanguageTag> >::erase( iterator _P )
{
	fn_0072a7e0_member destroy = &fn_0072a7e0_vector::_Destroy;
	copy( _P + 1, end(), _P );
	( ( (fn_0072a7e0_vector*)this )->*destroy )( (tSmartPtr<nSwitch::tPacket>*)( _Last - 1 ), (tSmartPtr<nSwitch::tPacket>*)_Last );
	--_Last;
	return _P;
}

// MATCH-ONLY: the packets' vector as an explicit specialization that only declares its insert
// (0x0072ae00): VC6 emits the library's body even where a specialization of the member is declared.
namespace std
{
template<> class vector< tSmartPtr<nSwitch::tPacket>, allocator< tSmartPtr<nSwitch::tPacket> > >
{
public:
	typedef tSmartPtr<nSwitch::tPacket>* iterator;
	typedef unsigned int size_type;

	void insert( iterator _P, size_type _M, const tSmartPtr<nSwitch::tPacket>& _X );
	iterator insert( iterator _P, const tSmartPtr<nSwitch::tPacket>& _X )
	{
		size_type _O = _P - begin();
		insert( _P, 1, _X );
		return ( begin() + _O );
	}
	iterator begin() { return ( _First ); }
	iterator end() { return ( _Last ); }
	void push_back( const tSmartPtr<nSwitch::tPacket>& _X ) { insert( end(), _X ); }

protected:
	char allocator;
	iterator _First, _Last, _End;
};
}

// MATCH-ONLY: the addresses' vector the same way, for its insert (0x0072ab50).
namespace std
{
template<> class vector< tSmartPtr<nSwitch::tAddress>, allocator< tSmartPtr<nSwitch::tAddress> > >
{
public:
	typedef tSmartPtr<nSwitch::tAddress>* iterator;
	typedef unsigned int size_type;

	void insert( iterator _P, size_type _M, const tSmartPtr<nSwitch::tAddress>& _X );
	iterator insert( iterator _P, const tSmartPtr<nSwitch::tAddress>& _X )
	{
		size_type _O = _P - begin();
		insert( _P, 1, _X );
		return ( begin() + _O );
	}
	iterator begin() { return ( _First ); }
	iterator end() { return ( _Last ); }
	void push_back( const tSmartPtr<nSwitch::tAddress>& _X ) { insert( end(), _X ); }

protected:
	char allocator;
	iterator _First, _Last, _End;
};
}

// MATCH-ONLY: declared only, so that it is called (0x0072d060), not emitted here.
namespace std { template<> void _Construct( pair< const nSwitch::tUniqueName, fn_00727a40_owner* >* _P, const pair< const nSwitch::tUniqueName, fn_00727a40_owner* >& _V ); }

// MATCH-ONLY: the SDK's inline tAccessPointer and tSingleAccessWrapper members,
// which their headers only declare; the original expands some of their calls.
template< typename tPtrType >
inline void tSingleAccessWrapper<tPtrType>::Done() const
{
	fPointerOptex.Leave();
}

template< typename tnPtrType, typename tnPtrGuard >
inline tAccessPointer<tnPtrType,tnPtrGuard>::tAccessPointer( tnPtrType* pointer, const tnPtrGuard* pointerGuard ) :
	fAccess( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() ),
	fPointer( pointer ),
	fPointerGuard( pointerGuard )
{
}

template< typename tPtrType >
inline tSingleAccessWrapper<tPtrType>::iPtr tSingleAccessWrapper<tPtrType>::Lock()
{
	fPointerOptex.Enter();
	return iPtr( fpPointer, this );
}

template< typename tnPtr >
inline tnPtr* tSmartPtr<tnPtr>::operator->() const
{
	return fObject;
}

template< typename tnPtrType, typename tnPtrGuard >
inline void tAccessPointer<tnPtrType,tnPtrGuard>::Done()
{
	tOptex::tGuard lock( &fAccess );
	if( fPointer != NULL )
	{
		fPointerGuard->Done();
		fPointer = NULL;
	}
}

template< typename tnPtrType, typename tnPtrGuard >
inline tnPtrType* tAccessPointer<tnPtrType,tnPtrGuard>::operator->()
{
	tOptex::tGuard lock( &fAccess );
	return fPointer;
}

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that
// the calls the original keeps at the ends of 0x00729260, 0x00729480, 0x007296c0, 0x00729840 and
// 0x007299b0 (tOptex's destructor, its guard) stay calls; what used that budget is not recovered.
inline int fn_00729480_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// MATCH-ONLY: the guard, the access pointer's members and its destructor under names of their own.
// The original expands ~tGuard in some places and calls the game's copy (0x00429a18) in others;
// where it expands it, the functions below use these, so the unit emits no ~tGuard of its own.
class fn_00729480_guard
{
public:
	__forceinline fn_00729480_guard( tOptex* optex ) : fOptex( optex )
	{
		fNeedToLeave = true;
		fOptex->Enter();
	}
	__forceinline ~fn_00729480_guard()
	{
		if( fNeedToLeave )
		{
			fOptex->Leave();
		}
	}

private:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

template< typename tnPtrType >
class fn_00729480_pointer
{
public:
	fn_00729480_pointer( fn_00729480_pointer* )
	{
	}
	~fn_00729480_pointer()
	{
		Done();
	}
	__forceinline tnPtrType* operator->()
	{
		fn_00729480_guard lock( (tOptex*)&fAccess );
		return fPointer;
	}
	__forceinline void Done()
	{
		fn_00729480_guard lock( (tOptex*)&fAccess );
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
		tnPtrType*		fpPointer;
		mutable tOptex	fPointerOptex;
	};

	tAccess			fAccess;
	tnPtrType*		fPointer;
	const tWrapper*	fPointerGuard;
};

// MATCH-ONLY: the same guard where the original expands its constructor and calls the destructor.
class fn_007299b0_guard
{
public:
	__forceinline fn_007299b0_guard( tOptex* optex ) : fOptex( optex )
	{
		fNeedToLeave = true;
		fOptex->Enter();
	}
	__forceinline ~fn_007299b0_guard()
	{
		( (tOptex::tGuard*)this )->tGuard::~tGuard();
	}

private:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

template< typename tnPtrType >
class fn_007299b0_pointer
{
public:
	__forceinline tnPtrType* operator->()
	{
		fn_007299b0_guard lock( (tOptex*)fAccess );
		return fPointer;
	}

private:
	int32u		fAccess[ sizeof( tOptex ) / 4 ];
	tnPtrType*	fPointer;
};

// MATCH-ONLY: the same pointer where the original calls both the guard's constructor (0x0042a0e4)
// and its destructor.
template< typename tnPtrType >
class fn_00729cc0_pointer
{
public:
	__forceinline tnPtrType* operator->()
	{
		fn_0042a0e4_guard lock( (tOptex*)fAccess );
		return fPointer;
	}

private:
	int32u		fAccess[ sizeof( tOptex ) / 4 ];
	tnPtrType*	fPointer;
};

// MATCH-ONLY: as fn_00729480_pointer, but the guard in its destructor is the SDK's, whose
// constructor and destructor the original calls there.
template< typename tnPtrType >
class fn_007296c0_pointer
{
public:
	fn_007296c0_pointer( fn_007296c0_pointer* )
	{
	}
	~fn_007296c0_pointer()
	{
		fn_00729480_budget( (const int*)this );
		fn_00729480_budget( (const int*)this );
		fn_00729480_budget( (const int*)this );
		fn_00729480_budget( (const int*)this );
		fn_00729480_budget( (const int*)this );
		fn_00729480_budget( (const int*)this );
		tOptex::tGuard lock( (tOptex*)&fAccess );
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
		tnPtrType*		fpPointer;
		mutable tOptex	fPointerOptex;
	};

	tAccess			fAccess;
	tnPtrType*		fPointer;
	const tWrapper*	fPointerGuard;
};

// MATCH-ONLY: as fn_007296c0_pointer, but the guard in its destructor is the one whose constructor
// is always a call (0x0042a0e4), so that it needs no share of the inline budget.
template< typename tnPtrType >
class fn_00728120_pointer
{
public:
	fn_00728120_pointer( fn_00728120_pointer* )
	{
	}
	__forceinline ~fn_00728120_pointer()
	{
		fn_0042a0e4_guard lock( (tOptex*)&fAccess );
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
		tnPtrType*		fpPointer;
		mutable tOptex	fPointerOptex;
	};

	tAccess			fAccess;
	tnPtrType*		fPointer;
	const tWrapper*	fPointerGuard;
};

// MATCH-ONLY: the wrapper whose Lock (0x0071bcf0) and Done (0x0072cae0) the original shares,
// folded, with the directory's own wrappers; the evidence names only this one.
typedef tSingleAccessWrapper< std::list< tJobManager::tJob > > iJobs;
template<> tSingleAccessWrapper< std::list< tJobManager::tJob > >::iPtr tSingleAccessWrapper< std::list< tJobManager::tJob > >::Lock();
// MATCH-ONLY: the map's iterator step, by the copy the original calls.
template<> inline void std::map< nSwitch::tUniqueName, fn_00727a40_owner* >::_Imp::iterator::_Inc()
{
	( (fn_00725570_owner*)this )->fn_00725570();
}
template<> std::pair< std::map< nSwitch::tUniqueName, fn_00727a40_owner* >::iterator, bool > std::map< nSwitch::tUniqueName, fn_00727a40_owner* >::insert( const value_type& _X );	// 0x0072a490
// MATCH-ONLY: names the folded Done (0x0072cae0) by the symbol the evidence has for it.
typedef std::vector< fn_0072dd20_entry > iMessages;
template<> inline tAccessPointer< iMessages, tSingleAccessWrapper< iMessages > >::~tAccessPointer()
{
	reinterpret_cast<iJobs::iPtr*>(this)->Done();
}

// MATCH-ONLY: leaves no code, as fn_00729480_budget; small enough that VC6 expands it at the last
// place in 0x00729cc0, where nothing of its inline budget is left.
inline void fn_00729cc0_budget()
{
}

// MATCH-ONLY: the handlers' access pointer as 0x00729cc0 has it: the early return calls the shared
// Done (0x0072cae0) and the end expands it, with the guard's constructor (0x0042a0e4) a call.
class fn_00729cc0_handlers
{
public:
	fn_00729cc0_handlers( fn_00729cc0_handlers* )
	{
	}
	~fn_00729cc0_handlers()
	{
		( (iJobs::iPtr*)this )->Done();
		fn_00729cc0_budget();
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

	tAccess		fAccess;
	void*		fPointer;
	const void*	fPointerGuard;
};

// MATCH-ONLY: the names' access pointer as 0x00728120 has it: its destructor calls the shared Done
// (0x0072cae0), through a pointer to the member because VC6 expands a plain call there.
class fn_00728120_names
{
public:
	fn_00728120_names( fn_00728120_names* )
	{
	}
	~fn_00728120_names()
	{
		void (iJobs::iPtr::*done)() = &iJobs::iPtr::Done;
		( (iJobs::iPtr*)this->*done )();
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

	tAccess		fAccess;
	void*		fPointer;
	const void*	fPointerGuard;
};

// HYPOTHESIS: the element of the addresses' vector as 0x0072a110 uses it, a smart pointer to a
// tAddress; its assignment (0x0072d370) and deleting destructor (0x0072d210) are calls.
class fn_0072a110_elem
{
public:
	__forceinline fn_0072a110_elem& operator=( const fn_0072a110_elem& copy )
	{
		( (fn_0072d370_type*)this )->fn_0072d370( (const fn_0072d370_type&)copy );
		return *this;
	}
	const nSwitch::tAddress* Get() const { return fObject; }

private:
	nSwitch::tAddress*	fObject;
};

// MATCH-ONLY: the library's vector::erase with its copy and _Destroy written out, so that VC6 expands
// all of it whatever is left of its inline budget; the element's destructor goes by the name of the
// shared deleting destructor.
template<> __forceinline std::vector< fn_0072a110_elem >::iterator std::vector< fn_0072a110_elem >::erase( iterator _P )
{
	iterator _F = _P + 1;
	iterator _L = _Last;
	for( iterator _X = _P; _F != _L; ++_X, ++_F )
		*_X = *_F;
	_L = _Last;
	for( _F = _L - 1; _F != _L; ++_F )
		( (fn_0072d210_type*)_F )->fn_0072d210( 0 );
	--_Last;
	return _P;
}

// MATCH-ONLY: leaves no code, as fn_00729480_budget, but is larger: its calls at the end of
// 0x0072a110 use up VC6's inline budget, so that the pointer's destructor calls Done (0x0072cae0)
// there and expands it at the early return, as in the original.
inline int fn_0072a110_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4] + p[5] * p[6] + p[7] * p[8] + p[9] * p[10] + p[11] * p[12] + p[13] * p[14] + p[15] * p[16];
}

// MATCH-ONLY: the access pointer's Done where the original expands the guard's constructor and calls
// its destructor, in 0x0072a110; the pointer's own destructor uses the shared Done.
class fn_0072a110_pointer
{
public:
	__forceinline void Done()
	{
		fn_007299b0_guard lock( (tOptex*)fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fPointerOptex.Leave();
			fPointer = NULL;
		}
	}

private:
	struct tWrapper
	{
		void*			fpPointer;
		mutable tOptex	fPointerOptex;
	};

	int32u			fAccess[ sizeof( tOptex ) / 4 ];
	void*			fPointer;
	const tWrapper*	fPointerGuard;
};

// HYPOTHESIS: 0x00716040 writes an address to a stream, like an operator<<; not recovered.
std::ostream& __cdecl fn_00716040( std::ostream& stream, int32u* address );
// HYPOTHESIS: 0x00718510 writes the address it is handed to a stream; not recovered.
std::ostream& __cdecl fn_00718510( std::ostream& stream, const nSwitch::tAddress* address );

namespace nSwitch
{
// The casts name the callees by the classes that claim them.
// HYPOTHESIS: that f_fc holds smart pointers to addresses.
// FUNCTION: STARFLEETOP 0x00728120
void tObjectDirectory::fn_slot11( int32u arg )
{
	typedef std::map< tUniqueName, fn_00727a40_owner* > iNames;
	typedef std::vector< tSmartPtr<tAddress> > iAddresses;
	typedef fn_00729cc0_pointer< iNames > iNamesPtr;
	typedef fn_007299b0_pointer< iAddresses > iAddressesPtr;

	f_c0 = arg;

	// MATCH-ONLY: Lock returns its pointer through a hidden argument; written out here, it can build
	// the pointer classes above in place.
	typedef fn_00728120_names* (iJobs::*iNamesLock)( fn_00728120_names* );
	typedef fn_00728120_pointer< iAddresses >* (iJobs::*iAddressesLock)( fn_00728120_pointer< iAddresses >* );
	iJobs::iPtr (iJobs::*lock)() = &iJobs::Lock;
	fn_00728120_names names = ( ( (iJobs&)f_e4 ).*(iNamesLock)lock )( &names );
	// MATCH-ONLY: the map's begin(), by the copy the original calls (0x006dc5c0), through a pointer
	// because VC6 expands a plain call; the hidden argument is written out, so that the result is
	// built in place.
	typedef void (fn_006dc5c0_tree::*tBegin)( iNames::iterator* result );
	tBegin begin = (tBegin)(fn_006dc5c0_tree::iterator (fn_006dc5c0_tree::*)())&fn_006dc5c0_tree::begin;
	iNames::iterator it;
	for( ( (fn_006dc5c0_tree*)( (iNamesPtr&)names ).operator->()->*begin )( &it ); it != ( (iNamesPtr&)names )->end(); it++ )
	{
		fn_00727a40_owner* pNameInfo = it->second;
		if( !pNameInfo )
		{
			nException::tValidationFailed failed( "pNameInfo", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 169 );
			failed.ReportException();
		}

		tSmartPtr<tAddress> address = pNameInfo->fn_00727a40();
		int32u switchID = ( (const fn_007226f0_owner&)f_c0 ).fn_007226f0();
		if( ( (const fn_00717300_owner*)address.operator->() )->fn_00717300() == switchID )
			address->fn_00717ec0( arg );
	}

	fn_00728120_pointer< iAddresses > addresses = ( ( (iJobs&)f_fc ).*(iAddressesLock)lock )( &addresses );
	for( iAddresses::iterator i = ( (iAddressesPtr&)addresses )->begin(); i != ( (iAddressesPtr&)addresses )->end(); i++ )
	{
		(*i)->fn_00717ec0( arg );
	}
	( (fn_00729480_pointer< iAddresses >&)addresses ).Done();
}

// FUNCTION: STARFLEETOP 0x00728430
void tObjectDirectory::fn_slot12( tSmartPtr<tAddress> arg )
{
	if( !arg.Get() )
	{
		nException::tValidationFailed failed( "pCentralID.IsValid()", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 192 );
		failed.ReportException();
	}

	f_e0 = arg.Get();
}

// FUNCTION: STARFLEETOP 0x007284f0
void tObjectDirectory::fn_slot13( void )
{
	f_e0 = (tAddress*)NULL;
	fn_slot11( -1 );
}

// The casts name the callees by the classes that claim them.
// FUNCTION: STARFLEETOP 0x00728520
int32u tObjectDirectory::fn_slot25( int32u arg )
{
	typedef tSingleAccessWrapper< std::vector< int32u > >::iPtr iHandlersPtr;

	iJobs::iPtr pLocalObjectHandlers = ( (iJobs&)f_114 ).Lock();

	int32 newObjectID = 0;
	while( newObjectID < ( (iHandlersPtr&)pLocalObjectHandlers )->size() && ( *( (iHandlersPtr&)pLocalObjectHandlers ).operator->() )[newObjectID] != 0 )
		newObjectID++;

	if( newObjectID >= ( (iHandlersPtr&)pLocalObjectHandlers )->size() )
		( (iHandlersPtr&)pLocalObjectHandlers )->push_back( arg );
	else
		( *( (iHandlersPtr&)pLocalObjectHandlers ).operator->() )[newObjectID] = arg;

	if( !( newObjectID > -1 && newObjectID < ( (iHandlersPtr&)pLocalObjectHandlers )->size() ) )
	{
		nException::tValidationFailed failed( "newObjectID > tAddress::kInvalidObject && newObjectID < pLocalObjectHandlers->size()", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 231 );
		failed.ReportException();
	}

	( (iHandlersPtr&)pLocalObjectHandlers ).Done();
	return newObjectID;
}

// FUNCTION: STARFLEETOP 0x00728730
tSmartPtr<nSwitch::tAddress> tObjectDirectory::fn_slot15( const tUniqueName& name, int32u arg2, bool arg3,
							const tAddress* arg4 )
{
	tAddress address;
	if( arg4 )
		( (fn_00727690_objm30*)&address )->fn_00716ff0( (int)arg4 );
	else
		( (fn_00727690_objm30*)&address )->fn_00716ff0( (int)&(const tAddress&)tAddress( f_c0, fn_slot25( arg2 ), arg3 ) );

	tSmartPtr<tAddress> result = fn_slot26( name, address );
	if( !arg3 )
		fn_00718510( fn_00716040( nLog::info, (int32u*)&name ) << " assigned under ", result.Get() ) << nLog::report;
	else
		fn_00718510( fn_00716040( nLog::info, (int32u*)&name ) << " is temporarily under ", result.Get() ) << nLog::report;
	return result;
}

// The casts name the callees by the classes that claim them.
// HYPOTHESIS: that f_fc holds smart pointers to addresses.
// FUNCTION: STARFLEETOP 0x007288b0
tSmartPtr<nSwitch::tAddress> tObjectDirectory::fn_slot14( tDataHandler *handler )
{
	typedef std::vector< tSmartPtr<tAddress> > iAddresses;
	typedef fn_00729480_pointer< iAddresses > iAddressesPtr;

	tSmartPtr<tAddress> address( new tAddress( f_c0, fn_slot25( (int32u)handler ), false ) );
	handler->fn_0071d0a0( address );

	// MATCH-ONLY: Lock returns its pointer through a hidden argument, as in 0x00728120.
	typedef fn_00728120_pointer< iAddresses >* (iJobs::*iAddressesLock)( fn_00728120_pointer< iAddresses >* );
	iJobs::iPtr (iJobs::*lock)() = &iJobs::Lock;
	fn_00728120_pointer< iAddresses > addresses = ( ( (iJobs&)f_fc ).*(iAddressesLock)lock )( &addresses );
	( (iAddressesPtr&)addresses )->push_back( address );
	( (iAddressesPtr&)addresses ).Done();
	return address;
}

// FUNCTION: STARFLEETOP 0x00728a90
void tObjectDirectory::fn_slot16( const tUniqueName& name, tDataHandler *handler )
{
	fn_slot30( (int32u)handler->fn_slot9().Get() );
	tSmartPtr<tAddress> result = fn_slot15( name, (int32u)handler, false, handler->fn_slot9().Get() );
	fn_00718510( fn_00716040( nLog::info, (int32u*)&name ) << " is made public under ", result.Get() ) << nLog::report;
}

// The casts name the callees by the classes that claim them. The first address is built and never
// used, as in the original.
// HYPOTHESIS: every instruction agrees. Two callees' names keep it short of exact: the evidence
// lists tOptex::tGuard's destructor (0x00429a18) under a library name too, and the map's insert
// (0x0072a490) under the name of another map, whose copy the original shares, folded.
// FUNCTION: STARFLEETOP 0x00728b90
tSmartPtr<nSwitch::tAddress> tObjectDirectory::fn_slot26( const tUniqueName& name, const tAddress& address )
{
	typedef std::map< tUniqueName, fn_00727a40_owner* > iNames;
	typedef tSingleAccessWrapper< iNames >::iPtr iNamesPtr;
	typedef tSingleAccessWrapper< std::vector< tDataHandler* > >::iPtr iHandlersPtr;

	bool isNew = false;
	tAddress unused;

	iJobs::iPtr names = ( (iJobs&)f_e4 ).Lock();
	fn_00727a40_owner*& entry = ( *( (iNamesPtr&)names ).operator->() )[name];
	if( !entry )
	{
		isNew = true;
		entry = new fn_00727a40_owner;
	}
	fn_00727a40_owner* pNameInfo = entry;

	if( ( (const fn_00717300_owner&)address ).fn_00717300() == ( (const fn_007226f0_owner&)f_c0 ).fn_007226f0() || ( (const fn_00717300_owner&)address ).fn_00717300() == -1 )
	{
		iJobs::iPtr handlers = ( (iJobs&)f_114 ).Lock();
		tDataHandler* object = ( (iHandlersPtr&)handlers )->begin()[( (const fn_00717300_owner&)address ).fn_00717440()];
		( (iHandlersPtr&)handlers ).Done();
		if( !object )
		{
			nException::tValidationFailed failed( "object", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 320 );
			failed.ReportException();
		}
		object->fn_0071d0a0( pNameInfo->fn_00727a40() );
	}

	tAddress oldAddress( *pNameInfo->fn_00727a40() );
	( (fn_00727680_owner*)pNameInfo )->fn_00727680( (int)&name );
	( (fn_00727690_owner*)pNameInfo )->fn_00727690( (int)&address );
	( (iNamesPtr&)names ).Done();

	if( !isNew )
		fn_slot28( oldAddress, pNameInfo );
	return static_cast<tAddress*>( pNameInfo->fn_00727a40() );
}

// The casts name the callees by the classes that claim them.
// HYPOTHESIS: every instruction agrees. The six calls of tOptex::tGuard's destructor (0x00429a18)
// alone keep it short of exact: the evidence lists that address under a library name too.
// FUNCTION: STARFLEETOP 0x00728f60
void tObjectDirectory::fn_slot28( const tAddress& address, fn_00727a40_owner* entry )
{
	typedef tSingleAccessWrapper< std::vector< tDataHandler* > >::iPtr iHandlersPtr;

	if( const_cast<tAddress&>( address ).fn_00717950() )
	{
		tConstSmartPtr<tAddress> current = entry->fn_00727a40();
		if( const_cast<tAddress*>( current.Get() )->fn_00717950() )
			fn_00718510( fn_00718510( nLog::warning, &address ) << " was replaced by ", current.Get() ) << " and it is temp? " <<nLog::report;

		iJobs::iPtr handlers = ( (iJobs&)f_114 ).Lock();
		tMessageCache* messageCache = dynamic_cast<tMessageCache*>( ( (iHandlersPtr&)handlers )->begin()[( (const fn_00717300_owner&)address ).fn_00717440()] );
		if( !messageCache )
		{
			nException::tValidationFailed failed( "messageCache", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 356 );
			failed.ReportException();
		}
		messageCache->fn_slot11( current );
		( (iHandlersPtr&)handlers ).Done();

		tSingleAccessWrapper< iMessages >::iPtr messages = messageCache->fn_0072dd20();
		for( iMessages::iterator it = messages->begin(); it != messages->end(); it++ )
		{
			const nDataStore::tStreamable* object = NULL;
			if( it->field_00 )
				object = (const nDataStore::tStreamable*)it->field_08;
			tSwitch::fn_00713b20()->fn_00714000( const_cast<tAddress*>( current.Get() ), it->field_04, object );
		}
		messages.Done();
	}
}

// The casts name the callees by the classes that claim them.
// HYPOTHESIS: the element types; the smart pointers' shared members go by the names the symbol table
// gives them, for tLanguageTag.
// FUNCTION: STARFLEETOP 0x00729260
void tObjectDirectory::fn_slot18( const tAddress& dest, int32 arg2, const nDataStore::tBuffer* arg3 )
{
	typedef fn_00729480_pointer< std::vector< tSmartPtr<tPacket> > > iPacketsPtr;

	if( !( ( (const fn_00717300_owner&)dest ).fn_00717300() == f_c0 || ( (const fn_00717300_owner&)dest ).fn_00717300() == -1 ) )
	{
		nException::tValidationFailed failed( "dest.GetSwitchID() == fLocalSwitchID || dest.GetSwitchID() == tAddress::kLocalSwitch", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 383 );
		failed.ReportException();
	}

	tSmartPtr<tPacket> packet( new tPacket( dest, arg2, arg3 ) );
	if( f_144 && ( (const fn_00717300_owner&)dest ).fn_00717440() != 0 )
	{
		iJobs::iPtr packets = ( (iJobs&)f_164 ).Lock();
		( (iPacketsPtr&)packets )->push_back( packet );
		( (iPacketsPtr&)packets ).Done();
		fn_00729480_budget( (const int*)this );
		fn_00729480_budget( (const int*)this );
		fn_00729480_budget( (const int*)this );
		fn_00729480_budget( (const int*)this );
		fn_00729480_budget( (const int*)this );
		fn_00729480_budget( (const int*)this );
	}
	else
		fn_slot17( packet.Get() );
}

// FUNCTION: STARFLEETOP 0x00729470 ??1?$tSmartPtr@VtLanguageTag@@@@QAE@XZ

// The casts name the callees by the classes that claim them.
// FUNCTION: STARFLEETOP 0x00729480
void tObjectDirectory::fn_slot17( tPacket* packet )
{
	typedef fn_00729480_pointer< std::vector< tDataHandler* > > iHandlersPtr;

	fn_00729480_budget( (const int*)packet );
	fn_00729480_budget( (const int*)packet );
	if( !( ( (const fn_00717300_owner&)packet->field_8 ).fn_00717300() == f_c0 || ( (const fn_00717300_owner&)packet->field_8 ).fn_00717300() == -1 ) )
	{
		nException::tValidationFailed failed( "packet->fAddress.GetSwitchID() == fLocalSwitchID || packet->fAddress.GetSwitchID() == tAddress::kLocalSwitch", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 405 );
		failed.ReportException();
	}

	// MATCH-ONLY: Lock returns its pointer through a hidden argument; written out here, it can build
	// the pointer class above in place.
	typedef iHandlersPtr* (iJobs::*iHandlersLock)( iHandlersPtr* );
	iJobs::iPtr (iJobs::*lock)() = &iJobs::Lock;
	iHandlersPtr handlers = ( ( (iJobs&)f_114 ).*(iHandlersLock)lock )( &handlers );
	if( !( ( (const fn_00717300_owner&)packet->field_8 ).fn_00717440() < ( (iHandlersPtr&)handlers )->size() ) )
	{
		nException::tValidationFailed failed( "packet->fAddress.GetObjectID() < pLocalObjectHandlers->size()", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 411 );
		failed.ReportException();
	}

	tDataHandler* dataHandler = ( *( (iHandlersPtr&)handlers ).operator->() )[( (const fn_00717300_owner&)packet->field_8 ).fn_00717440()];
	( (iHandlersPtr&)handlers ).Done();
	if( !dataHandler )
	{
		nException::tValidationFailed failed( "dataHandler", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 415 );
		failed.ReportException();
	}
	dataHandler->fn_slot6( (int32u)packet );
}

// FUNCTION: STARFLEETOP 0x00729690
void tObjectDirectory::fn_slot19( void )
{
	f_144 = true;
}

// FUNCTION: STARFLEETOP 0x007296a0
void tObjectDirectory::fn_slot20( void )
{
	fn_slot31();
	f_144 = false;
	fn_slot31();
}

// The casts name the callees by the classes that claim them.
// HYPOTHESIS: the element types; the smart pointers' shared members go by the names the symbol table
// gives them, for tLanguageTag.
// FUNCTION: STARFLEETOP 0x007296c0
void tObjectDirectory::fn_slot31( void )
{
	typedef std::vector< tSmartPtr<tLanguageTag> > iPackets;
	typedef fn_00729480_pointer< iPackets > iPacketsPtr;

	fn_00729480_budget( (const int*)this );
	fn_00729480_budget( (const int*)this );
	typedef fn_007296c0_pointer< iPackets >* (iJobs::*iOwnerLock)( fn_007296c0_pointer< iPackets >* );
	iJobs::iPtr (iJobs::*lock)() = &iJobs::Lock;
	fn_007296c0_pointer< iPackets > packets = ( ( (iJobs&)f_164 ).*(iOwnerLock)lock )( &packets );
	iPackets::iterator it = ( (iPacketsPtr&)packets )->begin();
	while( it != ( (iPacketsPtr&)packets )->end() )
	{
		fn_slot17( (tPacket*)it->Get() );
		( (iPacketsPtr&)packets )->erase( it );
	}
	( (iPacketsPtr&)packets ).Done();
	fn_00729480_budget( (const int*)this );
	fn_00729480_budget( (const int*)this );
	fn_00729480_budget( (const int*)this );
	fn_00729480_budget( (const int*)this );
	fn_00729480_budget( (const int*)this );
	fn_00729480_budget( (const int*)this );
	fn_00729480_budget( (const int*)this );
}

// The casts name the callees by the classes that claim them.
// HYPOTHESIS: every instruction agrees. The two calls of tOptex::tGuard's destructor (0x00429a18)
// alone keep it short of exact: the evidence lists that address under a library name too.
// FUNCTION: STARFLEETOP 0x00729840
fn_00727a40_owner* tObjectDirectory::fn_slot29( const tUniqueName& name )
{
	typedef std::map< tUniqueName, fn_00727a40_owner* > iNames;
	typedef fn_00729480_pointer< iNames > iNamesPtr;

	fn_00729480_budget( (const int*)this );
	fn_00729480_budget( (const int*)this );
	iJobs::iPtr names =( (iJobs&)f_e4 ).Lock();
	iNames::iterator it = ( (iNamesPtr&)names )->find( name );
	if( it != ( (iNamesPtr&)names )->end() )
	{
		return it->second;
	}
	else
	{
		return NULL;
	}
}

// The casts name the callees by the classes that claim them.
// HYPOTHESIS: every instruction agrees. The four calls of tOptex::tGuard's destructor (0x00429a18)
// alone keep it short of exact: the evidence lists that address under a library name too.
// FUNCTION: STARFLEETOP 0x007299b0
void tObjectDirectory::fn_slot22( int32u arg )
{
	typedef std::map< tUniqueName, fn_00727a40_owner* > iNames;
	typedef fn_007299b0_pointer< iNames > iNamesPtr;

	std::vector< int32u > closed;
	typedef fn_007296c0_pointer< iNames >* (iJobs::*iOwnerLock)( fn_007296c0_pointer< iNames >* );
	iJobs::iPtr (iJobs::*lock)() = &iJobs::Lock;
	fn_007296c0_pointer< iNames > names = ( ( (iJobs&)f_e4 ).*(iOwnerLock)lock )( &names );
	for( iNames::iterator it = ( (iNamesPtr&)names )->begin(); it != ( (iNamesPtr&)names )->end(); it++ )
	{
		fn_00727a40_owner* pNameInfo = it->second;
		if( !pNameInfo )
		{
			nException::tValidationFailed failed( "pNameInfo", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 500 );
			failed.ReportException();
		}

		if( ( (const fn_00717300_owner*)pNameInfo->fn_00727a40().operator->() )->fn_00717300() == arg )
			closed.push_back( (const int32u&)it );
		else
			pNameInfo->fn_00727890( arg );
	}

	for( std::vector< int32u >::iterator i = closed.begin(); i != closed.end(); i++ )
	{
		fn_slot27( ( (iNames::iterator&)*i )->second );
	}
	( (fn_00729480_pointer< iNames >&)names ).Done();
}

// FUNCTION: STARFLEETOP 0x00729c00
void tObjectDirectory::fn_slot27( fn_00727a40_owner* entry )
{
	tMessageCache* messageCache = new tMessageCache;
	fn_slot15( *(const tUniqueName*)( (fn_00727a30_owner*)entry )->fn_00727a30(), (int32u)messageCache, true, NULL );
	fn_00716040( nLog::info, (int32u*)( (fn_00727a30_owner*)entry )->fn_00727a30() ) << " closed" << nLog::report;
}

// Takes a handler that closes off the table and hands its name's entry to slot 27.
// The casts name the callees by the classes that claim them.
// MATCH-ONLY: the budget calls leave no code; with them the early return calls both pointers' Done
// (0x0072cae0) and the end expands it. The goto gives the end one copy of the handlers' destructor.
// FUNCTION: STARFLEETOP 0x00729cc0
void tObjectDirectory::fn_slot23( int32u *arg )
{
	tDataHandler* handler = (tDataHandler*)arg;
	typedef std::map< tUniqueName, fn_00727a40_owner* > iNames;
	typedef tSingleAccessWrapper< iNames >::iPtr iNamesPtr;
	typedef tSingleAccessWrapper< std::vector< tDataHandler* > >::iPtr iHandlersPtr;

	handler->fn_0071d170();

	// MATCH-ONLY: Lock returns its pointer through a hidden argument; written out here, it can build
	// the pointer class above in place.
	typedef fn_00729cc0_handlers* (iJobs::*iHandlersLock)( fn_00729cc0_handlers* );
	iJobs::iPtr (iJobs::*lock)() = &iJobs::Lock;
	fn_00729cc0_handlers handlers = ( ( (iJobs&)f_114 ).*(iHandlersLock)lock )( &handlers );
	for( int32u i = 0; i < ( (iHandlersPtr&)handlers )->size(); i++ )
	{
		if( ( (iHandlersPtr&)handlers )->begin()[i] == handler )
		{
			( (iHandlersPtr&)handlers )->begin()[i] = NULL;
			tAddress address( ( (const fn_007226f0_owner&)f_c0 ).fn_007226f0(), i, false );

			iJobs::iPtr names = ( (iJobs&)f_e4 ).Lock();
			for( iNames::iterator it = ( (fn_007299b0_pointer< iNames >&)names )->begin(); it != ( (fn_00729cc0_pointer< iNames >&)names )->end(); it++ )
			{
				fn_00727a40_owner* pNameInfo = it->second;
				if( !pNameInfo )
				{
					nException::tValidationFailed failed( "pNameInfo", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 571 );
					failed.ReportException();
				}

				if( pNameInfo->fn_00727a40()->fn_00718030( address ) )
				{
					fn_slot27( it->second );
					fn_0072a110_budget( (const int*)this );
					fn_00729480_budget( (const int*)this );
					return;
				}
			}
			( (iNamesPtr&)names ).Done();

			if( !fn_slot30( (int32u)&address ) )
				fn_00716040( nLog::warning << "tObjectDirectory::ObjectClosed called for ", handler->fn_slot8() ) << "(" << (const void*)handler << ") but it is not in any of the local caches" << nLog::report;
			goto done;
		}
	}
	fn_00716040( nLog::warning << "tObjectDirectory::ObjectClosed called for ", handler->fn_slot8() ) << "(" << (const void*)handler << ") but it is not in the local object list" << nLog::report;
done:
	;
}

// Takes an address off the list at +0xfc; false when the list does not hold it.
// The casts name the callees by the classes that claim them.
// FUNCTION: STARFLEETOP 0x0072a110
bool tObjectDirectory::fn_slot30( int32u arg )
{
	typedef std::vector< fn_0072a110_elem > iAddresses;
	typedef fn_00729480_pointer< iAddresses > iAddressesPtr;

	iJobs::iPtr addresses = ( (iJobs&)f_fc ).Lock();
	for( iAddresses::iterator it = ( (iAddressesPtr&)addresses )->begin(); it != ( (iAddressesPtr&)addresses )->end(); it++ )
	{
		if( it->Get()->fn_00718030( *(const tAddress*)arg ) )
		{
			( (iAddressesPtr&)addresses )->erase( it );
			return true;
		}
	}
	( (fn_0072a110_pointer&)addresses ).Done();
	fn_0072a110_budget( (const int*)this );
	fn_0072a110_budget( (const int*)this );
	fn_0072a110_budget( (const int*)this );
	fn_0072a110_budget( (const int*)this );
	fn_0072a110_budget( (const int*)this );
	fn_00729480_budget( (const int*)this );
	return false;
}

// FUNCTION: STARFLEETOP 0x0072a2c0
tSmartPtr<nSwitch::tAddress> tObjectDirectory::fn_slot24( void )
{
	return f_e0;
}

// MATCH-ONLY: validate( false ) written out with the original's path and line, as other units do.
// FUNCTION: STARFLEETOP 0x0072a2f0
void tObjectDirectory::fn_slot5( int32u arg1, int32u arg2 )
{
	nException::tValidationFailed failed( "false", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 635 );
	failed.ReportException();
}
}

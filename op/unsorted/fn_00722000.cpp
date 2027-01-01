// Unit:      unsorted/fn_00722000.cpp
// Functions: 0x00722040 to 0x00722840, 26 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "Common/Thread/Thread.h"
#include "Switch/SwitchDirectory.h"
#include "Common/SmartPtr.h"
#include "unsorted/tLanguageTag.h"
#include "unsorted/fn_00714cb0_elem.h"
#include "unsorted/fn_00722760_scalar.h"
#include <set>
#include <string>
#include <utility>

// MATCH-ONLY: declares operator delete as not throwing, which the destructors below rely on.
#include <new>

// FUNCTION: STARFLEETOP 0x00720d40 ??1?$pair@$$CBW4eType@tLanguageTag@@V?$tSmartPtr@VtLanguageTag@@@@@std@@QAE@XZ

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the SDK defines tOptex's destructor and Leave inline; the unit expands both.
inline tOptex::~tOptex()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

inline void tOptex::Leave()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections) {
			::LeaveCriticalSection(&fpSharedInfo->fCriticalSection);
		} else {
			--fpSharedInfo->fRecurseCount;
			if (fpSharedInfo->fRecurseCount > 0) {
				::InterlockedDecrement(&fpSharedInfo->fLockCount);
			} else {
				fpSharedInfo->fThreadId = 0;
				if (::InterlockedDecrement(&fpSharedInfo->fLockCount) > 0)
					::SetEvent(fEvent);
			}
		}
	}
}

#include "Common/MemberCallback.h"
#include "unsorted/tJobManager.h"

// HYPOTHESIS: operator() is slot 2, as for the instance at 0x007185e0.
// FUNCTION: STARFLEETOP 0x00722040
void tMemberCallback<tJobManager,long>::operator()( long result )
{
	( fpMemberClass->*fpMemberFunction )( result );
}

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00722050
template<> tSmartPtr<tLanguageTag>::tSmartPtr( const tSmartPtr<tLanguageTag>& copy ) :
	tConstSmartPtr<tLanguageTag>( copy )
{
}

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
class fn_00722070_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_00722070_owner
{
public:
	~fn_00722070_owner();

	tOptex fOptex;
	int f14;
	fn_00722070_node* f18;
};

// FUNCTION: STARFLEETOP 0x00722070
fn_00722070_owner::~fn_00722070_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
#include "unsorted/fn_007221c0_owner.h"
















// FUNCTION: STARFLEETOP 0x007221c0
fn_007221c0_owner::~fn_007221c0_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

// The class is in unsorted/fn_00722310_elem.h; empty lines keep the line numbers.
#include "unsorted/fn_00722310_elem.h"








// MATCH-ONLY: the library's _Inc (<xtree>) as an inline specialization, so that the copy below
// expands it; the header's own is defined out of the class and stays a call.
template<> inline void fn_00722310_tree::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}

// HYPOTHESIS: the library's std::_Distance over the iterators of a tree of 0x8-byte values.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x00722310
template<> void _Distance( set<fn_00722310_elem>::iterator _F, set<fn_00722310_elem>::iterator _L, unsigned int& _N )
{
	for ( ; _F != _L; ++_F )
		++_N;
}
}

// HYPOTHESIS: the element of these two library copies is a smart pointer to a class whose AddRef
// and Release are tRefCount's; the class is not recovered.
// MATCH-ONLY: the SDK's smart pointer assignment, which the original expands; SmartPtr.h only
// declares it.
template<>
inline tRefCount* tSmartPtr<tRefCount>::operator=( tRefCount* pPtr )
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
template<>
inline tSmartPtr<tRefCount>& tSmartPtr<tRefCount>::operator=( const tSmartPtr<tRefCount>& copy )
{
	operator=( copy.fObject );
	return *this;
}

// MATCH-ONLY: written as specializations so the copies' bodies sit in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x00722370
template<> void fill( tSmartPtr<tRefCount>* _F, tSmartPtr<tRefCount>* _L, const tSmartPtr<tRefCount>& _X )
{
	for ( ; _F != _L; ++_F )
		*_F = _X;
}

// FUNCTION: STARFLEETOP 0x007223c0
template<> tSmartPtr<tRefCount>* copy_backward( tSmartPtr<tRefCount>* _F, tSmartPtr<tRefCount>* _L, tSmartPtr<tRefCount>* _X )
{
	while ( _F != _L )
		*--_X = *--_L;
	return _X;
}
}

#include "unsorted/fn_00720b30_ptr.h"

namespace std
{
// FUNCTION: STARFLEETOP 0x00722420
template<> void _Construct( fn_00720b30_ptr* _P, const fn_00720b30_ptr& _V )
{
	new( (void*)_P ) fn_00720b30_ptr( _V );
}

// FUNCTION: STARFLEETOP 0x00722470
template<> inline void _Construct( pair<const tLanguageTag::eType, tSmartPtr<tLanguageTag> >* _P, const pair<const tLanguageTag::eType, tSmartPtr<tLanguageTag> >& _V )
{
	// MATCH-ONLY: copied as a pair of the base pointer, whose copy the original expands; the
	// derived pointer's own (0x00722050) would stay a call.
	typedef pair<const tLanguageTag::eType, tConstSmartPtr<tLanguageTag> > tBasePair;
	new( (void*)_P ) tBasePair( *(const tBasePair*)&_V );
}
}

#include "unsorted/tDelayedResult.h"







// FUNCTION: STARFLEETOP 0x007224c0
// FUNCTION: STARFLEETOP 0x007224e0
template<>
tDelayedResult<std::string>::~tDelayedResult()
{
}





// MATCH-ONLY: declared before the instantiations below use them; defined at 0x00722740 and
// 0x00722790.
template<>
inline tInterlockedType< unsigned long >::tInterlockedType( const unsigned long& value );
template<>
inline tInterlockedType< nSwitch::tSwitchDirectory::eShutdownMode >::tInterlockedType( const nSwitch::tSwitchDirectory::eShutdownMode& value );

// MATCH-ONLY: serves the two tInterlockedScalar deleting destructors; each explicit
// specialization gives the claim a destructor definition in this unit, inline as for 0x005d8ec8.
// FUNCTION: STARFLEETOP 0x00722560
template<>
inline tInterlockedScalar< unsigned long >::~tInterlockedScalar()
{
}

// MATCH-ONLY: the explicit instantiation makes this unit emit the deleting destructor.
template class tInterlockedScalar< unsigned long >;

// MATCH-ONLY: as above, for the eShutdownMode instance.
// FUNCTION: STARFLEETOP 0x00722580
// FUNCTION: STARFLEETOP 0x00721d50
template<>
inline tInterlockedScalar< nSwitch::tSwitchDirectory::eShutdownMode >::~tInterlockedScalar()
{
}

// MATCH-ONLY: the explicit instantiation makes this unit emit the deleting destructor.
template class tInterlockedScalar< nSwitch::tSwitchDirectory::eShutdownMode >;

#include "unsorted/fn_007225a0_object.h"






// MATCH-ONLY: the scalar deleting destructor is written out as a member.
// FUNCTION: STARFLEETOP 0x007225a0
fn_007225a0_object* fn_007225a0_object::fn_007225a0( unsigned char flags )
{
	typedef std::pair<const tLanguageTag::eType, tSmartPtr<tLanguageTag> > tPair;
	((tPair*)this)->~pair();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// The class is in unsorted/fn_007225c0_tree.h; empty lines keep the line numbers.
#include "unsorted/fn_007225c0_tree.h"















































// The tree's destructor.
// FUNCTION: STARFLEETOP 0x007225c0
void fn_007225c0_tree::fn_007225c0()
{
	destroy();
}

#include <vector>
#include "unsorted/fn_005d8703_ptr.h"

// MATCH-ONLY: the elements are destroyed by the pointer's destructor that the linker shares
// (0x005d8703).
template<> inline void std::vector< tSmartPtr<tLanguageTag> >::_Destroy( iterator _F, iterator _L )
{
	for( ; _F != _L; ++_F )
		( (fn_005d8703_ptr*)_F )->fn_005d8703_ptr::~fn_005d8703_ptr();
}

// MATCH-ONLY: the library's destructor written as an inline specialization, so that the claim has
// a definition in this unit.
// FUNCTION: STARFLEETOP 0x00722690
template<> inline std::vector< tSmartPtr<tLanguageTag> >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above.
#pragma inline_depth(0)
void fn_emit_00722690( std::vector< tSmartPtr<tLanguageTag> >* pointer )
{
	typedef std::vector< tSmartPtr<tLanguageTag> > tVector;
	pointer->tVector::~tVector();
}
#pragma inline_depth()

// MATCH-ONLY: the tInterlockedType constructors are written as explicit specializations, so that
// each claim has a definition of its own in this unit. They are inline, as the template's own is,
// so that every unit's copy is of one kind; the explicit instantiations make this unit emit them.
// FUNCTION: STARFLEETOP 0x007226d0
template<>
inline tInterlockedType< long >::tInterlockedType( const long& value )
{
	fValue = value;
}

template class tInterlockedType< long >;

#include "unsorted/fn_007226f0_owner.h"

// FUNCTION: STARFLEETOP 0x007226f0
long fn_007226f0_owner::fn_007226f0() const
{
	tResourceGuard::tGuard guard( fResourceGuard );
	return fValue;
}

// MATCH-ONLY: written as an inline specialization so that the claim has a definition in this unit;
// the explicit instantiation makes the unit emit it.
// FUNCTION: STARFLEETOP 0x00722720
template<>
inline tConstSmartPtr< fn_00714cb0_elem >::tConstSmartPtr( const fn_00714cb0_elem* pObject ) :
	fObject( const_cast< fn_00714cb0_elem* >( pObject ) )
{
	if( fObject )
	{
		fObject->AddRef();
	}
}

template class tConstSmartPtr< fn_00714cb0_elem >;

// FUNCTION: STARFLEETOP 0x00722740
template<>
inline tInterlockedType< unsigned long >::tInterlockedType( const unsigned long& value )
{
	fValue = value;
}

template class tInterlockedType< unsigned long >;

// The <long> instance, which the original shares with the shutdown mode's scalar.
// FUNCTION: STARFLEETOP 0x00722760
template<> long tInterlockedType<long>::SetVal( const long& newValue )
{
	long& value = GetVal();
	if( value != newValue )
	{
		long prevValue = value;
		value = newValue;
		OnValChanged( newValue, prevValue );
	}

	return value;
}

// FUNCTION: STARFLEETOP 0x00722790
template<>
inline tInterlockedType< nSwitch::tSwitchDirectory::eShutdownMode >::tInterlockedType( const nSwitch::tSwitchDirectory::eShutdownMode& value )
{
	fValue = value;
}

template class tInterlockedType< nSwitch::tSwitchDirectory::eShutdownMode >;

// The smart pointer's constructor from a plain pointer (SmartPtr.h).
// MATCH-ONLY: written as an inline specialization so that the claim has a definition in this unit.
// FUNCTION: STARFLEETOP 0x007227b0
template<>
inline tConstSmartPtr<tLanguageTag>::tConstSmartPtr( const tLanguageTag* pObject ) :
	fObject( const_cast< tLanguageTag* >( pObject ) )
{
	if( fObject )
	{
		fObject->AddRef();
	}
}

// MATCH-ONLY: never called; makes VC6 emit the constructor above.
#pragma inline_depth(0)
void fn_007227b0_use( void* memory, const tLanguageTag* pObject )
{
	new( memory ) tConstSmartPtr<tLanguageTag>( pObject );
}
#pragma inline_depth()

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00722820
void fn_00722820()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00722830
void fn_00722830()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00722840
void fn_00722840()
{
	atexit(fn_004bd431);
}

// MATCH-ONLY: makes VC6 emit the _Construct, which is inline as every other unit has it, out of line.
#pragma inline_depth( 0 )
void fn_emit_00722470( std::pair<const tLanguageTag::eType, tSmartPtr<tLanguageTag> >* value ) { std::_Construct( value, *value ); }
#pragma inline_depth()

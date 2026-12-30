// Unit:      unsorted/nSwitch__tObjectDirectory.cpp
// Functions: 0x00727a90 to 0x00727d20, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)
#define INTERLOCKED_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: 0x005d8ee4, claimed in unsorted/fn_005D8000.cpp
#define INTERLOCKED_OUT_OF_LINE_TYPE_CONSTRUCTOR	// MATCH-ONLY: the constructor below calls the <bool> one (0x005d8ef2)
#define SINGLE_ACCESS_WRAPPER_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: claimed in unsorted/fn_0072C000.cpp

// MATCH-ONLY: the types the wrappers' destructors are claimed with; Switch/ObjectDirectory.h has the
// directory's own.
#include "Common/BaseTypes.h"
#include "unsorted/fn_0072c080_pointee.h"
#include "unsorted/fn_0072c2d0_elem.h"
#include "unsorted/fn_0072c5a0_elem.h"
#include "unsorted/fn_0072c6f0_vector.h"
#include "Common/Thread/Thread.h"

// MATCH-ONLY: the interlocked value at +0xc0, tInterlockedScalar<long> without its destructor: the
// shared body the original calls for it is claimed as the base's (0x0071d340).
template<> tInterlockedType<long>::~tInterlockedType();
class fn_00727d20_value : public tInterlockedType<long>
{
public:
	fn_00727d20_value( long value ) : tInterlockedType<long>( value ) {}
};
#define OBJECT_DIRECTORY_C0 fn_00727d20_value
#define OBJECT_DIRECTORY_E4 fn_0072c080_pointee
#define OBJECT_DIRECTORY_FC std::vector< fn_0072c2d0_elem >
#define OBJECT_DIRECTORY_114 std::vector< int16u >
#define OBJECT_DIRECTORY_12C std::vector< fn_0072c5a0_elem >
#define OBJECT_DIRECTORY_164 fn_0072c6f0_vector
#include "Switch/ObjectDirectory.h"
#include "unsorted/fn_0042a0e4_guard.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_00723c60_owner.h"
#include "unsorted/fn_00725570_owner.h"
#include "unsorted/fn_00725a90_owner.h"
#include "unsorted/fn_00727a40_owner.h"
#include "unsorted/fn_0072a580_tree.h"
#include "unsorted/fn_0072d150_type.h"
#include "unsorted/fn_0072d170_type.h"
#include "unsorted/fn_0072d1c0_type.h"
#include "unsorted/nSwitch__tMessageCache.h"
#include "unsorted/tJobManager.h"

#include <list>

// MATCH-ONLY: Thread.h's constructor, which the original expands for a long.
template<> inline tInterlockedType<long>::tInterlockedType( const long& value )
{
	fValue = value;
}

// MATCH-ONLY: the SDK's wrapper and smart pointer constructors, defined here because their
// headers only declare them; the original inlines them.
template< typename tPtrType >
inline tSingleAccessWrapper<tPtrType>::tSingleAccessWrapper() :
	fpPointer( NULL ),
	fPointerOptex( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() )
{
}

template< typename tPtrType >
inline tSingleAccessWrapper<tPtrType>::tSingleAccessWrapper( tPtrType* pointer ) :
	fpPointer( pointer ),
	fPointerOptex( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() )
{
}

template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

// MATCH-ONLY: these two leave no code. Their calls take shares of VC6's inline budget, so that the
// constructor expands the destructor of the first address slot 14 returns and calls that of the
// second (0x00579eca), as in the original; what used that budget is not recovered.
inline int fn_00727a90_budget( const int* p )
{
	return p[0];
}

inline int fn_00727a90_large_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4] + p[5] * p[6] + p[7] + p[8] * p[9] + p[10] * p[11];
}

// MATCH-ONLY: the wrapper whose Lock (0x0071bcf0) and Done (0x0072cae0) the original shares, folded,
// with the directory's own wrappers.
typedef tSingleAccessWrapper< std::list< tJobManager::tJob > > iJobs;

// MATCH-ONLY: the map's iterator step, by the copy the original calls.
template<> inline void std::map< nSwitch::tUniqueName, fn_00727a40_owner* >::_Imp::iterator::_Inc()
{
	( (fn_00725570_owner*)this )->fn_00725570();
}

// MATCH-ONLY: the SDK's access pointer where the original calls the guard's constructor (0x0042a0e4)
// and destructor (0x00429a18), in operator-> and in the Done it expands.
template< typename tnPtrType >
class fn_00727d20_pointer
{
public:
	__forceinline tnPtrType* operator->()
	{
		fn_0042a0e4_guard lock( (tOptex*)fAccess );
		return fPointer;
	}
	__forceinline void Done()
	{
		fn_0042a0e4_guard lock( (tOptex*)fAccess );
		if( fPointer != NULL )
		{
			fPointerGuard->fPointerOptex.Leave();
			fPointer = NULL;
		}
	}

private:
	struct tWrapper
	{
		tnPtrType*		fpPointer;
		mutable tOptex	fPointerOptex;
	};

	int32u			fAccess[ sizeof( tOptex ) / 4 ];
	tnPtrType*		fPointer;
	const tWrapper*	fPointerGuard;
};

// MATCH-ONLY: the names' pointer: Lock returns it through a hidden argument, written out here so that
// it is built in place, and its destructor is called by the name it is claimed with (0x00723c60).
class fn_00727d20_names : public fn_00727d20_pointer< std::map< nSwitch::tUniqueName, fn_00727a40_owner* > >
{
public:
	typedef void* (iJobs::*tLock)( void* result );

	__forceinline fn_00727d20_names( iJobs& wrapper )
	{
		tLock lock = (tLock)(iJobs::iPtr (iJobs::*)())&iJobs::Lock;
		( wrapper.*lock )( this );
	}

	__forceinline ~fn_00727d20_names()
	{
		( (fn_00723c60_owner*)this )->fn_00723c60_owner::~fn_00723c60_owner();
	}
};

// MATCH-ONLY: the SDK's tSingleAccessWrapper::Delete, which the original expands. Each names the
// deleting destructor its pointer goes to by the class that claims it.
template<> __forceinline void tSingleAccessWrapper< OBJECT_DIRECTORY_E4 >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer != NULL )
	{
		fn_0072d150_type* pointer = (fn_0072d150_type*)fpPointer;
		pointer ? pointer->fn_0072d150( 1 ) : 0;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

template<> __forceinline void tSingleAccessWrapper< OBJECT_DIRECTORY_FC >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer != NULL )
	{
		fn_0072d170_type* pointer = (fn_0072d170_type*)fpPointer;
		pointer ? pointer->fn_0072d170( 1 ) : 0;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

template<> __forceinline void tSingleAccessWrapper< OBJECT_DIRECTORY_114 >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer != NULL )
	{
		delete (std::vector< tJobManager::tJobCategory >*)fpPointer;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

template<> __forceinline void tSingleAccessWrapper< OBJECT_DIRECTORY_12C >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer != NULL )
	{
		fn_00725a90_owner* pointer = (fn_00725a90_owner*)fpPointer;
		pointer ? pointer->fn_00725a30( 1 ) : 0;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

template<> __forceinline void tSingleAccessWrapper< OBJECT_DIRECTORY_164 >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer != NULL )
	{
		fn_0072d1c0_type* pointer = (fn_0072d1c0_type*)fpPointer;
		pointer ? pointer->fn_0072d1c0( 1 ) : 0;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

namespace nSwitch
{

// HYPOTHESIS: the element types of the containers. The map's follow from its 0x44-byte nodes;
// the vectors hold 4-byte words.
// FUNCTION: STARFLEETOP 0x00727a90
tObjectDirectory::tObjectDirectory( tDataHandler *owner )
	: f_c0( -1 ),
	f_e4( (OBJECT_DIRECTORY_E4*)new std::map< tUniqueName, fn_00727a40_owner* > ),
	f_fc( (OBJECT_DIRECTORY_FC*)new std::vector< int32u > ),
	f_114( (OBJECT_DIRECTORY_114*)new std::vector< int32u > ),
	f_144( false ),
	f_164( (OBJECT_DIRECTORY_164*)new std::vector< int32u > )
{
	fn_00727a90_budget( (const int*)this );
	fn_slot14( owner );
	fn_00727a90_large_budget( (const int*)this );
	// MATCH-ONLY: f_bc = fn_slot14( this ); the cast is Get(), whose expansion would use budget too.
	f_bc = *(tAddress* const*)&(const tSmartPtr<tAddress>&)fn_slot14( this );
}

// FUNCTION: STARFLEETOP 0x00727d00
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tObjectDirectory* tObjectDirectory::scalar_deleting_destructor( unsigned char flags )
{
	this->tObjectDirectory::~tObjectDirectory();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// The casts name the callees by the classes that claim them.
// HYPOTHESIS: every byte agrees; the one difference is the name of the callee 0x00702d80, claimed as
// tRefCount's destructor, which a library match in the evidence gives to another class.
// FUNCTION: STARFLEETOP 0x00727d20
tObjectDirectory::~tObjectDirectory()
{
	typedef std::map< tUniqueName, fn_00727a40_owner* > iNames;
	typedef std::vector< tDataHandler* > iHandlers;
	typedef fn_00727d20_pointer< iHandlers > iHandlersPtr;

	tObjectDirectory::fn_slot23( (int32u*)(tDataHandler*)this );
	f_12c.Delete();
	f_fc.Delete();

	fn_00727d20_names names( (iJobs&)f_e4 );
	// MATCH-ONLY: through a pointer, because VC6 expands a plain call of begin(); the hidden argument
	// is written out, so that the result is built in place.
	typedef void (fn_006dc5c0_tree::*tBegin)( iNames::iterator* result );
	tBegin begin = (tBegin)(fn_006dc5c0_tree::iterator (fn_006dc5c0_tree::*)())&fn_006dc5c0_tree::begin;
	iNames::iterator it;
	for( ( ( (fn_006dc5c0_tree*)names.operator->() )->*begin )( &it ); it != names->end(); it++ )
	{
		delete it->second;
	}
	( (fn_0072a580_tree*)names.operator->() )->fn_0072a580();
	names.Done();
	f_e4.Delete();

	iJobs::iPtr handlers = ( (iJobs&)f_114 ).Lock();
	for( iHandlers::iterator i = ( (iHandlersPtr&)handlers )->begin(); i != ( (iHandlersPtr&)handlers )->end(); ++i )
	{
		tMessageCache* messageCache = dynamic_cast<tMessageCache*>( *i );
		if( messageCache )
		{
			messageCache->fn_0071d170();
			delete messageCache;
		}
		*i = NULL;
	}
	( (iHandlersPtr&)handlers ).Done();
	// MATCH-ONLY: these leave no code. They use up VC6's inline budget, so that the calls the original
	// keeps from here on (0x0071c710, 0x00579eca) stay calls; what used that budget is not recovered.
	fn_00727a90_large_budget( (const int*)this );
	fn_00727a90_large_budget( (const int*)this );
	fn_00727a90_large_budget( (const int*)this );
	fn_00727a90_large_budget( (const int*)this );
	fn_00727a90_large_budget( (const int*)this );
	fn_00727a90_large_budget( (const int*)this );
	fn_00727a90_large_budget( (const int*)this );
	fn_00727a90_large_budget( (const int*)this );
	fn_00727a90_large_budget( (const int*)this );
	f_114.Delete();
	f_164.Delete();
}

};

// The adjustor thunk for the tRefCount base, which the compiler writes with the vftable.
// FUNCTION: STARFLEETOP 0x0072d4d0 ??_EtObjectDirectory@nSwitch@@WLE@AEPAXI@Z

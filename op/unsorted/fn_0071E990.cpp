// Unit:      unsorted/fn_0071E990.cpp
// Functions: 0x0071e990 to 0x0071eb90, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define INTERLOCKED_OUT_OF_LINE_TYPE_CONSTRUCTOR	// MATCH-ONLY: 0x0071eb90 calls the <bool> constructor (0x005d8ef2)
#define INTERLOCKED_OUT_OF_LINE_SET_VAL	// MATCH-ONLY: 0x0071eb90 calls the <bool> SetVal (0x005d8f37)
#define OPTEX_OUT_OF_LINE_CONSTRUCTOR	// MATCH-ONLY: 0x0071eb90 calls tOptex's constructor (0x007212c0)
#define TLANGUAGETAG_OWN_SMART_POINTER	// MATCH-ONLY: the smart pointer of tLanguageTag is specialized below
#define INTERLOCKED_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: 0x005d8ee4, claimed in unsorted/fn_005D8000.cpp
#include <list>

#include "Common/SmartPtr.h"
#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// The SDK's inline copy constructor, which the header only declares.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

// HYPOTHESIS: neither the class of this member nor that of the object it takes is known; the bytes
// show only that the object starts with its tRefCount.
class fn_0071e990_class
{
public:
	void fn_0071e990( tSmartPtr< tRefCount > object );
	void fn_0071ea00( tSmartPtr< tRefCount > object );

	// HYPOTHESIS: what the first 0xc bytes hold is not known; 0x0071ea00 uses only the list.
	int32 field_00;
	int32 field_04;
	int32 field_08;
	std::list< tSmartPtr< tRefCount > > field_0c;
};

// FUNCTION: STARFLEETOP 0x0071e990
void fn_0071e990_class::fn_0071e990( tSmartPtr< tRefCount > object )
{
	fn_0071ea00( object );
}

// Takes the object out of the list, if it is there.
// FUNCTION: STARFLEETOP 0x0071ea00
void fn_0071e990_class::fn_0071ea00( tSmartPtr< tRefCount > object )
{
	std::list< tSmartPtr< tRefCount > >::iterator found = field_0c.begin();
	while( found != field_0c.end() && (*found).Get() != object.Get() )
	{
		++found;
	}

	if( found != field_0c.end() )
	{
		field_0c.erase( found );
	}
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0071eac0 is not defined in a unit yet.
void fn_0071eac0();

// FUNCTION: STARFLEETOP 0x0071eab0
void fn_0071eab0()
{
	atexit(fn_0071eac0);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdb4; its name is not known.
// FUNCTION: STARFLEETOP 0x0071eaf0
// FUNCTION: STARFLEETOP 0x0071eae0
fn_0074d8ad_Object g_00c7fdb4;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0071eb60
void fn_0071eb60()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0071eb70
void fn_0071eb70()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0071eb80
void fn_0071eb80()
{
	atexit(fn_004bd431);
}

#include <list>
#include <map>
#include <new>
#include <vector>

#include "Common/MemberCallback.h"
#include "Common/SmartPtr.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Thread/Thread.h"
#include "Switch/SwitchDirectory.h"
#include "unsorted/MapObject.h"
#include "unsorted/fn_0042a0e4_guard.h"
#include "unsorted/fn_00714cb0_elem.h"
#include "unsorted/sfcstreams.h"
#include "unsorted/tJobManager.h"
#include "unsorted/tLanguageTag.h"

// The SDK's inline members, which the headers only declare.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}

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

// MATCH-ONLY: the linker shares one body (0x007227b0) between the smart pointers whose object
// starts with its tRefCount, and the symbol table names it for tLanguageTag, as it does their
// destructor (0x00729470). The class is specialized with only those two members, so that both stay
// calls; the constructor of the default pipe's pointer below calls the first by that name.
template<> class tConstSmartPtr<tLanguageTag>
{
public:
	tConstSmartPtr( const tLanguageTag* pObject );
	~tConstSmartPtr();

protected:
	tLanguageTag* fObject;
};

template<> class tSmartPtr<tLanguageTag> : public tConstSmartPtr<tLanguageTag>
{
public:
	tSmartPtr( tLanguageTag* pObject ) : tConstSmartPtr<tLanguageTag>( pObject ) {}
	~tSmartPtr();
};

typedef tConstSmartPtr<tLanguageTag> fn_007227b0_ptr;

template<> inline tConstSmartPtr<nSwitch::tInterSwitchConnection>::tConstSmartPtr( const nSwitch::tInterSwitchConnection* pObject )
{
	( (fn_007227b0_ptr*)this )->fn_007227b0_ptr::tConstSmartPtr( (const tLanguageTag*)pObject );
}

// MATCH-ONLY: the library's push_back, whose single-element insert (0x00720d50) the original calls;
// VC6 would expand the library's own here. No symbol names the insert, so it is a member of a
// class that adds nothing to the vector.
class fn_00720d50_vector : public std::vector< tSmartPtr<nSwitch::tInterSwitchConnection> >
{
public:
	iterator fn_00720d50( iterator _P, const tSmartPtr<nSwitch::tInterSwitchConnection>& _X );
	void push_back( const tSmartPtr<nSwitch::tInterSwitchConnection>& _X )
	{
		fn_00720d50( end(), _X );
	}
};

// MATCH-ONLY: the pipe list's Lock and its pointer's Done are bodies the linker shares; the symbol
// table names them for the job manager's list.
typedef std::list< tJobManager::tJob > fn_0071bcf0_list;
typedef tSingleAccessWrapper< fn_0071bcf0_list > fn_0071bcf0_wrapper;

template<> inline fn_0071bcf0_list* tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::operator->()
{
	fn_0042a0e4_guard lock( &fAccess );
	return fPointer;
}

// MATCH-ONLY: the connection's slot 1 (vfunction2) with its first argument, the pointer to this object, under
// the name of the shared constructor (0x007227b0).
class fn_0071eb90_connection
{
public:
	virtual void vfunction0();
	virtual void vfunction2( tConstSmartPtr<tLanguageTag> param_1, int param_2 );
};

// FUNCTION: STARFLEETOP 0x0071eb90
nSwitch::tSwitchDirectory::tSwitchDirectory( tSmartPtr< fn_00714cb0_elem > objectDirectory, tSmartPtr< tInterSwitchConnection > defaultPipe ) :
	field_10( 0 ),
	field_30( -1 ),
	field_50( objectDirectory.Get() ),
	fpDefaultPipe( defaultPipe.Get() ),
	field_58( new PipeList ),
	field_70( 0 ),
	fCentralSwitch( false )
{
	field_08 = new tMemberCallback<tSwitchDirectory,long>( this, &tSwitchDirectory::fn_00720250 );
	field_0c = new tMemberCallback<tSwitchDirectory,long>( this, &tSwitchDirectory::fn_0071ff00 );
	field_d0.SetPointer( new std::map< char, eMapObjectType > );

	if( !fpDefaultPipe.Get() )
	{
		fCentralSwitch = true;
		fn_0071bcf0_wrapper::iPtr pipes = ( (fn_0071bcf0_wrapper&)field_58 ).Lock();
		( (fn_00720d50_vector*)(void*)pipes.operator->() )->push_back( (const tSmartPtr< tInterSwitchConnection >&)(const tSmartPtr< tLanguageTag >&)tSmartPtr< tLanguageTag >( 0 ) );
		field_30 = field_70++;
	}
	else
	{
		// MATCH-ONLY: the smart pointer's access is folded with tSFCStream::mGetVersionNumber
		// (0x006d2800), the name the linked program's call has.
		( (fn_0071eb90_connection*)( (tSFCStream*)&fpDefaultPipe )->mGetVersionNumber() )->vfunction2( (tLanguageTag*)this, 0 );
		fpDefaultPipe.Get()->vfunction7();
	}
}

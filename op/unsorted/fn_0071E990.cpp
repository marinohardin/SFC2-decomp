// Unit:      unsorted/fn_0071E990.cpp
// Functions: 0x0071e990 to 0x0071eb90, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define OPTEX_OUT_OF_LINE_CONSTRUCTOR	// MATCH-ONLY: 0x0071eb90 calls tOptex's constructor (0x007212c0)

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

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
// starts with its tRefCount, and the symbol table names it for tLanguageTag; the two constructors
// below call it by that name.
typedef tConstSmartPtr<tLanguageTag> fn_007227b0_ptr;
template<> tConstSmartPtr<tLanguageTag>::tConstSmartPtr( const tLanguageTag* pObject );

template<> inline tConstSmartPtr<nSwitch::tInterSwitchConnection>::tConstSmartPtr( const nSwitch::tInterSwitchConnection* pObject )
{
	( (fn_007227b0_ptr*)this )->fn_007227b0_ptr::tConstSmartPtr( (const tLanguageTag*)pObject );
}

template<> inline tConstSmartPtr<nSwitch::tSwitchDirectory>::tConstSmartPtr( const nSwitch::tSwitchDirectory* pObject )
{
	( (fn_007227b0_ptr*)this )->fn_007227b0_ptr::tConstSmartPtr( (const tLanguageTag*)pObject );
}

// MATCH-ONLY: the pipe list's Lock and its pointer's Done are bodies the linker shares; the symbol
// table names them for the job manager's list.
typedef std::list< tJobManager::tJob > fn_0071bcf0_list;
typedef tSingleAccessWrapper< fn_0071bcf0_list > fn_0071bcf0_wrapper;

template<> inline fn_0071bcf0_list* tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::operator->()
{
	fn_0042a0e4_guard lock( &fAccess );
	return fPointer;
}

// HYPOTHESIS: 0x14 bytes: a map, whose tree's constructor the symbol table names at 0x00720fd0 for
// these types, and four bytes the constructor below leaves unset.
namespace nSwitch { class tSwitchDirectory::fn_0071eb90_map : public std::map< char, eMapObjectType >
{
public:
	int32 field_10;
};

}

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
	field_d0.SetPointer( new fn_0071eb90_map );

	if( !fpDefaultPipe.Get() )
	{
		fCentralSwitch = true;
		fn_0071bcf0_wrapper::iPtr pipes = ( (fn_0071bcf0_wrapper&)field_58 ).Lock();
		( (PipeList*)(void*)pipes.operator->() )->push_back( tSmartPtr< tInterSwitchConnection >( 0 ) );
		field_30 = field_70++;
	}
	else
	{
		// MATCH-ONLY: the smart pointer's access is folded with tSFCStream::mGetVersionNumber
		// (0x006d2800), the name the linked program's call has.
		( (tInterSwitchConnection*)( (tSFCStream*)&fpDefaultPipe )->mGetVersionNumber() )->vfunction2( this, 0 );
		fpDefaultPipe.Get()->vfunction7();
	}
}

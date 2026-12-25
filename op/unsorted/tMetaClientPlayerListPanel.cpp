// Unit:      unsorted/tMetaClientPlayerListPanel.cpp
// Functions: 0x006024be to 0x00602bc7, 14 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/nAsyncClientPlayerListProcedures__tInitialize.h"
#include "unsorted/nAsyncClientPlayerListProcedures__tCharacterLoggedOn.h"
#include "unsorted/nAsyncClientPlayerListProcedures__tCharacterLoggedOff.h"
#include "unsorted/nAsyncClientPlayerListProcedures__tCharacterReceived.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

#include "Common/MemberCallback.h"
#include "unsorted/tMetaClientPanel.h"
#define TMETACLIENTPLAYERLISTPANEL_WITH_BASES
#include "unsorted/tMetaClientPlayerListPanel.h"
#include "unsorted/c_00468677_source.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_005541af_vector.h"
#include "unsorted/fn_006032e7_object.h"
#include "unsorted/fn_00603351_object.h"
#include "unsorted/fn_00603351_vector.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tRemoveItem.h"
#include "unsorted/tRemoveItem_0060435f.h"
#include "unsorted/tRemoveItem_00604390.h"
#include "unsorted/tListBox_Base.h"
#include "unsorted/tNotifierAgent.h"

// The callback constructor is inlined at all four registrations.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>(
	tnMemberClass* pMemberClass, iMemberFunction pMemberFunction )
	: fpMemberClass( pMemberClass ), fpMemberFunction( pMemberFunction )
{
}

// HYPOTHESIS: a class with a tOptex at +0xb8 whose methods create a callback object under that lock,
// as 0x005f22f2 does; likely the panel itself, which is not declared that far.
class fn_00602784_owner {
public:
	void fn_00602784( nAsyncClientPlayerListProcedures::tInitialize** out );
	void fn_006027e8( nAsyncClientPlayerListProcedures::tCharacterLoggedOn** out );
	void fn_0060284c( nAsyncClientPlayerListProcedures::tCharacterLoggedOff** out );
	void fn_006028b0( nAsyncClientPlayerListProcedures::tCharacterReceived** out );
	unsigned char fn_00602784_pad0[ 0xb8 ];
	tOptex fAccess;
};

// MATCH-ONLY: slot 8 of the panel, seen two ways. 0x005cc106 takes a relay name and a number, so
// the 3 below is its second argument and slot 8 takes none; 0x005cc09f is declared with one
// argument, so there the 2 goes to slot 8.
class fn_006025f4_number
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual int32 vfunction8( int32 param_1 );
};

class fn_006025f4_name
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual const nSwitch::tUniqueName& vfunction8();
};

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it at 0x00602585.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store
// (as in unsorted/fn_0042C000.cpp).
inline tOptex::~tOptex() throw()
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

// The folded Lock (0x0042c709) and operator* (0x00604259), claimed in fn_0042C000.cpp and
// tMetaClientPlayerListPanel__tRemoveItem.cpp, which also claims the two destructors.
// MATCH-ONLY: the two instances are declared here with those members and no bodies. With the SDK's
// template VC6 expands the destructors in 0x00602bc7, even where a member specialization is declared.
template<> class tAccessPointer< int, int >
{
public:
	~tAccessPointer();
	int& operator*();
};
template<> class tAccessPointer< const int, int >
{
public:
	~tAccessPointer();
};
template<> tSingleAccessWrapper< std::vector< int > >::iPtr tSingleAccessWrapper< std::vector< int > >::Lock();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0042C000.cpp does.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// MATCH-ONLY: the casts name each wrapper's Delete by the symbol it is claimed with.
template<> inline tSingleAccessWrapper< std::vector< fn_00604423_elem > >::~tSingleAccessWrapper()
{
	reinterpret_cast<tRemoveItem*>( this )->fn_0060432e();
}

template<> inline tSingleAccessWrapper< fn_005717f7_vector >::~tSingleAccessWrapper()
{
	reinterpret_cast<tRemoveItem_0060435f*>( this )->fn_0060435f();
}

template<> inline tSingleAccessWrapper< tAddItem >::~tSingleAccessWrapper()
{
	reinterpret_cast<tRemoveItem_00604390*>( this )->fn_00604390();
}

// MATCH-ONLY: the casts name the callees by the symbols they are claimed with.
// FUNCTION: STARFLEETOP 0x006024be
// FUNCTION: STARFLEETOP 0x006024da
tMetaClientPlayerListPanel::~tMetaClientPlayerListPanel()
{
	tOptex::tGuard guard( &field_b8 );

	field_13c = 0;
	reinterpret_cast<fn_006032e7_object*>( this )->fn_006032e7();

	tSingleAccessWrapper< std::vector< int > >::iPtr list = reinterpret_cast<tSingleAccessWrapper< std::vector< int > >&>( field_178 ).Lock();
	reinterpret_cast<fn_00603351_object*>( this )->fn_00603351( (fn_00603351_vector*)&*(tAccessPointer< int, int >&)list );
	reinterpret_cast<tAccessPointer_0060422e&>( list ).Done();
}

// FUNCTION: STARFLEETOP 0x006025f4
bool tMetaClientPlayerListPanel::fn_006025f4()
{
	tOptex::tGuard guard( (tOptex*)( (char*)this + 0xb8 ) );
	{
		tNotifierAgent agent;
		agent.fn_005cc09f( ( (fn_006025f4_number*)this )->vfunction8( 2 ) );
		agent.fn_005cc106( ( (fn_006025f4_name*)this )->vfunction8(), 3 );
	}
	return false;
}

// HYPOTHESIS: the panel's registration of its four procedure factories, as 0x005f5222. The panel
// is not declared far enough to show its base or its lock, hence the casts.
// FUNCTION: STARFLEETOP 0x00602670
void tMetaClientPlayerListPanel::fn_00602670()
{
	typedef tMemberCallback< tMetaClientPlayerListPanel, nSwitch::tAsyncProcedure** > tFactory;
	tOptex::tGuard guard( (tOptex*)( (char*)this + 0xb8 ) );
	((tMetaClientPanel*)this)->fn_0071b620( 0, new tFactory( this, reinterpret_cast< tFactory::iMemberFunction >( &fn_00602784_owner::fn_00602784 ) ) );
	((tMetaClientPanel*)this)->fn_0071b620( 2, new tFactory( this, reinterpret_cast< tFactory::iMemberFunction >( &fn_00602784_owner::fn_006027e8 ) ) );
	((tMetaClientPanel*)this)->fn_0071b620( 3, new tFactory( this, reinterpret_cast< tFactory::iMemberFunction >( &fn_00602784_owner::fn_0060284c ) ) );
	((tMetaClientPanel*)this)->fn_0071b620( 4, new tFactory( this, reinterpret_cast< tFactory::iMemberFunction >( &fn_00602784_owner::fn_006028b0 ) ) );
	guard.Leave();
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. With the body in view the compiler knows Leave cannot
// throw once it has compiled it: after the destructor, which still sets an unwind state before it.
inline void tOptex::Leave()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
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

struct fn_0060810e_entry;

// HYPOTHESIS: a global optex guards the table answered below; the original's names are not known.
extern tOptex g_00c3a138;
extern fn_0060810e_entry g_0087ae10;

// FUNCTION: STARFLEETOP 0x00602749
fn_0060810e_entry* fn_00602749()
{
	tOptex::tGuard guard( &g_00c3a138 );

	return &g_0087ae10;
}

// HYPOTHESIS: the int answered under the same lock; its name is not known.
extern int g_0087ae18;

// FUNCTION: STARFLEETOP 0x00602764
int fn_00602764()
{
	tOptex::tGuard guard( &g_00c3a138 );

	return g_0087ae18;
}

// FUNCTION: STARFLEETOP 0x00602784
void fn_00602784_owner::fn_00602784( nAsyncClientPlayerListProcedures::tInitialize** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientPlayerListProcedures::tInitialize( this );
}

// FUNCTION: STARFLEETOP 0x006027e8
void fn_00602784_owner::fn_006027e8( nAsyncClientPlayerListProcedures::tCharacterLoggedOn** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientPlayerListProcedures::tCharacterLoggedOn( (tMetaClientPlayerListPanel*)this );
}

// FUNCTION: STARFLEETOP 0x0060284c
void fn_00602784_owner::fn_0060284c( nAsyncClientPlayerListProcedures::tCharacterLoggedOff** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientPlayerListProcedures::tCharacterLoggedOff( this );
}

// FUNCTION: STARFLEETOP 0x006028b0
void fn_00602784_owner::fn_006028b0( nAsyncClientPlayerListProcedures::tCharacterReceived** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientPlayerListProcedures::tCharacterReceived( this );
}

// HYPOTHESIS: the 18 colours of the list box's text, three bytes each: red, green and blue.
struct fn_00602914_color
{
	unsigned char	red;
	unsigned char	green;
	unsigned char	blue;
};

extern const fn_00602914_color g_007b5e78[18];

int fn_00607906( int param_1, int param_2, int param_3 );

// MATCH-ONLY: 0x00607906 is claimed with int parameters; the bytes pushed here are not widened, so
// the original's prototype took bytes. The cast keeps the claimed name.
typedef int (*fn_00607906_bytes)( unsigned char, unsigned char, unsigned char );

// HYPOTHESIS: not exact: the original keeps this in edi and the colour and record pointers in esi;
// the rebuilt code has the two registers the other way round. The instructions are the same.
// FUNCTION: STARFLEETOP 0x00602914
void tMetaClientPlayerListPanel::fn_slot18( void )
{
	tOptex::tGuard guard( &field_b8 );

	field_13c = (tListBox_Base*)fn_004d3446( 0x1000d );
	field_13c->vfunction51();
	( (c_00468677_source*)field_13c )->vfunction67( 1, 0 );

	field_140 = 0;
	field_144 = 18;
	field_148 = 18;
	field_14c = 18;

	c_tListBox_Base_Colors colors = field_13c->vfunction63( -1 );
	for( int i = 0; i < 18; i++ )
	{
		colors.field_10 = 0;
		colors.field_11[0] = 1;

		colors.field_00 = ( (fn_00607906_bytes)fn_00607906 )( g_007b5e78[i].red, g_007b5e78[i].green, g_007b5e78[i].blue );
		colors.field_04 = ( (fn_00607906_bytes)fn_00607906 )( 0, 0, 0 );
		colors.field_0C = ( (fn_00607906_bytes)fn_00607906 )( g_007b5e78[i].red, g_007b5e78[i].green, g_007b5e78[i].blue );
		field_13c->vfunction62( field_140 + i, &colors );

		colors.field_00 = ( (fn_00607906_bytes)fn_00607906 )( g_007b5e78[i].red / 2, g_007b5e78[i].green / 2, g_007b5e78[i].blue / 2 );
		colors.field_04 = ( (fn_00607906_bytes)fn_00607906 )( 0, 0, 0 );
		colors.field_0C = ( (fn_00607906_bytes)fn_00607906 )( g_007b5e78[i].red / 2, g_007b5e78[i].green / 2, g_007b5e78[i].blue / 2 );
		field_13c->vfunction62( field_148 + i, &colors );
	}

	// MATCH-ONLY: a cast at each use; through one named reference the compiler keeps the pointers
	// of the test for the loop, where the original loads them again.
	if( reinterpret_cast<std::vector< void* >&>( field_150 ).empty() )
	{
		fn_005d3c14();
	}
	else
	{
		tAddItem characters;
		for( std::vector< void* >::iterator it = reinterpret_cast<std::vector< void* >&>( field_150 ).begin();
			it != reinterpret_cast<std::vector< void* >&>( field_150 ).end(); ++it )
		{
			// HYPOTHESIS: the record holds a character object at +8, as in 0x006033b4.
			if( *it )
			{
				( (fn_005541af_vector*)&characters )->fn_005541af( (int)( (int*)*it + 2 ) );
			}
		}
		fn_00603a5f( &characters );
	}
}

// FUNCTION: STARFLEETOP 0x00602afd
void tMetaClientPlayerListPanel::fn_00602afd()
{
	tOptex::tGuard guard( (tOptex*)( (char*)this + 0xb8 ) );
	field_13c->vfunction51();
	field_13c = 0;
}

// FUNCTION: STARFLEETOP 0x00602b51
void tMetaClientPlayerListPanel::fn_00602b51( long message, long sender, long item, long type, long, long, long, long )
{
	tOptex::tGuard guard( (tOptex*)( (char*)this + 0xb8 ) );
	if( message == 0x202 && field_13c && sender == (long)field_13c && type == 6 && item > -1 )
	{
		fn_00602e18( (fn_00602e18_message*)field_13c->vfunction60( item ) );
	}
}

#include "unsorted/fn_00554004_vector.h"
#include "unsorted/fn_005cf073_owner.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/fn_005f745f_object.h"
#include "unsorted/fn_00604423_elem.h"
#include "unsorted/tClientCharacter.h"

fn_005f745f_object* fn_005f72ab();

// HYPOTHESIS: the library vector's erase( first, last ) for the elements of the list at +0x160.
class fn_00603e41_vector
{
public:
	fn_00604423_elem* fn_00603e41( fn_00604423_elem* first, fn_00604423_elem* last );
	fn_00604423_elem* begin() { return field_04; }
	fn_00604423_elem* end() { return field_08; }
	void clear() { fn_00603e41( begin(), end() ); }

	int32u	field_00;
	fn_00604423_elem*	field_04;
	fn_00604423_elem*	field_08;
};

// MATCH-ONLY: the SDK's access pointer, tnPointer naming the instance whose destructor the original
// calls. Lock returns the pointer through a hidden argument, which the constructor passes itself.
// The original expands operator* but calls its guard's constructor (0x0042a0e4) and destructor
// (0x00429a18), which the compiler does past its eight levels of inline expansion, hence the
// forwarding calls (as in unsorted/fn_00635360.cpp); it expands a function that holds a guard only
// when it is __forceinline (as in unsorted/tServCharacter.cpp).
template< typename tnPointer, typename tnList >
class fn_00602bc7_pointer
{
public:
	typedef tSingleAccessWrapper< std::vector< int > > tWrapper;
	typedef tWrapper::iPtr (tWrapper::*tLock)();
	typedef void (tWrapper::*tLockInto)( void* result );

	__forceinline fn_00602bc7_pointer( tWrapper& wrapper )	{ ( wrapper.*(tLockInto)(tLock)&tWrapper::Lock )( this ); }
	__forceinline ~fn_00602bc7_pointer()	{ ( (tnPointer*)this )->~tnPointer(); }

	__forceinline tnList& operator*()	{ return *fn_access2(); }
	__forceinline void Done()	{ ( (tAccessPointer_0060422e*)this )->Done(); }

protected:
	__forceinline tnList* fn_access2()	{ return fn_access3(); }
	__forceinline tnList* fn_access3()	{ return fn_access4(); }
	__forceinline tnList* fn_access4()	{ return fn_access5(); }
	__forceinline tnList* fn_access5()	{ return fn_access6(); }
	__forceinline tnList* fn_access6()	{ return fn_access7(); }
	__forceinline tnList* fn_access7()	{ return fn_access8(); }
	__forceinline tnList* fn_access8()
	{
		tOptex::tGuard guard( (tOptex*)fAccess );
		return fPointer;
	}

	int32u	fAccess[ sizeof( tOptex ) / sizeof( int32u ) ];
	tnList*	fPointer;
	const void*	fPointerGuard;
};

// MATCH-ONLY: the casts name the callees by the symbols they are claimed with.
// HYPOTHESIS: every byte agrees; what the harness counts as different is the name of the guard's
// destructor (0x00429a18), which a fuzzy library match in its evidence gives to another class.
// FUNCTION: STARFLEETOP 0x00602bc7
void tMetaClientPlayerListPanel::fn_slot15( void )
{
	typedef tSingleAccessWrapper< std::vector< int > > tWrapper;

	while( !fn_005f72ab()->FUN_005f76d5() )
	{
		fn_005f74a6_entry entry = fn_005f72ab()->FUN_005f74a6();
		reinterpret_cast<fn_006032e7_object*>( this )->fn_00603c9a( (int)( (fn_005cf073_owner&)entry ).fn_005cf073(),
			( (tHexPoint&)entry ).fn_005e8f21(), ( (fn_005e89fd_layout&)entry ).fn_005e8f25() );
	}

	fn_00602bc7_pointer< tAccessPointer< int, int >, fn_00603e41_vector > items( reinterpret_cast<tWrapper&>( field_160 ) );
	for( fn_00604423_elem* item = (*items).begin(); item != (*items).end(); ++item )
	{
		if( item->field_f8 )
			reinterpret_cast<fn_006032e7_object*>( this )->fn_00603575( (int*)item );
		else
			reinterpret_cast<fn_006032e7_object*>( this )->fn_00603713( (fn_0042a480_object*)item );
	}
	(*items).clear();
	items.Done();

	fn_00602bc7_pointer< tAccessPointer_0060422e, std::vector< int* > > records( reinterpret_cast<tWrapper&>( field_178 ) );
	for( std::vector< int* >::iterator record = (*records).begin(); record != (*records).end(); ++record )
	{
		if( *record )
			reinterpret_cast<fn_006032e7_object*>( this )->fn_0060378d( *record );
	}
	reinterpret_cast<fn_00603351_object*>( this )->fn_00603351( (fn_00603351_vector*)&*records );
	records.Done();

	fn_00602bc7_pointer< tAccessPointer< const int, int >, fn_00554004_vector > characters( reinterpret_cast<tWrapper&>( field_190 ) );
	for( tClientCharacter* character = (*characters).begin(); character != (*characters).end(); ++character )
	{
		fn_00602f16( character );
	}
	(*characters).clear();
	characters.Done();
}

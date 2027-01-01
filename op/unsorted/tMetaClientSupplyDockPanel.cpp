// Unit:      unsorted/tMetaClientSupplyDockPanel.cpp
// Functions: 0x005f4f4f to 0x005f5848, 15 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Common/Thread/Optex.h"
#define tMetaClientSupplyDockPanel_constructor
#include "unsorted/tMetaClientSupplyDockPanel.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}


#include "Common/MemberCallback.h"

// The callback constructor is inlined at all four registrations in slot 4.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>(
	tnMemberClass* pMemberClass, iMemberFunction pMemberFunction )
	: fpMemberClass( pMemberClass ), fpMemberFunction( pMemberFunction )
{
}

#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tObject_0092deb4.h"

// MATCH-ONLY: the SDK destructor, with throw() for the unwind states of
// the access pointer in slot 3, as in tMetaClientShipPanel.cpp.
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		if( fEvent != NULL )
			::CloseHandle( fEvent );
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

// MATCH-ONLY: name the folded Done and operator* at 0x005f4352 and
// 0x00604259 with the same specializations as the ship panel.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

#include "unsorted/fn_004d2636_object.h"
#include "unsorted/fn_005f58f4_object.h"







// MATCH-ONLY: two of the wrappers' Delete are claimed as functions of the object pointer.
struct fn_005f6c0c_owner;
void __fastcall fn_005f6c0c( fn_005f6c0c_owner* owner );
void __fastcall fn_005f6c3d( void* owner );
template<> inline void tSingleAccessWrapper< fn_00558656_map >::Delete() { fn_005f6c0c( (fn_005f6c0c_owner*)this ); }
template<> inline void tSingleAccessWrapper< bool >::Delete() { fn_005f6c3d( this ); }

// Defined in unsorted/fn_00485000.cpp (0x004857c8).
template<> void std::_Tree<std::string, std::pair<const std::string, double>, std::map<std::string, double>::_Kfn, std::less<std::string>, std::allocator<double> >::_Init();
#include "unsorted/fn_00485818_init.h"
#include "unsorted/fn_00558136_tree.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"

// MATCH-ONLY: the ships' map (fn_00558656_map) with the library tree's constructor written out; its
// _Init is the one claimed on fn_00558136_tree.
struct fn_005f4e14_tree
{
	struct tAllocator {};
	struct tCompare {};

	explicit fn_005f4e14_tree( const tCompare& compare = tCompare(), bool multi = false, const tAllocator& allocator = tAllocator() )
		: field_00( allocator ), field_01( compare ), field_0c( multi )
	{
		( (fn_00558136_tree*)this )->fn_005581aa();
	}

	tAllocator	field_00;
	tCompare	field_01;
	void*	field_04;
	void*	field_08;
	bool	field_0c;
	unsigned int	field_10;
};

// MATCH-ONLY: the casts name each callee by the class it is claimed with.
// FUNCTION: STARFLEETOP 0x005f4e14
tMetaClientSupplyDockPanel::tMetaClientSupplyDockPanel() :
	field_13c( ( (tAddressMgr*)fn_005d27f1() )->GetCharacterRelayAddress() ),
	fShipRelay( ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d2bdc() ),
	field_144( 0 ),
	field_148( -1 ),
	field_14c( 0 ),
	field_150( (fn_00558656_map*)new fn_005f4e14_tree ),
	field_168( 0 ),
	field_16c( new std::map< std::string, double > ),
	field_184( new std::map< std::string, double > ),
	field_19c( new std::map< std::string, float > ),
	field_1b4( new bool( false ) )
{
	field_144 = new tSupplyDockShipInfo*[3];
	for( int index = 0; index < 3; index++ )
	{
		field_144[index] = 0;
	}
	( (fn_005f58f4_object*)this )->fn_005f58f4();
}

// MATCH-ONLY: the cast names 0x005f5953 by the class it is claimed with.
// FUNCTION: STARFLEETOP 0x005f4ff2
// FUNCTION: STARFLEETOP 0x005f500e
tMetaClientSupplyDockPanel::~tMetaClientSupplyDockPanel()
{
	tOptex::tGuard guard( &field_b8 );
	( (fn_005f58f4_object*)this )->fn_005f5953();
	if( field_144 )
	{
		delete[] field_144;
		field_144 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x005f5155
bool tMetaClientSupplyDockPanel::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );
	{
		nDatabase::tID id = ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba();
		tNotifierAgent agent;
		agent.fn_005cc58a( *(const nSwitch::tUniqueName*)fn_slot8(), 4, id );
		agent.fn_005cc5ff( *(const nSwitch::tUniqueName*)fn_slot8(), 5, id );
	}
	guard.Leave();
	return true;
}

// FUNCTION: STARFLEETOP 0x005f5222
void tMetaClientSupplyDockPanel::fn_slot4( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_0071b620( 2, new tMemberCallback< tMetaClientSupplyDockPanel, nSwitch::tAsyncProcedure** >( this, fn_005f5336 ) );
	fn_0071b620( 3, new tMemberCallback< tMetaClientSupplyDockPanel, nSwitch::tAsyncProcedure** >( this, fn_005f539a ) );
	fn_0071b620( 4, new tMemberCallback< tMetaClientSupplyDockPanel, nSwitch::tAsyncProcedure** >( this, fn_005f53fe ) );
	fn_0071b620( 5, new tMemberCallback< tMetaClientSupplyDockPanel, nSwitch::tAsyncProcedure** >( this, fn_005f5462 ) );
	guard.Leave();
}

struct fn_0060810e_entry;

// HYPOTHESIS: the global optex of unsorted/fn_005F49D4.cpp guards the table below and its byte
// size; the original's names are not known.
#include "unsorted/g_00c39900_Owner.h"
extern fn_0060810e_entry g_00878978;
extern int g_00878b10;

// FUNCTION: STARFLEETOP 0x005f52fb
fn_0060810e_entry* fn_005f52fb()
{
	tOptex::tGuard guard( &g_00c39900_Owner::g_00c39900 );

	return &g_00878978;
}

// FUNCTION: STARFLEETOP 0x005f5316
int fn_005f5316()
{
	tOptex::tGuard guard( &g_00c39900_Owner::g_00c39900 );

	return g_00878b10;
}

// MATCH-ONLY: the callbacks have no unwind-state change before Leave.
// With the SDK's inline body in view here the compiler knows that Leave cannot throw. No throw():
// that would also take the state change from the destructor above (0x005f500e), which has one.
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

#include "unsorted/nAsyncClientSupplyDockProcedures__tRepairShipsResponse.h"

// FUNCTION: STARFLEETOP 0x005f5336
void tMetaClientSupplyDockPanel::fn_005f5336( nSwitch::tAsyncProcedure** procedure )
{
	tOptex::tGuard guard( &field_b8 );
	*procedure = new nAsyncClientSupplyDockProcedures::tRepairShipsResponse( this );
}

#include "unsorted/nAsyncClientSupplyDockProcedures__tUpdateStoresResponse.h"

// FUNCTION: STARFLEETOP 0x005f539a
void tMetaClientSupplyDockPanel::fn_005f539a( nSwitch::tAsyncProcedure** procedure )
{
	tOptex::tGuard guard( &field_b8 );
	*procedure = new nAsyncClientSupplyDockProcedures::tUpdateStoresResponse( this );
}

#include "unsorted/nAsyncClientSupplyDockProcedures__tCharacterChanged.h"

// FUNCTION: STARFLEETOP 0x005f53fe
void tMetaClientSupplyDockPanel::fn_005f53fe( nSwitch::tAsyncProcedure** procedure )
{
	tOptex::tGuard guard( &field_b8 );
	*procedure = new nAsyncClientSupplyDockProcedures::tCharacterChanged( this );
}

#include "unsorted/nAsyncClientSupplyDockProcedures__tCharacterShipsChanged.h"

// FUNCTION: STARFLEETOP 0x005f5462
void tMetaClientSupplyDockPanel::fn_005f5462( nSwitch::tAsyncProcedure** procedure )
{
	tOptex::tGuard guard( &field_b8 );
	*procedure = new nAsyncClientSupplyDockProcedures::tCharacterShipsChanged( this );
}

#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_0060a54d_class.h"

// HYPOTHESIS: the name pointer at 0x00878970, initially pointing to "Spacedock".
extern const char* g_00878970;
// HYPOTHESIS: the name pointer beside it, the radio group's name.
extern const char* g_00878974;

#include "unsorted/fn_00402fe2_sstream.h"
#include "unsorted/fn_00487f9d_owner.h"
#include "unsorted/fn_004d2797_owner.h"
#include "unsorted/fn_004d27fa_owner.h"
#include "unsorted/fn_005f58f4_object.h"
#include "unsorted/fn_005f6799_owner.h"
#include "unsorted/tSupplyDockShipInfo.h"

// HYPOTHESIS: control names in writable data, as in tState_Namespace_SupplyDock__tState_SupplyDock.cpp.
extern char g_0084bb04[];
extern char g_0084bafc[];
extern char g_0084baf4[];
extern char g_0084badc[];

fn_0060810e_entry* fn_00607dce();

// MATCH-ONLY: the casts name each callee by the class it is claimed with.
// FUNCTION: STARFLEETOP 0x005f54c6
void tMetaClientSupplyDockPanel::fn_slot18( void )
{
	tOptex::tGuard guard( &field_b8 );
	( (fn_004d2797_owner*)&field_d8 )->fn_004d2797( 0x11000, g_0084bb04, 0 );
	( (fn_004d27fa_owner*)&field_d8 )->fn_004d27fa( g_0084badc );
	( (fn_004d2797_owner*)&field_d8 )->fn_004d2797( 0x11001, g_0084bafc, 0 );
	( (fn_004d2797_owner*)&field_d8 )->fn_004d2797( 0x11002, g_0084baf4, 0 );
	fn_004d31ed( g_00878970, 1, fn_00607dce(), fn_slot17(), fn_slot16() );
	fn_004d3564( g_00878970, g_00878974, field_168 );
	( (fn_005f6799_owner*)this )->fn_005f6799();
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005f5594
void tMetaClientSupplyDockPanel::fn_slot19( void )
{
	tOptex::tGuard guard( &field_b8 );
	field_d8.fn_004d290d();
	fn_004d32c4( g_00878970 );
	fn_00607d61()->dc_ClearDropLists();
	guard.Leave();
}

// Handles a message of the panel's controls; the eight words are the message, whose first is its id.
// MATCH-ONLY: the casts name each callee by the class it is claimed with.
// FUNCTION: STARFLEETOP 0x005f55f4
void tMetaClientSupplyDockPanel::fn_slot14( long id, long, long, long, long, long, long, long )
{
	tOptex::tGuard guard( &field_b8 );
	switch( id )
	{
	case 0x100:
		break;
	case 0x11002:
		fn_005f6364();
		break;
	case 0x11001:
		if( ( (fn_005f58f4_object*)this )->fn_005f5abd() )
			field_144[field_148]->dc_ResetShownItemPanel();
		break;
	case 0x11000:
		if( ( (fn_005f58f4_object*)this )->fn_005f5abd() )
			field_168 = field_144[field_148]->fn_00487de4( fn_004d3551( (long)g_00878970, (long)g_00878974 ) - 1 );
		break;
	case 0x11004:
	case 0x11005:
	case 0x11006:
		( (fn_005f58f4_object*)this )->fn_005f59f7( id - 0x11004 );
		break;
	case 0x1100d:
	case 0x1100e:
	case 0x1100f:
		( (fn_005f58f4_object*)this )->fn_005f59f7( id - 0x1100d );
		fn_005f61db();
		break;
	case 0x1100a:
	case 0x1100b:
	case 0x1100c:
		( (fn_005f58f4_object*)this )->fn_005f59f7( id - 0x1100a );
		fn_005f6055();
		break;
	case 0x11007:
	case 0x11008:
	case 0x11009:
		( (fn_005f58f4_object*)this )->fn_005f59f7( id - 0x11007 );
		break;
	default:
		if( ( (fn_005f58f4_object*)this )->fn_005f5abd() )
			( (fn_00487f9d_owner*)field_144[field_148] )->fn_00487f9d( (int)&id );
		break;
	}
	if( ( (fn_005f58f4_object*)this )->fn_005f5abd() )
	{
		std::stringstream stream;
		long cost = field_144[field_148]->dc_GetTotalCost();

		stream << cost;
		if( cost > ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042aaab() )
			stream << " !";
		( (fn_004d27fa_owner*)&field_d8 )->fn_004d288f( g_0084badc )->fn_004d2573( stream.str() );
	}
	guard.Leave();
}

#include "unsorted/fn_005580fe_Container.h"

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as above.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// Calls 0x005f5b18 when the flag at +0x1b4 asks for it or the container at +0x150 is empty.
// HYPOTHESIS: the flag's type, a bool, and the container's count at +0x10.
// MATCH-ONLY: the casts name the folded Lock (0x0042c709), operator* (0x00604259) and Done
// (0x005f4352) by their one symbol.
// FUNCTION: STARFLEETOP 0x005f5848
void tMetaClientSupplyDockPanel::fn_slot15( void )
{
	tSingleAccessWrapper< std::vector< int > >::iPtr changed = ( (tSingleAccessWrapper< std::vector< int > >&)field_1b4 ).Lock();
	if( (bool&)*(tAccessPointer< int, int >&)changed
		|| ( (fn_005580fe_Container&)*(tAccessPointer< int, int >&)( (tSingleAccessWrapper< std::vector< int > >&)field_150 ).Lock() ).field_10 == 0 )
	{
		(bool&)*(tAccessPointer< int, int >&)changed = false;
		fn_005f5b18();
	}
	( (tAccessPointer_0060422e&)changed ).Done();
}

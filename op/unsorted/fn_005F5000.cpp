// Unit:      unsorted/fn_005F5000.cpp
// Functions: 0x005f58f4 to 0x005f5b18, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

#include "unsorted/fn_005f58f4_object.h"

// FUNCTION: STARFLEETOP 0x005f58f4
void fn_005f58f4_object::fn_005f58f4()
{
	tOptex::tGuard lock( &field_b8 );
	fn_005f5953();
	for ( int i = 0; i < 3; i++ ) {
		field_144[i] = 0;
	}
	field_14c = 0;
	lock.Leave();
}

#define TSTORESSTATE_ITEM_RATE_SETTERS	// MATCH-ONLY: for 0x005f5b18 (see tStoresState.h)
#include "unsorted/tSupplyDockShipInfo.h"

// HYPOTHESIS: the name pointer at 0x00878970, initially pointing to "Spacedock".
extern const char* g_00878970;
// The names of the four radio buttons ("SpacedockRadio_Shuttles" and so on).
extern void *g_0084bc40[4];

// Defined in unsorted/fn_004D2000.cpp; no header declares it.
int __stdcall fn_004d269b( int a, int b, char c );

// Ends the ships' pages and switches the four radio buttons off.
// FUNCTION: STARFLEETOP 0x005f5953
void fn_005f58f4_object::fn_005f5953()
{
	// MATCH-ONLY: 0x004d269b ignores the object the original loads into ecx for it, and is
	// claimed as a plain function.
	union { int ( __stdcall *plain )( int, int, char ); int ( fn_004d290d_object::*member )( int, int, char ); } enable;
	enable.plain = ::fn_004d269b;

	tOptex::tGuard lock( &field_b8 );
	if ( field_144 != 0 ) {
		for ( int i = 0; i < 3; i++ ) {
			if ( field_144[i] != 0 ) {
				delete field_144[i];
				field_144[i] = 0;
			}
		}
	}
	field_14c = 0;
	for ( int j = 0; j < 4; j++ ) {
		( field_d8.*enable.member )( (int)g_00878970, (int)g_0084bc40[j], false );
	}
	lock.Leave();
}

// Shows another ship's page, on the panel the last one was showing.
// FUNCTION: STARFLEETOP 0x005f59f7
void fn_005f58f4_object::fn_005f59f7( long index )
{
	tOptex::tGuard lock( &field_b8 );
	if ( index > -1 && index < field_14c && field_144[index] != 0 ) {
		long panel = field_168;
		if ( index == field_148 ) {
			if ( field_144[field_148] != 0 ) {
				field_144[field_148]->fn_00487d9b( 1 );
			}
		} else if ( field_148 != -1 && field_144[field_148] != 0 ) {
			panel = field_144[field_148]->fn_00487ddd();
			field_144[field_148]->fn_00487d9b( 0 );
		}
		field_148 = index;
		field_168 = field_144[index]->fn_00487d25( panel );
	}
	lock.Leave();
}

// FUNCTION: STARFLEETOP 0x005f5abd
bool fn_005f58f4_object::fn_005f5abd()
{
	field_b8.Enter();
	bool result = false;
	if ( field_14c != 0 ) {
		if ( field_148 < 0 || field_148 >= field_14c ) {
			field_148 = 0;
		}
		if ( field_144[field_148] != 0 ) {
			result = true;
		} else {
			field_148 = -1;
		}
	}
	field_b8.Leave();
	return result;
}

#include "Common/Exceptions/BaseException.h"
#include "unsorted/c_00546027.h"
#include "unsorted/c_0054628e.h"
#include "unsorted/fn_005584ee_Tree.h"
#include "unsorted/fn_005598e2_tree.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tMetaClientSupplyDockPanel.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tShip.h"

// MATCH-ONLY: the SDK's inline bodies with throw(), as in unsorted/tMetaClientSupplyDockPanel.cpp;
// without it the build stores unwind states the original does not.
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

inline void tOptex::Leave() throw()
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

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// MATCH-ONLY: the SDK's operator* of the access pointer. The original expands it but calls its
// guard's constructor (0x0042a0e4) and destructor (0x00429a18), which the compiler does past its
// eight levels of inline expansion, hence the forwarding calls (as in unsorted/fn_0060583C.cpp).
template< typename tnType >
class fn_005f5b18_pointer : public tAccessPointer_0060422e
{
public:
	__forceinline tnType& operator*()	{ return *fn_access2(); }

protected:
	__forceinline tnType* fn_access2()	{ return fn_access3(); }
	__forceinline tnType* fn_access3()	{ return fn_access4(); }
	__forceinline tnType* fn_access4()	{ return fn_access5(); }
	__forceinline tnType* fn_access5()	{ return fn_access6(); }
	__forceinline tnType* fn_access6()	{ return fn_access7(); }
	__forceinline tnType* fn_access7()	{ return fn_access8(); }
	__forceinline tnType* fn_access8()
	{
		tOptex::tGuard guard( &field_00 );
		return (tnType*)field_14;
	}
};

// MATCH-ONLY: the library map's find, which hands the key to its tree's and copies the iterator.
inline fn_005598e2_tree::iterator fn_005f5b18_find( fn_005598e2_tree& tree, const nDatabase::tID& key )
{
	fn_005598e2_tree::iterator found = tree.fn_0055973a( key );
	return found;
}

// MATCH-ONLY: the library map's size, inline.
inline unsigned int fn_005f5b18_size( const fn_005598e2_tree& tree )
{
	return tree._Size;
}

// Defined in unsorted/fn_005F6000.cpp: the value an iterator of one of the rate maps points at.
int __fastcall fn_005f6a75( int* base );

struct fn_0060810e_entry;
fn_0060810e_entry* fn_00607dce();

// HYPOTHESIS: the name pointer beside g_00878970, the radio group's name.
extern const char* g_00878974;

// Builds the pages of the character's ships again, once the ships and their three rate maps agree.
// MATCH-ONLY: the casts name the folded accessors, Lock (0x0042c709) and Done (0x005f4352) by the
// symbols they are claimed with.
// FUNCTION: STARFLEETOP 0x005f5b18
void tMetaClientSupplyDockPanel::fn_005f5b18()
{
	typedef tSingleAccessWrapper< std::vector< int > > tWrapper;
	// HYPOTHESIS: the ships' map and the rates' maps have trees of one layout, so one class reads them.
	typedef fn_005f5b18_pointer< fn_005598e2_tree > tTree;
	typedef int (c_00546027::*tCost)( double, double, c_0045139e );
	typedef int (c_00546027::*tItemCost)( double, double, tStoresState::tItemRates );

	tOptex::tGuard guard( &field_b8 );
	if( !fn_006076c1() )
		return;

	( (fn_005f58f4_object*)this )->fn_005f5953();

	int cost = 0;
	tWrapper::iPtr ships = ( (tWrapper&)field_150 ).Lock();
	fn_0053a6cc_map::iterator it = ( (const fn_0053a6cc_map&)*(tTree&)ships ).begin();
	tWrapper::iPtr repairRates = ( (tWrapper&)field_16c ).Lock();
	tWrapper::iPtr tradeInRates = ( (tWrapper&)field_184 ).Lock();
	tWrapper::iPtr itemRates = ( (tWrapper&)field_19c ).Lock();

	field_14c = fn_005f5b18_size( *(tTree&)ships );
	if( fn_005f5b18_size( *(tTree&)repairRates ) != field_14c
		|| fn_005f5b18_size( *(tTree&)tradeInRates ) != field_14c
		|| fn_005f5b18_size( *(tTree&)itemRates ) != field_14c )
		return;

	int count = 0;
	int last = -1;
	for( field_14c = 0; field_14c < 3; field_14c++, ( (fn_00558569_Iterator&)it ).fn_00558569() )
	{
		if( it.m_node == (fn_0053a6cc_map::node*)( *(tTree&)ships ).end()._Node() )
			break;

		// The map's value follows its 0x10-byte key.
		tShip& ship = *(tShip*)( (char*)it.m_node + 0x1c );
		tStoresState::tItemRates rates;

		// MATCH-ONLY: two of the iterators are copies of what the find returns, the third is not.
		fn_005598e2_tree::iterator repairRate = fn_005f5b18_find( *(tTree&)repairRates, ship.GetID() );
		if( repairRate._Node() != ( *(tTree&)repairRates ).end()._Node() )
			cost = ( (c_00546027&)ship ).fn_0054603d( *(double*)( (char*)repairRate._Node() + 0x20 ) );

		fn_005598e2_tree::iterator itemRate = ( *(tTree&)itemRates ).fn_0055973a( ship.GetID() );
		if( itemRate._Node() != ( *(tTree&)itemRates ).end()._Node() )
			rates = *(tStoresState::tItemRates*)( (char*)itemRate._Node() + 0x20 );

		field_144[field_14c] = new tSupplyDockShipInfo( (long)g_00878970, (long)fn_00607dce(), (long)g_00878974, field_14c,
			(long)( (c_00546027&)ship ).fn_005462de(), (long)&( (c_00546027&)ship ).fn_005462e5(), (long)( (c_00546027&)ship ).fn_005462ec(),
			( (const std::string&)( (tAIHelmOfficer&)ship ).fn_005462d0() ).c_str(), ship.fn_00546296().c_str(), cost, rates,
			( (c_0054628e&)ship ).fn_0054628e(), (long)( (nException::tBaseException&)ship.GetID() ).tBaseException::GetFile() );

		fn_005598e2_tree::iterator tradeInRate = fn_005f5b18_find( (fn_005598e2_tree&)*(tAccessPointer< int, int >&)tradeInRates, ship.GetID() );
		field_144[field_14c]->fn_00487e64( 1, ( (c_00546027&)ship.*(tItemCost)(tCost)&c_00546027::fn_0054606f )(
			*(double*)( fn_005f6a75( (int*)&tradeInRate ) + 0x10 ), *(double*)( fn_005f6a75( (int*)&repairRate ) + 0x10 ), rates ) );

		if( !(unsigned char)( (c_00546027&)ship ).fn_00546264() )
		{
			count++;
			last = field_14c;
		}
	}

	if( count == 1 )
		field_144[last]->fn_00487e4c( 0 );
	if( ( (fn_005f58f4_object*)this )->fn_005f5abd() )
		( (fn_005f58f4_object*)this )->fn_005f59f7( field_148 );
}

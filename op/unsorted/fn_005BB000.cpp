// Unit:      unsorted/fn_005BB000.cpp
// Functions: 0x005bb183 to 0x005bbfda, 26 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define STREAMABLE_OUT_OF_LINE_COPY	// MATCH-ONLY: 0x005bbd62 calls tStreamable's copy constructor (0x00578cac)
#include "Common/Thread/Optex.h"
#include "unsorted/fn_005bc161_tree.h"
#include "unsorted/fn_005bc1d5_tree.h"
#include "unsorted/fn_0054dc44_list.h"

#include <map>
#include <vector>
#include "unsorted/tAICharacterParameters.h"
#include "unsorted/fn_005a9959_assign.h"

// The copy claimed in unsorted/fn_0042C000.cpp.
namespace std { template<> void _Construct( nDatabase::tID* _P, const nDatabase::tID& _V ); }
// The copies claimed in unsorted/fn_00552000.cpp.
template<> std::vector<tAICharacterParameters>& std::vector<tAICharacterParameters>::operator=( const std::vector<tAICharacterParameters>& _X );
template<> void std::vector<tAICharacterParameters>::insert( iterator _P, const_iterator _F, const_iterator _L );

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: as in unsorted/fn_005B7000.cpp, the SDK's inline Leave with throw(): the original sets
// no unwind state before the guard's release.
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

#include "unsorted/fn_005a9959_object.h"





#include "unsorted/fn_005bbcab_owner.h"

#include <stdlib.h>
#include "Meta/Servers/Map/MapCtlrS.h"
#include "unsorted/fn_005b77ce_owner.h"
#include "unsorted/nAsyncMapProcedures__tTurnBreak.h"

// HYPOTHESIS: the cast: 0x005b779f is claimed on a class of its own with the same optex and hexes.
// FUNCTION: STARFLEETOP 0x005bb183
tHexPoint tMapCtlrS::fn_005bb183( int param_1 )
{
	tOptex::tGuard guard( &m_18 );

	tHexPoint point( 0, 0 );
	std::vector< tHexPoint >& starts = m_650[param_1];
	unsigned int count = starts.size();
	if( count != 0 )
	{
		unsigned int index = rand() % count;
		tMetaMapHex hex = ( (fn_005b77ce_owner*)this )->fn_005b779f( starts[index] );
		std::vector< tHexPoint > points = hex.fn_00539ff1( m_40, m_44 );
		points.push_back( starts[index] );
		count = points.size();
		index = rand() % count;
		point = points[index];
	}
	else
	{
		point = tHexPoint( rand() % m_40, rand() % m_44 );
	}
	return point;
}

// The find of a std::map< long, float >, claimed in unsorted/tMetaMapHex.cpp (0x0053aa7a).
typedef std::map< long, float >::_Imp fn_0053aa7a_tree;
template<> fn_0053aa7a_tree::iterator fn_0053aa7a_tree::find( const long& _Kv );

// MATCH-ONLY: the map's value is read as the integer it is used as, as in unsorted/fn_005B7000.cpp.
// FUNCTION: STARFLEETOP 0x005bb704
int tMapCtlrS::fn_005bb704( int param_1, tMetaMapHex* param_2 )
{
	unsigned char count = 0;
	std::vector< tHexPoint > points = param_2->fn_00539ff1( m_40, m_44 );
	for( unsigned int i = 0; i < points.size(); i++ )
	{
		tMetaMapHex hex = ( (fn_005b77ce_owner*)this )->fn_005b77ce( points[i].fn_0055f269(), points[i].fn_005e8f21() );
		if( param_1 == *(int32*)&( *hex.fn_0053a2fc().find( 0 ) ).second )
		{
			count++;
		}
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x005bb7d9
int fn_005bbcab_owner::fn_005bb7d9( unsigned long mask )
{
	m_18.Enter();

	// Counts the shifts it takes to move every set bit out of the mask.
	int count = 0;
	for( ; mask != 0; mask <<= 1 )
	{
		count++;
	}

	m_18.Leave();

	return count;
}

// FUNCTION: STARFLEETOP 0x005bb802
void fn_005bbcab_owner::fn_005bb802( const std::vector<tAICharacterParameters>& parameters, bool replace )
{
	tOptex::tGuard guard( &m_18 );

	if( replace )
	{
		m_614 = parameters;
	}
	else
	{
		m_614.insert( m_614.end(), parameters.begin(), parameters.end() );
	}
}

// HYPOTHESIS: the cast: the caller knows the object as fn_005bbbcb_Object; its optex at +0x18 is
// that of fn_005bbcab_owner.
// FUNCTION: STARFLEETOP 0x005bb86e
void fn_005bbbcb_Object::fn_005bb86e( std::vector<nDatabase::tID>* param_1 )
{
	fn_005bbcab_owner* owner = (fn_005bbcab_owner*)this;
	tOptex::tGuard guard( &owner->m_18 );

	owner->m_624.fn_0053f5d9( owner->m_624.end(), param_1->begin(), param_1->end() );
}

#include "Switch/Switch.h"
#include "unsorted/fn_00555541_owner.h"
#include "unsorted/nStoredProcedureArguments__tCreateAICharactersRequest__tCreateAICharactersResponse.h"
#include "unsorted/nStoredProcedureArguments__tKillCharactersRequest.h"

// The copies claimed in unsorted/fn_00552000.cpp, unsorted/fn_0053D691.cpp and unsorted/fn_0053E000.cpp.
template<> std::vector<tAICharacterParameters>::iterator std::vector<tAICharacterParameters>::erase( iterator _F, iterator _L );
template<> std::vector< nDatabase::tID >::~vector();
template<> std::vector< nDatabase::tID >::vector( const std::vector< nDatabase::tID >& x );

// FUNCTION: STARFLEETOP 0x005bb8c4
void tMapCtlrS::fn_005bb8c4( unsigned int param_1 )
{
	tOptex::tGuard guard( &m_18 );

	nStoredProcedureArguments::tCreateAICharactersRequest request;
	unsigned int count = m_614.size();
	if( count <= 0 )
	{
		return;
	}

	if( count > param_1 )
	{
		std::vector<tAICharacterParameters>::iterator first = m_614.begin() + ( count - param_1 );
		request.fn_00551ef4( first, m_614.end() );
		m_614.erase( first, m_614.end() );
	}
	else
	{
		request.fn_00551ec0( m_614 );
		m_614.clear();
	}

	m_60c->fn_00714020( m_610.Get(), 4, &request );
}

// HYPOTHESIS: the number of IDs sent beyond the caller's, doubled while the vector grows, and the
// vector's size at the previous call.
extern int g_0087011c;
extern unsigned int g_00c388b0;

// HYPOTHESIS: the casts: the request's two setters are claimed on fn_00555541_owner and the
// vector's erase (0x0042b0fd) is known on fn_0042b0fd_owner.
// FUNCTION: STARFLEETOP 0x005bb9d5
void tMapCtlrS::fn_005bb9d5( unsigned int param_1 )
{
	tOptex::tGuard guard( &m_18 );

	nStoredProcedureArguments::tKillCharactersRequest request;
	unsigned int limit = param_1 + g_0087011c;
	unsigned int count = m_624.size();
	if( count == 0 )
	{
		return;
	}

	if( count > limit )
	{
		unsigned int kept = count - limit;
		std::vector< nDatabase::tID >::iterator first = m_624.begin() + kept;
		( (fn_00555541_owner*)&request )->fn_00555575( first, m_624.end() );
		( (fn_0042b0fd_owner*)&m_624 )->fn_0042b0fd( first, m_624.end() );
	}
	else
	{
		( (fn_00555541_owner*)&request )->fn_00555541( m_624 );
		( (fn_0042b0fd_owner*)&m_624 )->clear();
	}

	if( m_624.size() > g_00c388b0 )
	{
		g_0087011c *= 2;
	}
	g_00c388b0 = count;

	m_60c->fn_00714020( m_610.Get(), 0xb, &request );
}

#include "unsorted/fn_005b76c9_class.h"
#include "unsorted/fn_005bc5a0_tree.h"
#include "unsorted/fn_005c45e7_Holder.h"
#include "unsorted/fn_005c4607_Holder.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tObject_005d27f1.h"

// HYPOTHESIS: the casts: the settings' two numbers are read by functions claimed on classes of
// their own, and the object 0x005d27f1 returns is tAddressMgr, whose method is called on it.
// FUNCTION: STARFLEETOP 0x005bbb07
void tMapCtlrS::fn_005bbb07( unsigned long param_1 )
{
	tOptex::tGuard guard( &m_18 );

	fn_005bb8c4( ( (fn_005c45e7_Holder*)&m_d0 )->FUN_005c45e7() );
	fn_005bb9d5( ( (fn_005c4607_Holder*)&m_d0 )->FUN_005c4607() );

	if( m_634 % m_640 == 0 && rand() % 100 < m_644 )
	{
		m_60c->fn_00714000( ( (tAddressMgr*)fn_005d27f1() )->GetMapRelayAddress().Get(), 0x1b, NULL );
	}
	m_634++;
}

long __fastcall fn_005c7f5d( tCurrentTime* param_1 );

// HYPOTHESIS: the casts: the caller knows this tMapCtlrS as fn_005bbbcb_Object, and the turn
// announcement's tCurrentTime by the type the folded accessor 0x0055e60f returns.
// FUNCTION: STARFLEETOP 0x005bbbcb
bool fn_005bbbcb_Object::fn_005bbbcb( c_004280f1* param_1 )
{
	tMapCtlrS* ctlr = (tMapCtlrS*)this;
	tOptex::tGuard guard( &ctlr->m_18 );

	bool result = false;
	if( fn_005c7f5d( (tCurrentTime*)param_1 ) != ctlr->m_63c )
	{
		if( ctlr->m_638++ % ctlr->m_648 == 0 )
		{
			result = true;
		}
		ctlr->m_63c = fn_005c7f5d( (tCurrentTime*)param_1 );
	}
	if( ctlr->m_64c )
	{
		ctlr->m_64c = false;
		result = true;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x005bbc61
void fn_005bbcab_owner::fn_005bbc61( int value )
{
	tOptex::tGuard guard( &m_18 );

	((fn_005a9959_object *)&m_7e0)->fn_005a9959( value );

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005bbcab
int *fn_005bbcab_owner::fn_005bbcab()
{
	tOptex::tGuard guard( &m_18 );

	return &m_7e0;
}

// HYPOTHESIS: this and the four like it below are the library tree's destructor.
// FUNCTION: STARFLEETOP 0x005bbccb
void fn_005bc161_tree::FUN_005bbccb()
{
	FUN_005bc161(begin(), end());
	::operator delete(_Head);
	_Head = 0, _Size = 0;
	::operator delete(_Nil);
	_Nil = 0;
}

// HYPOTHESIS: the element type is not known; the placeholder takes this function's address.
class fn_005bbd03_elem;

// MATCH-ONLY: the library's vector assign for a pointer vector, written out so that it has source
// lines in this unit.
// FUNCTION: STARFLEETOP 0x005bbd03
template<> void std::vector<fn_005bbd03_elem *>::assign( size_type _N, const value_type &_X ) { if ( size() < _N ) insert( end(), _N - size(), _X ); else if ( _N < size() ) erase( begin() + _N, end() ); }

// MATCH-ONLY: never read; taking the address makes VC6 emit the function above.
void (std::vector<fn_005bbd03_elem *>::*fn_005bbd03_use)( std::vector<fn_005bbd03_elem *>::size_type, fn_005bbd03_elem * const & ) = &std::vector<fn_005bbd03_elem *>::assign;

// HYPOTHESIS: the library's std::map operator[] for a map of IDs, with the map's insert expanded in
// it; the casts name the tree's insert (0x005bc5a0) and the value by the classes they are claimed on.
// FUNCTION: STARFLEETOP 0x005bbd62
fn_005bbd62_value& fn_005bbd62_owner::fn_005bbd62( const nDatabase::tID& id )
{
	fn_005bc5a0_tree::_Pairib ans = ( (fn_005bc5a0_tree*)this )->FUN_005bc5a0( fn_005bc091_entry( id, fn_005bc50f_record() ).m00 );
	return *(fn_005bbd62_value*)ans.first._Ptr->m10;
}

// FUNCTION: STARFLEETOP 0x005bbe0a
void fn_005bc1d5_tree::FUN_005bbe0a()
{
	FUN_005bc1d5(begin(), end());
	::operator delete(_Head);
	_Head = 0, _Size = 0;
	::operator delete(_Nil);
	_Nil = 0;
}

// HYPOTHESIS: the list's copy constructor, as std::list's: each of the other list's elements is
// inserted before the new list's first node.
// FUNCTION: STARFLEETOP 0x005bbecc
fn_0054dc44_list::fn_0054dc44_list( const fn_0054dc44_list& other )
	: field_0( other.field_0 ), head( fn_0054dc7e( 0, 0 ) ), size( 0 )
{
	fn_0054dc44_iterator where( head->next );
	fn_0054dc44_node* last = other.head;
	for( fn_0054dc44_node* node = last->next; node != last; node = node->next )
		fn_0054dc44( where, *(const fn_0054dc44_element*)node->value );
}

// FUNCTION: STARFLEETOP 0x005bbf18
void fn_005bc161_tree::FUN_005bbf18()
{
	FUN_005bc347(begin(), end());
	::operator delete(_Head);
	_Head = 0, _Size = 0;
	::operator delete(_Nil);
	_Nil = 0;
}

// MATCH-ONLY: the node insert is specialised in unsorted/tPanelMgr__tClearOnNextClickScene.cpp.
#include "unsorted/fn_0060b19d_insert.h"

// The game's out-of-line copy of the library's std::map operator[], for a map of two 4-byte types,
// with the map's insert inlined into it.
// HYPOTHESIS: key is int and value long; the insert it calls (0x0057f946) does not tell 4-byte
// types apart.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005bbf50
template<> long& std::map<int, long>::operator[]( const int& _Kv )
{
	iterator _P = insert( value_type( _Kv, long() ) ).first;
	return ( ( *_P ).second );
}

// FUNCTION: STARFLEETOP 0x005bbf79
void fn_005bc161_tree::FUN_005bbf79()
{
	FUN_005bc404(begin(), end());
	::operator delete(_Head);
	_Head = 0, _Size = 0;
	::operator delete(_Nil);
	_Nil = 0;
}

// HYPOTHESIS: the owner is unknown; it is a map of 4-byte types, or holds one at +0x0, and this
// member has the body of the map's operator[] with the insert left out of line.
class fn_005bbfb1_owner
{
public:
	long& fn_005bbfb1( const int& key );

	std::map<int, long>	m_00;
};

// FUNCTION: STARFLEETOP 0x005bbfb1
long& fn_005bbfb1_owner::fn_005bbfb1( const int& key )
{
	std::map<int, long>::iterator p = m_00.insert( std::map<int, long>::value_type( key, long() ) ).first;
	return ( ( *p ).second );
}

// FUNCTION: STARFLEETOP 0x005bbfda
void fn_005bc161_tree::FUN_005bbfda()
{
	FUN_005bc49b(begin(), end());
	::operator delete(_Head);
	_Head = 0, _Size = 0;
	::operator delete(_Nil);
	_Nil = 0;
}

// MATCH-ONLY: the caller of 0x005bbf50 is not written yet; VC6 emits the specialization only
// once the class is instantiated. Drop this line when the caller lands.
template class std::map<int, long>;

#include <vector>

#include "unsorted/fn_005bc938_elem.h"

// MATCH-ONLY: the library's copy constructor of std::vector< fn_005bc938_elem > (0x20-byte
// elements), written out as the instance's explicit specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x005bbe42
template<>
std::vector< fn_005bc938_elem >::vector( const std::vector< fn_005bc938_elem >& x )
	: allocator( x.allocator )
{
	_First = allocator.allocate( x.size(), (void*)0 );
	fn_005bc938_elem* last = x._Last;
	fn_005bc938_elem* src = x._First;
	fn_005bc938_elem* dst = _First;
	for( ; src != last; ++dst, ++src )
		FUN_005ab4ac( dst, *src );
	_Last = dst;
	_End = dst;
}

// MATCH-ONLY: never called; it makes the compiler emit the copy constructor above out of line.
std::vector< fn_005bc938_elem > fn_005bbe42_use( const std::vector< fn_005bc938_elem >& x )
{
	return x;
}

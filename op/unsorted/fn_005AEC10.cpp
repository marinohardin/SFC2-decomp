// Unit:      unsorted/fn_005AEC10.cpp
// Functions: 0x005aec10 to 0x005aedc3, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <algorithm>
#include <vector>

#include "Common/Thread/AccessPointer.h"
#include "unsorted/fn_0042b0fd_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0053e0e7_assign.h"
#include "unsorted/fn_005af139_object.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_005af141_object.h"
#include "unsorted/fn_005af201_vector.h"
#include "unsorted/fn_005b69e9_element.h"
#include "unsorted/nAsyncMapProcedures__tMoveAIs.h"
#include "unsorted/nAsyncMapProcedures__tTurnBreak.h"
#include "unsorted/tCurrentTime.h"

// Defined in unsorted/fn_005C7EAC.cpp.
long __fastcall fn_005c7fb7( tCurrentTime* param_1 );

// The characters' sort and its order, both defined in unsorted/fn_005AF000.cpp.
typedef bool (*fn_005afb95_predicate)( const tServCharacter&, const tServCharacter& );
bool fn_005af00b( const tServCharacter& a, const tServCharacter& b );
namespace std
{
template<> void _Sort_0( tServCharacter* _F, tServCharacter* _L, fn_005afb95_predicate _P, tServCharacter* );
}

// Defined in unsorted/fn_0053D691.cpp and unsorted/fn_005AF000.cpp.
template<> std::vector< nDatabase::tID >::~vector();
template<> std::vector< fn_005af139_object >::~vector();
template<> void std::vector< fn_005af139_object >::resize( size_type _N, const fn_005af139_object& _X );
template<> std::vector< fn_005af139_object >::iterator std::vector< fn_005af139_object >::erase( iterator _F, iterator _L );
#include "unsorted/fn_005af317_insert.h"

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// HYPOTHESIS: a number, a second word and the IDs gathered for the entry; its class is not known.
struct fn_005aec10_element
{
	int field_00;
	int field_04;
	fn_0042b0fd_owner field_08;
};

// Numbers the elements from zero and empties each one.
// HYPOTHESIS: a free function; its caller and its name are not known.
// FUNCTION: STARFLEETOP 0x005aec10
void __stdcall fn_005aec10( std::vector< fn_005aec10_element >& elements )
{
	int index = 0;
	for( std::vector< fn_005aec10_element >::iterator i = elements.begin(); i != elements.end(); ++i )
	{
		i->field_00 = index;
		i->field_04 = 0;
		i->field_08.clear();
		++index;
	}
}

// HYPOTHESIS: the battle that 0x005aec54 adds to field_44: the element of that vector
// (fn_005bb6fc_element) with the constructor that this use shows.
struct fn_005aec54_battle
{
	fn_005aec54_battle( int kind, const tHexPoint& location, int owner, int other )
		: field_00( kind ), field_04( location ), field_18( owner ), field_1c( other ) {}

	int field_00;
	tHexPoint field_04;
	int field_18;
	int field_1c;
};

// Decides who holds a hex from the totals of its entries, hands the IDs of the others to
// field_54, and adds the result to field_44.
// HYPOTHESIS: the meaning of the kinds 0 to 3 and of the number 0x17 is not known.
// MATCH-ONLY: the local list is declared as fn_005717f7_vector for the name of its destructor
// (0x00571a7a); the casts name the library vector it stands for and the two claimed push_backs.
// HYPOTHESIS: not exact. The second "owner = 0x17" is 3 bytes the original does not have, and
// owner and total sit in each other's registers (edi and ebx). Without it VC6 keeps this and roll
// in ebx, owner on the stack, and the last block at the end instead of after "kind = 2".
// FUNCTION: STARFLEETOP 0x005aec54
void nAsyncMapProcedures::tMoveAIs::fn_005aec54( const tHexPoint& location, std::vector<fn_005af139_object>& entries )
{
	int owner = 0x17;
	int kind = 0;
	int total = 0;
	fn_005717f7_vector list;
	std::vector< fn_005af139_object* >& candidates = (std::vector< fn_005af139_object* >&)list;

	for( std::vector< fn_005af139_object >::iterator i = entries.begin(); i != entries.end(); ++i )
	{
		if( (unsigned int)i->field_00.second.first > 0 )
		{
			total += i->field_00.second.first;
			( (fn_005af306_vector&)list ).push_back( (const fn_005af306_element&)i );
		}
	}

	int count = candidates.size();
	if( count == 1 )
	{
		fn_005af139_object* chosen = candidates[0];
		owner = chosen->field_00.first;
		if( rand() % 100 < 75 )
			kind = 2;
		else
		{
			kind = 3;
			( (fn_005bbbcb_Object*)field_54 )->fn_005bb86e( &chosen->field_00.second.second );
		}
	}
	else if( count > 1 )
	{
		int roll = rand() % total;
		int sum = 0;
		owner = 0x17;
		fn_005af139_object* chosen = entries.end();
		for( std::vector< fn_005af139_object* >::iterator j = candidates.begin(); j != candidates.end(); ++j )
		{
			if( (*j)->field_00.second.first > 0 )
			{
				sum += (*j)->field_00.second.first;
				if( roll < sum )
				{
					fn_005af139_object* entry = *j;
					owner = entry->field_00.first;
					chosen = entry;
					kind = 1;
					break;
				}
			}
		}
		for( std::vector< fn_005af139_object* >::iterator k = candidates.begin(); k != candidates.end(); ++k )
		{
			if( *k != chosen )
				( (fn_005bbbcb_Object*)field_54 )->fn_005bb86e( &(*k)->field_00.second.second );
		}
	}

	( (fn_005af201_vector&)field_44 ).push_back( (const fn_005af201_element&)fn_005aec54_battle( kind, location, owner, 0x17 ) );
}

// HYPOTHESIS: the entry as 0x005aedc3 builds the empty one: the second number is left unset.
struct fn_005aedc3_entry
{
	fn_005aedc3_entry() : field_00( 0 ) {}

	int field_00;
	int field_04;
	std::vector< nDatabase::tID > field_08;
};

// MATCH-ONLY: 0x005aec10 is called with this in ecx, as a member; it is claimed as a __stdcall
// function. A __fastcall function passes a struct argument on the stack, which gives that call
// under the one symbol it has.
struct fn_005aec10_argument
{
	std::vector< fn_005af139_object >* entries;
};
typedef void (__fastcall* fn_005aec10_member)( nAsyncMapProcedures::tMoveAIs*, fn_005aec10_argument );

inline void fn_005aec10_call( nAsyncMapProcedures::tMoveAIs* object, std::vector< fn_005af139_object >& entries )
{
	fn_005aec10_argument argument;
	argument.entries = &entries;
	( (fn_005aec10_member)fn_005aec10 )( object, argument );
}

// The character by the class that its accessors are claimed on.
// MATCH-ONLY: an inline function, not a cast at each use: with these inline calls VC6 leaves the
// constructor of the empty entry's vector (0x0056ee33) out of line, as the original does.
inline fn_005430ad_owner* fn_005aedc3_character( tServCharacter* character )
{
	return (fn_005430ad_owner*)character;
}

// Sorts the characters by hex and, for each hex that is not in field_84, gathers per entry the
// squared totals and the IDs of its characters, and hands them to 0x005aec54.
// MATCH-ONLY: the casts name the folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x005aedc3
void nAsyncMapProcedures::tMoveAIs::fn_005aedc3()
{
	std::sort( field_58.begin(), field_58.end(), fn_005af00b );
	if( field_58.size() == 0 )
		return;

	std::vector< fn_005af139_object > entries;
	entries.resize( 25, (const fn_005af139_object&)fn_005aedc3_entry() );
	fn_005aec10_call( this, entries );

	std::vector< tServCharacter >::iterator i = field_58.begin();
	tHexPoint location = fn_005aedc3_character( i )->fn_005434b1();
	while( i != field_58.end() )
	{
		int index = fn_005aedc3_character( i )->fn_005434a3();
		int total = 0;
		for( std::vector< fn_005419e4_entry >::const_iterator j = ( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)fn_005aedc3_character( i )->fn_005434f7() ).begin();
			 j != ( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)fn_005aedc3_character( i )->fn_005434f7() ).end();
			 ++j )
		{
			total += fn_005c7fb7( (tCurrentTime*)j );
		}
		entries[index].field_00.second.first += total * total;
		entries[index].field_00.second.second.push_back( i->GetID() );
		++i;
		if( i == field_58.end() || !( (fn_005b69e9_element&)fn_005aedc3_character( i )->fn_005434b1() ).fn_005b69e9( (int)&location ) )
		{
			if( !( (fn_005af141_object*)this )->fn_005af141( (int)&location ) )
			{
				fn_005aec54( location, entries );
				fn_005aec10_call( this, entries );
				if( i != field_58.end() )
					location = fn_005aedc3_character( i )->fn_005434b1();
			}
		}
	}
}

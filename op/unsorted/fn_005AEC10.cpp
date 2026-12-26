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
#include "unsorted/fn_005af141_object.h"
#include "unsorted/fn_005b69e9_element.h"
#include "unsorted/nAsyncMapProcedures__tMoveAIs.h"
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

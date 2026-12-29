// Unit:      unsorted/tNetMsg_kGetItemAmountFromStoresAtMark_00442B3B.cpp
// Functions: 0x00442b3b to 0x00442b3b, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tNetMsg_kGetItemAmountFromStoresAtMark.h"
#include <vector>

// The entry type the symbol table names for the folded push_back of pointer vectors (0x00534e70).
class fn_00534461_entry;
template<> void std::vector< fn_00534461_entry* >::push_back( fn_00534461_entry* const& _X );

// HYPOTHESIS: a 16-byte record (ID, a word, amount, direction) with the defaults the allocation
// stores, laid out as the elements 0x00442325 reads; its real name is not known.
struct fn_00442b3b_entry
{
	fn_00442b3b_entry() : field_0x0( -1 ), field_0x4( 0 ), field_0x8( 0 ), field_0xc( 1 ) {}

	int	field_0x0;
	int	field_0x4;
	int	field_0x8;
	unsigned char	field_0xc;
};

// FUNCTION: STARFLEETOP 0x00442b3b
void tNetMsg_kGetItemAmountFromStoresAtMark::fn_00442b3b( int a, int b, int c, int d )
{
	// HYPOTHESIS: the object reached here holds a vector of entry pointers at +0xc, past the
	// message's own members, as in 0x004423ac.
	// MATCH-ONLY: the cast is repeated at each use; bound to a local, this leaves its register.
	bool found = false;
	unsigned char direction = (unsigned char)d;
	for( std::vector< fn_00534461_entry* >::iterator it = ((std::vector< fn_00534461_entry* > *)((char *)this + 0xc))->begin(); it != ((std::vector< fn_00534461_entry* > *)((char *)this + 0xc))->end(); ++it )
	{
		fn_00442b3b_entry *entry = (fn_00442b3b_entry *)*it;
		if( entry->field_0x0 == a )
		{
			entry->field_0x8 = (unsigned char)c;
			entry->field_0xc = direction;
			found = true;
		}
	}
	if( !found )
	{
		fn_00442b3b_entry *entry = new fn_00442b3b_entry;
		entry->field_0x0 = a;
		entry->field_0x8 = (unsigned char)c;
		entry->field_0xc = direction;
		((std::vector< fn_00534461_entry* > *)((char *)this + 0xc))->push_back( (fn_00534461_entry* const&)entry );
	}
}

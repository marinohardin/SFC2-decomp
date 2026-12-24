// Unit:      unsorted/fn_00443F52.cpp
// Functions: 0x00443f52 to 0x00443f52, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <vector>

// The entry type the symbol table names for the folded push_back of pointer vectors (0x00534e70).
class fn_00534461_entry;
template<> void std::vector< fn_00534461_entry* >::insert( iterator _P, size_type _M, fn_00534461_entry* const& _X );
// HYPOTHESIS: a 12-byte record (key, value, flag) whose defaults the allocation below stores
// (-1, 100.0, true); its real name is not known.
struct fn_00443f52_entry
{
	fn_00443f52_entry() : key( -1 ), value( 100.0f ), flag( true ) {}

	int	key;
	float	value;
	bool	flag;
};

// HYPOTHESIS: the owner is unknown; the shape is the only evidence: a vector of entry pointers
// at +0xc.
class fn_00443f52_owner
{
public:
	void fn_00443f52( int key, float value, bool flag );

	char	pad00[0xc];
	std::vector< fn_00534461_entry* >	fEntries;
};

// FUNCTION: STARFLEETOP 0x00443f52
void fn_00443f52_owner::fn_00443f52( int key, float value, bool flag )
{
	bool found = false;
	for( std::vector< fn_00534461_entry* >::iterator it = fEntries.begin(); it != fEntries.end(); ++it )
	{
		fn_00443f52_entry* entry = (fn_00443f52_entry*)*it;
		if( entry->key == key )
		{
			entry->value = value;
			entry->flag = flag;
			found = true;
		}
	}
	if( !found )
	{
		fn_00443f52_entry* entry = new fn_00443f52_entry;
		entry->key = key;
		entry->value = value;
		entry->flag = flag;
		fEntries.push_back( (fn_00534461_entry* const&)entry );
	}
}

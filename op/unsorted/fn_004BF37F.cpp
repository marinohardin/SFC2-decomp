// Unit:      unsorted/fn_004BF37F.cpp
// Functions: 0x004bf37f to 0x004bf3d3, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTallyGroup.h"

#include "unsorted/fn_004bf37f_owner.h"



































// FUNCTION: STARFLEETOP 0x004bf37f
void fn_004bf37f_owner::fn_004bf37f( int count )
{
	if( count != m_114 )
	{
		fn_004bf37f_node *node = m_24;
		fn_004bf37f_node *last;
		m_114 = count;
		while( node )
		{
			node->vfunction38( 1 );
			last = node;
			node = node->m_04;
		}
		node = last;
		for( int i = 0; node && i < count; i++ )
		{
			node->vfunction38( 0 );
			node = node->m_08;
		}
	}
}

// HYPOTHESIS: a group derived from tTallyGroup that only replaces the destructor (0x004bf43a);
// its name is not recovered.
class fn_004bf3d3_owner : public tTallyGroup
{
public:
	virtual ~fn_004bf3d3_owner();
};

// FUNCTION: STARFLEETOP 0x004bf3d3
fn_004bf3d3_owner *fn_004bf3d3()
{
	return new fn_004bf3d3_owner;
}

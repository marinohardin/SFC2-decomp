// Unit:      unsorted/fn_004BF37F.cpp
// Functions: 0x004bf37f to 0x004bf3d3, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTallyGroup.h"

// HYPOTHESIS: the owner and the node are unknown; the shape is the only evidence. The node's
// virtual at +0x38 takes a flag, and the nodes are linked both ways (+4 next, +8 previous).
class fn_004bf37f_node
{
public:
	virtual void vfunction00();
	virtual void vfunction04();
	virtual void vfunction08();
	virtual void vfunction0c();
	virtual void vfunction10();
	virtual void vfunction14();
	virtual void vfunction18();
	virtual void vfunction1c();
	virtual void vfunction20();
	virtual void vfunction24();
	virtual void vfunction28();
	virtual void vfunction2c();
	virtual void vfunction30();
	virtual void vfunction34();
	virtual void vfunction38( int flag );

	fn_004bf37f_node *m_04;
	fn_004bf37f_node *m_08;
};

class fn_004bf37f_owner
{
public:
	void fn_004bf37f( int count );

	char m_00[0x24];
	fn_004bf37f_node *m_24;
	char m_28[0x114 - 0x28];
	int m_114;
};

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

// Unit:      unsorted/fn_004BF000.cpp
// Functions: 0x004bf26c to 0x004bf2c3, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tTallyGroup.h"

// HYPOTHESIS: the owner and the node are unknown (the owner's +0x110 is tTallyGroup's, so it is
// likely a tTallyGroup); the shape is the only evidence. The node's slot 14 takes a flag.
class fn_004bf26c_node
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
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14(int a1);

	fn_004bf26c_node *m_4;
	fn_004bf26c_node *m_8;
};

class fn_004bf26c_owner
{
public:
	void fn_004bf26c(unsigned int count);

	char pad00[0x24];
	fn_004bf26c_node *m_24;
	char pad28[0x110 - 0x28];
	unsigned int m_110;
};

// FUNCTION: STARFLEETOP 0x004bf26c
void fn_004bf26c_owner::fn_004bf26c(unsigned int count)
{
	if (count > 0 && count != m_110)
	{
		fn_004bf26c_node *node = m_24;
		while (node->m_4)
		{
			node->vfunction14(1);
			node = node->m_4;
		}
		unsigned int index = 0;
		while (node && index < count)
		{
			node->vfunction14(0);
			node = node->m_8;
			index++;
		}
		m_110 = count;
	}
}

// HYPOTHESIS: a factory for tTallyGroup; the symbol table gives it no name.
// FUNCTION: STARFLEETOP 0x004bf2c3
tTallyGroup *fn_004bf2c3()
{
	return new tTallyGroup;
}

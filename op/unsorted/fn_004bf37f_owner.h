//	fn_004bf37f_owner.h: the owner of 0x004bf37f.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004bf37f_owner_h
#define fn_004bf37f_owner_h 1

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

#endif	// fn_004bf37f_owner_h

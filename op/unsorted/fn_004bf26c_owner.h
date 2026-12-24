//	fn_004bf26c_owner.h: the owner of 0x004bf26c.
//	Moved from unsorted/fn_004BF000.cpp so unsorted/fn_004D4000.cpp can call it.

#ifndef fn_004bf26c_owner_h
#define fn_004bf26c_owner_h 1

class fn_004bf26c_node;

class fn_004bf26c_owner
{
public:
	void fn_004bf26c(unsigned int count);

	char pad00[0x24];
	fn_004bf26c_node *m_24;
	char pad28[0x110 - 0x28];
	unsigned int m_110;
};

#endif	// fn_004bf26c_owner_h

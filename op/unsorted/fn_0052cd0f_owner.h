//	fn_0052cd0f_owner.h: the owner of 0x0052cd0f and 0x0052ce47.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0052cd0f_owner_h
#define fn_0052cd0f_owner_h 1

class tObject_0096ed60;

// HYPOTHESIS: the object at +0x48; the symbol table gives no class for its members 0x005310b7
// and 0x00531306. fn_0052D000.cpp holds a stand-in for the same object (fn_00531322_elem); both
// belong in one shared declaration in tObject_0096ed60.h.
class fn_0052cd0f_elem
{
public:
	int fn_005310b7(int);
	bool fn_00531306(int);

	char	pad00[0x198];
	tObject_0096ed60 *	m_198;	// HYPOTHESIS: 0x005310b7 calls 0x0052ce67 on it
};

// HYPOTHESIS: the owner reads the same guards as 0x0052ccf9; the symbol table gives these two
// no class.
class fn_0052cd0f_owner
{
public:
	int fn_0052cd0f(int a1);
	bool fn_0052ce47(int a1);

	char	pad00[0x48];
	fn_0052cd0f_elem *	m_48;
};

#endif	// fn_0052cd0f_owner_h

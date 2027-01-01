//	tRankTable_0096ed60.h: the object at 0x0096ed60 under the name tSFCPlayer calls it by.
// Evidence:  0x0052daa6 and its caller in unsorted/tSFCPlayer.cpp (original name and file unknown)

#ifndef tRankTable_0096ed60_h
#define tRankTable_0096ed60_h 1

class fn_00534950_object;

// HYPOTHESIS: the object at 0x0096ed60 is also declared (with another member) inside
// tEntityMgr.cpp under another name, which tSFCPlayer.cpp may not share; fn_0052daa6 maps the
// player's (m_84b8, prestige) pair to a rank. To be merged into one declaration.
class tRankTable_0096ed60
{
public:
	int fn_0052daa6(int param_1, int param_2);

	char	m_00[0x50];
	fn_00534950_object *	m_50;
};

#endif // tRankTable_0096ed60_h

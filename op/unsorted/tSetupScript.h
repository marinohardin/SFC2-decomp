//	tSetupScript.h: tSetupScript, shared with the unit of 0x00534fc1.
// Evidence:  class (RTTI; original file unknown)

#ifndef tSetupScript_h
#define tSetupScript_h 1

#include <string>

// HYPOTHESIS: the class of tSetupScript's two members has no name in the exe; only its
// constructor (0x005297a0), its destructor (0x0052b2d1) and its size, the distance between the
// two members, are used.
class fn_0052b2d1_Member
{
public:
	fn_0052b2d1_Member();
	~fn_0052b2d1_Member();

	// HYPOTHESIS: the three strings are the members the destructor destroys; the rest is not known.
	std::string m_0;
	char m_10[0x14f8 - 0x10];
	std::string m_14f8;
	std::string m_1508;
	char m_1518[0x1528 - 0x1518];
};

class tString;

class tSetupScript
{
public:
	tSetupScript();
	virtual ~tSetupScript();

	// HYPOTHESIS: chooses the script to run, by name or from the session's settings, and tells the
	// other players; returns 0, or -1 when there is no script. The symbol table calls this
	// tNetMsg::~tNetMsg, from the message's vtable; the ten bytes it writes are m_2a54.
	int fn_00534fc1( const char *aName, bool aRefresh, int aKind );

	// HYPOTHESIS: two members 0x00480abf calls on the object at 0x00c2f468 with a ship's name, its
	// place in the list and its ID; the second takes one more value first. The types of the two
	// zeroes and the return types are not known.
	void fn_0053533e( const char *aName, int aIndex, int a3, int a4, unsigned long aID );
	void fn_0053535f( int a1, const char *aName, int aIndex, int a4, int a5, unsigned long aID );

	// HYPOTHESIS: two members 0x00480677 calls with a team's index and one or two of its values, the
	// first with a name too. The return types are not known.
	void fn_005352d5( tString aName, int aIndex, int a3 );
	void fn_005353e7( int aIndex, int a2, int a3 );

	// HYPOTHESIS: fills the first member, keeps the flag and hands the member to the object at
	// 0x0096ed60.
	void fn_005351c1( bool a1 );
	void fn_005351f5( fn_0052b2d1_Member *aMember );

	fn_0052b2d1_Member m_4;
	fn_0052b2d1_Member m_152c;
	// HYPOTHESIS: the size is the extent of the stores in fn_004309ad.
	char m_2a54[0xa];
	// HYPOTHESIS: the two values 0x005352d5 keeps.
	int m_2a60;
	int m_2a64;
};

#endif	// tSetupScript_h

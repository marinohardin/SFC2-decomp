//	tSetupScript.h: tSetupScript, shared with the unit of 0x00534fc1.
// Evidence:  class (RTTI; original file unknown)

#ifndef tSetupScript_h
#define tSetupScript_h 1

#include <string>

#include "unsorted/fn_004309ad_Object.h"
#include "unsorted/fn_005cf073_owner.h"
#include "unsorted/tShipInGame.h"

// HYPOTHESIS: the twenty objects of 0x14 bytes at +0x228 of the class below; only the call of
// 0x005cf073 on each is evidence.
// MATCH-ONLY: an inline constructor, so the call is made while the members are built.
class fn_005297a0_Element : public fn_005cf073_owner
{
public:
	fn_005297a0_Element() { fn_005cf073(); }
	char m_00[0x14];
};

// HYPOTHESIS: the class of tSetupScript's two members has no name in the exe; only its
// constructor (0x005297a0), its destructor (0x0052b2d1) and its size, the distance between the
// two members, are used.
class fn_0052b2d1_Member
{
public:
	fn_0052b2d1_Member();
	~fn_0052b2d1_Member();

	// HYPOTHESIS: the three strings are the members the destructor destroys, the arrays those the
	// constructor builds; the rest is split as the assignment 0x0052c08f copies it.
	std::string m_0;
	int m_10;
	int m_14;
	int m_18;
	int m_1c;
	int m_20;
	int m_24;
	int m_28;
	int m_2c[26];
	int m_94[26];
	int m_fc;
	int m_100;
	int m_104;
	int m_108;
	int m_10c;
	int m_110[3];
	tShipInGame m_11c[3];
	int m_1f4;
	int m_1f8[11];
	int m_224;
	fn_005297a0_Element m_228[20];
	char m_3b8;
	int m_3bc;
	int m_3c0[16];
	int m_400;
	tShipInGame m_404[60];
	int m_14e4;
	int m_14e8;
	int m_14ec;
	int m_14f0;
	int m_14f4;
	std::string m_14f8;
	std::string m_1508;
	int m_1518;
	int m_151c;
	int m_1520;
	int m_1524;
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
	// The session's settings. The constructor (0x00534eb9) builds them before it stores the vftable,
	// so they are an object with a constructor and not plain bytes.
	fn_004309ad_Object m_2a54;
	// HYPOTHESIS: the two values 0x005352d5 keeps.
	int m_2a60;
	int m_2a64;
};

#endif	// tSetupScript_h

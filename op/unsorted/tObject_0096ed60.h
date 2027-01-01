//	tObject_0096ed60.h: the global object at 0x0096ed60.
// Evidence:  calls (original name and file unknown)

#ifndef tObject_0096ed60_h
#define tObject_0096ed60_h 1

#include "Common/BaseTypes.h"
#include <xstring>	// std::string,without the locale statics <string> brings in

#include "unsorted/fn_0052dbc7_owner.h"

class tString;
class fn_0052b2d1_Member;
class fn_0052e3a5_owner;
class fn_0052dadd_owner;
struct tShipSystemsInfo;
struct fn_0052c900_ship;
struct fn_0052c48f_message;

// HYPOTHESIS: a ship the mission asks for, 0x48 bytes; 0x0052ea12 copies one into the record below
// and 0x0045c2be takes it. Only the members 0x0052ea12 reads are placed.
struct fn_0045c2be_arg
{
	const char *	m_00;	// the name of the ship's type
	int		m_04;
	int		m_08;
	int		m_0c;
	char	m_10[0x20 - 0x10];
	int		m_20;
	int		m_24;
	int		m_28;		// an entity's ID, when m_2c is set
	char	m_2c;
	char	m_2d[0x40 - 0x2d];
	int		m_40;
	int		m_44;
};

// HYPOTHESIS: the record 0x0052ccf9 returns; only the members 0x0060c1c7 reads are placed.
// m_1c is a kind (0, 1 and 2 are handled); m_3c0 is passed to slot 49 of the object at
// 0x0092deb4 as text.
class C_0052ccf9
{
public:
	char	m_00[0x1c];
	int		m_1c;
	char	m_20[0xfc - 0x20];
	int		m_fc;
	int		m_100;
	char	m_104[0x108 - 0x104];
	int		m_108;
	char	m_10c[0x3bc - 0x10c];
	int		m_3bc;		// HYPOTHESIS: the mission's result as flags (0x0052c995)
	char	m_3c0[4];
	char	m_3c4[0x400 - 0x3c4];
	int		m_400;		// how many entries of m_404 are used
	fn_0045c2be_arg	m_404[60];	// HYPOTHESIS: 60 is what fits before m_14ec
	char	m_14e4[0x14ec - 0x14e4];
	int		m_14ec;		// an index into m_404, or -1
	int		m_14f0;		// 0x0053080e stores its last argument here
	int		m_14f4;		// HYPOTHESIS: 0x0052c995 posts it in place of its default unless negative
	char	m_14f8[0x1508 - 0x14f8];
	// HYPOTHESIS: a std::string (0x004ab0f1 compares it with a mission title); left as bytes, so
	// that this header does not need <string>.
	char	m_1508[0x10];
	// HYPOTHESIS: 0x0052c03b calls it on the object's own record with the record it fills; it
	// returns this, as an assignment does.
	C_0052ccf9 &	fn_0052c08f(C_0052ccf9 *aRecord);
};

// HYPOTHESIS: the object at 0x0096ed60; name unknown.
class tObject_0096ed60
{
public:
	// HYPOTHESIS: takes a text and a flag; tEntityMgr passes the value on to 0x0092deb4's slot 74.
	int32 fn_0052ca48(char *aText, int32 aFlag);
	// HYPOTHESIS: 0x0052ca48 returns with ret 4, so it takes the text alone, as 0x0060cb1b
	// calls it; the form above, used by tEntityMgr, is likely wrong (its 1 may belong to the
	// outer call) and waits for that unit.
	int32 fn_0052ca48(char *aText);
	// HYPOTHESIS: fills the caller's record from the mission; false when there is none.
	bool fn_0052c03b(C_0052ccf9 *aRecord);
	// HYPOTHESIS: puts a timer in the vector at +0x34: a key, the clock it runs on (0 or 1), a time.
	void fn_0052c2d2(fn_0052dadd_owner aKey, int aClock, float aTime);
	// HYPOTHESIS: reports event 0x20 for every timer that has run out, and frees its entry.
	void fn_0052c3ae();
	// HYPOTHESIS: hands a mission text to the communications officers of the player's ships. The
	// code reads no object, so it could also be a __stdcall free function.
	void fn_0052c48f(fn_0052c48f_message *aMessage);
	// HYPOTHESIS: clears the flag of every entry of the vector at +0x34 that has this key.
	void fn_0052c36b(fn_0052dadd_owner aKey);
	// HYPOTHESIS: marks a player as ready and, when all are, sends message 0x44.
	void fn_0052c5e6(int aPlayer);
#ifdef tObject_0096ed60_fn_0052b327
	// MATCH-ONLY: only the unit of 0x0052b327 sees these two.
	// HYPOTHESIS: handles a message for the mission: its header, whose command picks the message, and
	// the bytes to read the message from; false when the command is not one of the mission's.
	bool fn_0052b327(tNetMsg_Header *aHeader, const unsigned char *aBuffer);
	void fn_0052c692();	// 0x0052b327 calls it with no arguments and uses no result
#endif
	void fn_0052be58();	// 0x00484340 calls it with no arguments and uses no result
	bool fn_0052c2bc();	// 0x00495e90 calls it with no arguments and uses no result
	// HYPOTHESIS: takes a team and its race (0x0060cb1b); the result is not used there.
	void fn_0052c64e(int32 aTeam, int32 aRace);
	// HYPOTHESIS: as 0x0052c64e, with the second flag set.
	void fn_0052c670(int32 aTeam, int32 aRace);
	// HYPOTHESIS: passes four values to the mission script; false when there is none.
	bool fn_0052c6ac(int a1, int a2, int a3, int a4);
	// HYPOTHESIS: hands a value to the mission script.
	void fn_0052c8e4(int a1);
	// HYPOTHESIS: builds a ship-system event and sends it; the symbol table calls 0x0052c6cf
	// tNetMsg::~tNetMsg (from the message's vtable), but it takes 13 arguments.
	void fn_0052c6cf(int32 aTeam, int32 aShipID, int32 aAction, int32 aInt0, int32 aInt1,
		int32 aInt2, int32 aInt3, int32 aInt4, float aFloat0, float aFloat1, float aFloat2,
		float aFloat3, float aFloat4);
	// HYPOTHESIS: the same event with no ship and no team argument; the symbol table calls this
	// one tNetMsg::~tNetMsg too.
	void fn_0052c7cc(int32 aAction, int32 aInt0, int32 aInt1, int32 aInt2, int32 aInt3,
		int32 aInt4, float aFloat0, float aFloat1, float aFloat2, float aFloat3, float aFloat4);
	// HYPOTHESIS: hands the event to this machine's own mission script.
	void fn_0052c8c8(tShipSystemsInfo *aInfo);
	// HYPOTHESIS: adds the value of the named ship's class to its team's sum and hands the ship to
	// the mission script.
	void fn_0052c900(fn_0052c900_ship *aShip);
	// HYPOTHESIS: copies the mission's result into the record, posts the message for it and starts
	// its music.
	void fn_0052c995();
	int fn_0052c39f();	// HYPOTHESIS: 0x0046ed6a sends the value to the other players.
	void fn_0052bf32();	// HYPOTHESIS: 0x0047b31b uses no result
	// HYPOTHESIS: loads the script library of this name; false when that fails.
	bool fn_0052bf92(const char *aName);
	C_0052ccf9 *fn_0052ccf9();
	// HYPOTHESIS: takes the first member of the object at 0x00c2f468 (0x005351c1).
	void fn_0052c03b(fn_0052b2d1_Member *aMember);
	// HYPOTHESIS: 0x0052ea12 passes a ship of the mission and takes a type name from the string.
	void fn_0052ca57(fn_0045c2be_arg *aShip, std::string *aName);
	// HYPOTHESIS: the mission title; 0x0060c51d copies it into a tString.
	tString &fn_0052cd2f();
	// HYPOTHESIS: a count and an entry by index; 0x0060c1c7 walks indices count-1 down to 0.
	int fn_0052ce1a();
	int fn_0052ce21(int index);
	int fn_0052ce32();
	int fn_0052ce39();
	int fn_0052ce40();
	int fn_0052ce67(int entry);
	// HYPOTHESIS: 0x0053080e passes a tString's address and assigns a tString from the result, so
	// the form above, used by 0x0060c1c7, is likely the same with pointers and waits for that unit.
	tString *fn_0052ce67(tString *aText);
	// HYPOTHESIS: the text that stands for a tag of a mission text (0x0052ce67).
	tString fn_0052d40e(const tString &aTag);
#ifdef tObject_0096ed60_fn_0052d40e
	// MATCH-ONLY: only the units of these texts see them; with them 0x00458b0c loads two globals in the
	// other order.
	// The texts 0x0052d40e takes from itself: three for a race, a rank's and a ship class's, and the
	// entry of a text group that the rank's is read from. None of them reads this.
	tString fn_0052cf9c(int aRace);
	tString fn_0052d0f5(int aRace);
	tString fn_0052d1c2(int aRank, int aRace);
	tString fn_0052d203(int index);
	tString fn_0052d224(int aRace);
	tString fn_0052d3a3(char* aGroup, long aIndex);
#endif
	// HYPOTHESIS: 0x00522e1b loads this object into ecx before the call; the code returns ret 8.
	int fn_0052dab9(int param_1, int param_2);
	// HYPOTHESIS: reports an event of a kind (one bit, 0x8000 for the speed bar, 0x004c010b); six
	// ints and five floats, as its callers push them. The other arguments' meaning is not known.
	void fn_0052c7cc(int kind, int param_2, int param_3, int param_4, int param_5, int param_6,
		float param_7, float param_8, float param_9, float param_10, float param_11);
	// HYPOTHESIS: a rank's title and its cost (-1 when there is none), then the same for a special
	// rank (0x7fffffff when there is none); a is slot 39's value of the object at 0x0092deb4.
	const tString &fn_0052da5a(int a, int rank);
	int fn_0052da6d(int a, int rank);
	const tString &fn_0052da80(int a, int rank);
	int fn_0052da93(int a, int rank);
#if defined(TOBJECT_0096ED60_FN_0052C69F) || defined(tObject_0096ed60_fn_0052b327)
	// MATCH-ONLY: declared for its own unit and unsorted/fn_00458736.cpp alone, as this header is
	// widely included.
	void fn_0052c69f();
#endif
#ifdef TOBJECT_0096ED60_FN_0052C69F
	// HYPOTHESIS: takes a message that 0x00458b0c does not handle itself.
	void fn_0052b327(struct tNetMsg_Header *aHeader, const unsigned char *aBuffer);
#endif

	// HYPOTHESIS: only the members 0x0052be58, 0x0052bf32 and 0x0052bf92 use are placed; the
	// arrays have an entry per team (0x0052c5e6, 0x0052c64e).
	char	m_00[0x34];
	fn_0052dbc7_owner	m_34;
	char	m_40[0x44 - 0x40];
	bool	m_44;
	fn_0052e3a5_owner *	m_48;
	char	m_4c[0xa8 - 0x4c];
	bool	m_a8;
	bool	m_a9[20];
	bool	m_bd[20];
	bool	m_d1[20];
	int		m_e8[20];
	int		m_138[20];
	char	m_188[0x32c - 0x188];
	bool	m_32c;
};

extern tObject_0096ed60 gObject_0096ed60;

#endif // tObject_0096ed60_h

//	fn_0090bed4_Object.h: the object the pointer at 0x0090bed4 names.
// Evidence:  calls from tSfcApp3d and the fleet entry (original name and file unknown)

#ifndef fn_0090bed4_Object_h
#define fn_0090bed4_Object_h 1

#include <list>

class tEntity;
class tObject_005235a7;
class fn_004e2b02_ship_type;
class tCommandDestination;
class tObject_0051c7af;
class tAIData;

// HYPOTHESIS: the object at +0x218 of the object below; 0x00523100 forwards to its 0x00520e30.
// Its size is unknown.
class tObject_00520e30 {
public:
	void fn_00520e30();
};

// HYPOTHESIS: the object at +0x168c of the object below; 0x005235e5 hands its last argument
// to its 0x00521d73. Its size is unknown.
class tObject_00521d73 {
public:
	// HYPOTHESIS: assigns from the object whose address is the argument; returns this.
	tObject_00521d73 *fn_00521d73(int param_1);
};

// HYPOTHESIS: updated through 0x00522681.
class fn_0090bed4_Object {
public:
	// HYPOTHESIS: the constructor, 0x005224f3: 0x0045884c calls it on 0x1ba8 new bytes.
	fn_0090bed4_Object();
	// HYPOTHESIS: virtual, from the call through slot 0 in 0x00458928; it takes the vftable word.
	virtual ~fn_0090bed4_Object();
	void fn_00522681();
	// HYPOTHESIS: 0x0052e3a5 calls it before it frees its script library.
	void fn_00522d1f();
	// HYPOTHESIS: forgets an entity; tEntity's destructor (0x0040ffc9) calls it when the
	// entity's +0x64 is set.
	char fn_005229b9(tEntity *pEntity);
	// HYPOTHESIS: gives the team of the record an admiral when it has none.
	char fn_00522a09(void *pTeam);
	// HYPOTHESIS: forgets an entity for a new team; 0x00410243 calls it.
	void fn_00522b94(struct vfunction33_result *pEntity, int aTeam);
	// HYPOTHESIS: both take an entity; tEntity::vfunction16 (0x004101e4) picks one by its team.
	char fn_0052280a(tEntity *pEntity);
	// HYPOTHESIS: files a new captain for a ship; 0x0052280a calls it on itself.
	// MATCH-ONLY: only its own unit declares it: with it, 0x00458b0c compiles one register apart.
#ifdef FN_0090BED4_OBJECT_FN_0052294D
	char fn_0052294d(tEntity *pNew, struct vfunction33_result *pOwner);
#endif
	void fn_00522c66(class tEntity *pEntity);
	// HYPOTHESIS: takes an entity; tEntity::vfunction17 (0x0041020c) calls it.
	void fn_00522c46(class tEntity *pEntity);
	tObject_005235a7 *fn_005235a7(int param_1);
	// HYPOTHESIS: takes the ship 0x005235a7 looks up and returns the object for it.
	tObject_005235a7 *fn_005235c8(fn_004e2b02_ship_type *pShip);
	// HYPOTHESIS: hands the fleet with this ID a new command destination, as 0x004c3815 calls it.
	void fn_00522bdf(int param_1, tCommandDestination *pDestination);
	// HYPOTHESIS: takes a float taken from the table of doubles at 0x008552d0.
	void fn_00522c86(float param_1);
	// HYPOTHESIS: 0x0052ec40 passes the address of a flag it waits for, and 1; true when started.
	char fn_00522c93(char *param_1, char param_2);
	// HYPOTHESIS: 0x0052ea12 passes two values of a ship of the mission and two of its type.
	void fn_00522d5f(int param_1, int param_2, float param_3, int param_4);
	bool fn_00523027(int param_1, int param_2);
	bool fn_00523086(int param_1, int param_2);
	bool fn_005230dd(int param_1, int param_2, int param_3, int param_4);
	tObject_0051c7af *fn_00523543(int param_1);
	tObject_0051c7af *fn_00523574(int param_1);
	void fn_00523100();
	char fn_0052310b(int param_1, int param_2, int param_3);
	char fn_0052315a(void *param_1, void *param_2, int param_3);
	void fn_00523198();
	void fn_00523222();
	tAIData *fn_0052327e(int param_1, char param_2);
	void fn_00523428(unsigned char param_1);
	char fn_00523370(int param_1, char param_2);
	void fn_00523344(unsigned char param_1);
	void fn_005233cb();
	void fn_00523445(unsigned char param_1, char param_2);
	void fn_00522f1e();
	void fn_00522e6d(int param_1, int param_2);	// sets the entry for the first number in the table at +0x1b90
	// HYPOTHESIS: gives the admiral of the team the value for the entity with the ID; with -1 for
	// the team, every admiral at war with the entity's team.
	bool fn_00522f7c(int aID, int aValue, int aTeam);
	// HYPOTHESIS: a callback (cdecl, the object passed first) for an event about the ID at +0x16b6.
	static void fn_005235e5(fn_0090bed4_Object *pThis, char param_2, int param_3, int param_4, int param_5);

	char m_pad0004[0x218 - 0x4];
	tObject_00520e30 m_218;
	char m_pad0219[0x1688 - 0x219];
	// HYPOTHESIS: a flag 0x005235e5 raises when it is set.
	char *m_1688;
	tObject_00521d73 m_168c;
	char m_pad168d[0x16b4 - 0x168d];
	// HYPOTHESIS: 0x005235e5 calls 0x00522f1e when it is set.
	char m_16b4;
	// HYPOTHESIS: a flag 0x00523222 sets.
	char m_16b5;
	// HYPOTHESIS: the ID 0x005235e5 waits for; -1 when none.
	char m_16b6;
	char m_pad16b7[0x16b8 - 0x16b7];
	// HYPOTHESIS: two path settings 0x00523198 reads into buffers it allocates.
	char *m_16b8;
	char *m_16bc;
	// HYPOTHESIS: IDs that 0x00523027 looks up through 0x00523574.
	std::list<int> m_16c0;
	float m_16cc;	// HYPOTHESIS: the time 0x00522681 last called 0x00523445.
	// HYPOTHESIS: a factor and two settings 0x005233cb picks from the count below.
	float m_16d0;
	char m_16d4;
	char m_16d5;
	char m_pad16d6[0x16d8 - 0x16d6];
	// HYPOTHESIS: a count of the used entries of the table below.
	unsigned int m_16d8;
	// HYPOTHESIS: a 100-byte table 0x00523222 fills with 0xff.
	char m_16dc[100];
	char m_pad1740[0x1ba8 - 0x1740];
};

extern fn_0090bed4_Object *g_p0090bed4;

#endif // fn_0090bed4_Object_h

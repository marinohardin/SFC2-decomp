//	tObject_0092deb4.h: the object the pointer at 0x0092deb4 holds.
// Evidence:  calls (original name and file unknown)

#ifndef tObject_0092deb4_h
#define tObject_0092deb4_h 1

struct tPoint3;
class tString;
class tShipSystemMask;
class fn_0042a480_object;
template< typename tnPtrType, typename tnPtrGuard > class tAccessPointer;
template< typename tPtrType > class tSingleAccessWrapper;

// HYPOTHESIS: vfunctionN is slot N of its vftable (offset 4 * N). Only the slots the rebuilt
// functions call have known signatures; their meanings are not known unless a comment says so.
class tObject_0092deb4
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	// HYPOTHESIS: argument types unknown; tState_Campaign passes an entry of its list and -1.
	virtual void vfunction2(void *entry, int n);
	// HYPOTHESIS: 0x0053533e passes a ship's name and four values on.
	virtual void vfunction3(const char *aName, int a2, int aIndex, int a4, unsigned long aID);
	// HYPOTHESIS: takes a string; tState_GameConnections passes a copy of a value it holds.
	virtual void vfunction4(const tString &value);
	// HYPOTHESIS: returns the player's name; tState_Campaign stores it as "PlayerName1".
	virtual const char *vfunction5();
	virtual void vfunction6(int a);	// HYPOTHESIS: argument type unknown; 0x00473e87 passes 5.
	// HYPOTHESIS: 0x00423a6a goes on only when it is 0 or 1.
	virtual int vfunction7();
	// HYPOTHESIS: slots 8, 19, 21, 25 and 58 as 0x0045bed7 calls them and tSFCPlayer declares
	// them: by index, 19 gives a ship's class name, 21 its own name and 25 its database ID.
	virtual void vfunction8(int n);
	// HYPOTHESIS: returns a count; 0x00608766 walks indices count-1 down to 0 through slot 15.
	virtual int vfunction9();
	// HYPOTHESIS: argument types unknown; tNetControl passes a value and two zeros.
	virtual void vfunction10(int a, int b, int c);
	virtual int vfunction11(int aID);	// HYPOTHESIS: 0x0045b6ec takes a negative result as "not listed".
	virtual void vfunction12();
	virtual int vfunction13(int index); // HYPOTHESIS: returns a ship's ID for an index; 0x0051c2a0 passes 0 and 1.
	// HYPOTHESIS: returns an index for an entity ID; 0x00423a6a passes it to slot 82.
	virtual int vfunction14(int aID);
	// HYPOTHESIS: takes an index below vfunction9's count.
	virtual void vfunction15(int index);
	virtual void vfunction16(int player, unsigned int index);	// HYPOTHESIS: 0x00472ba9 calls it for another player's ship, slot 15 for its own.
	virtual void vfunction17(int player);	// HYPOTHESIS: 0x004725e5 passes the player whose team it removes.
	virtual void vfunction18();
	virtual char *vfunction19(int index);
	// HYPOTHESIS: a string and its index; 0x00470d4c passes six of them, 0 to 5.
	virtual void vfunction20(const tString &aText, int aIndex);
	virtual tString *vfunction21(int index);
	virtual void vfunction22(int aValue, int aIndex);	// HYPOTHESIS: 0x004807e7 passes six values, each with its index.
	virtual int vfunction23(int index); // HYPOTHESIS: 0x00484e77 passes an owned ship's index and adds the result to a total cost.
	virtual void vfunction24();
	virtual int vfunction25(int index);
	virtual void vfunction26(int n);	// HYPOTHESIS: 0x0047bdde passes a radio's value less one.
	// HYPOTHESIS: returns an int that tPhaserXBank's 0x004e5958 tests for zero.
	virtual int vfunction27();
	virtual void vfunction28(char value); // HYPOTHESIS: 0x00463975 passes a byte.
	virtual bool vfunction29(); // HYPOTHESIS: returns a flag; 0x00463726 tests it in al.
	// HYPOTHESIS: 0x0046f292 passes slot 30 the value of a player's control and slot 110 a player's number.
	// MATCH-ONLY: only that function's unit sets the switch.
#if defined( TOBJECT_0092DEB4_VFUNCTION30_110_ONE_ARGUMENT )
	virtual void vfunction30(int n);
#else
	virtual void vfunction30();
#endif
	virtual void vfunction31();
	virtual void vfunction32(int a);
	// HYPOTHESIS: returns an integer; 0x0051e275 compares it with the value 0x004b94dc returns.
	virtual int vfunction33();
	virtual void vfunction34();
	virtual void vfunction35();
	virtual int vfunction36(char *className); // HYPOTHESIS: 0x00484e77 passes slot 19's result and adds the answer to a total cost.
	virtual void vfunction37();
	// HYPOTHESIS: takes an int: 0x005352d5 passes one, and 0x0047ff4e pushes a 0.
	virtual void vfunction38(int n);
	// HYPOTHESIS: returns a kind from 0 to 15 (0x004b1ba9 switches on it).
	virtual int vfunction39();
	// HYPOTHESIS: 0x0060c1c7 passes slots 40, 42, 44 and 46 an int it reads from a record.
	virtual void vfunction40(int n);
	virtual void vfunction41();
	virtual void vfunction42(int n);
	virtual void vfunction43();
	virtual void vfunction44(int n);
	virtual void vfunction45();
	virtual void vfunction46(int n);
	virtual void vfunction47();
	virtual void vfunction48();
	virtual void vfunction49(const char *text);
	virtual void vfunction50();
	virtual void vfunction51();
	virtual void vfunction52();
	virtual void vfunction53();
	virtual void vfunction54();
	virtual void vfunction55();
	virtual void vfunction56();
	// HYPOTHESIS: returns a truth value that tPhaserXBank's 0x004e5958 tests.
	virtual bool vfunction57();
	virtual int vfunction58();
	virtual void vfunction59(int n);
	virtual void vfunction60();
	virtual void vfunction61();
	virtual void vfunction62();
	virtual void vfunction63();
	virtual void vfunction64(tPoint3 aPoint);	// HYPOTHESIS: 0x0045a8e2 passes a point of the map.
	virtual tPoint3 vfunction65();	// HYPOTHESIS: returns a point; 0x0045a9c4 places a ship there.
	// HYPOTHESIS: 0x0046ed6a passes a value from a table; slot 67 reads one back.
	virtual void vfunction66(int n);
	// HYPOTHESIS: returns a 4-byte value that 0x004338f8 stores in a chat message.
	virtual int vfunction67();
	virtual void vfunction68();
	// HYPOTHESIS: 0x0045b26e passes a string of a ship's specs.
	// MATCH-ONLY: only that function's unit sets the switch.
#if defined( TOBJECT_0092DEB4_VFUNCTION69_TEXT )
	virtual void vfunction69(const char *text);
#else
	virtual void vfunction69();
#endif
	virtual void vfunction70();
	// HYPOTHESIS: 0x0048a1b4 passes a race and a hull class and tests the answer in al.
	// MATCH-ONLY: only that function's unit sets the switch.
#if defined( TOBJECT_0092DEB4_VFUNCTION71_TWO_ARGUMENTS )
	virtual bool vfunction71(int a, int b);
#else
	virtual void vfunction71();
#endif
	virtual void vfunction72();
	// HYPOTHESIS: takes three arguments: 0x00416a0e and 0x00437db7 push a 1 before the two, and
	// 0x0052ca48, called in between, takes one. tEntityMgr's 0x00423831 is written with two and waits
	// for that unit.
#if defined( tEntityShip_cpp ) || defined( fn_00437000_cpp ) || defined( fn_0052E000_cpp )
	virtual void vfunction73(int aKind, int aValue, int a3);
#else
	virtual void vfunction73(int aKind, int aValue);
#endif
	virtual int vfunction74(int a, int b);	// HYPOTHESIS: a count; tState_Medals adds it up over several b for one a (0 to 3).
	virtual void vfunction75();
	virtual void vfunction76();
	virtual int vfunction77(int a, int b);	// HYPOTHESIS: tState_Medals tests it for zero, a from 0 to 3 and b from 0 to 5.
	virtual void vfunction78();
	virtual void vfunction79();
	// HYPOTHESIS: argument types unknown; tState_Campaign passes a small number and 0.
	virtual void vfunction80(int a, int b);
	// HYPOTHESIS: a lookup by a number and a section name ("HULL_TEMPLATE"); types unknown.
	// MATCH-ONLY: 0x0047fa30 passes one argument; only its unit sets the switch.
#if defined( TOBJECT_0092DEB4_VFUNCTION81_ONE_ARGUMENT )
	virtual int vfunction81(int a);
#else
	virtual int vfunction81(int a, const char *name);
#endif
	virtual void vfunction82(int aValue, int aIndex);
	virtual void vfunction83();
	virtual void vfunction84(const tShipSystemMask *aMask, int aIndex);	// HYPOTHESIS: 0x004807e7 passes a mask and a ship's index.
	virtual tShipSystemMask *vfunction85(int aIndex);	// HYPOTHESIS: 0x00485137 passes a ship's index and hands the mask it gets back to slot 84.
	virtual void vfunction86();
	virtual void vfunction87();
	virtual void vfunction88();
	virtual void vfunction89();
	virtual int vfunction90();	// HYPOTHESIS: returns a rank; 0x0046cca2 looks its title up by it.
	virtual void vfunction91(int n);	// HYPOTHESIS: argument type unknown; tState_Medals passes 1 to 3.
	virtual int vfunction92();	// HYPOTHESIS: returns a special rank, 1 to 3, or 0; 0x0046ce21 does nothing below zero.
	// HYPOTHESIS: 0x0052b327 passes a mask it has filled from a ship.
	// MATCH-ONLY: only its unit sets the switch.
#if defined( fn_0052B000_cpp )
	virtual void vfunction93(tShipSystemMask *aMask);
#else
	virtual void vfunction93();
#endif
	// HYPOTHESIS: 0x0043a520 passes an officer's rank.
	// MATCH-ONLY: only its unit sets the switch.
#if defined( TOBJECT_0092DEB4_VFUNCTION94_LONG )
	virtual void vfunction94(long n);
#else
	virtual void vfunction94();
#endif
	virtual void vfunction95();
	virtual void vfunction96();
	virtual void vfunction97();
	virtual void vfunction98();
	virtual void vfunction99(unsigned int index, int a, int b, int c);	// HYPOTHESIS: 0x00472d0e passes a ship's index, 0, 0 and 1.
	virtual void vfunction100();
	virtual void vfunction101();
	virtual void vfunction102(int n);	// HYPOTHESIS: 0x0046ca64 passes the number tState_Medals steps.
	virtual int vfunction103();	// HYPOTHESIS: returns the number tState_Medals starts from.
	virtual void vfunction104(int n);	// HYPOTHESIS: 0x0046cca2 passes slot 105's number, changed by a step.
	virtual int vfunction105();	// HYPOTHESIS: 0x0047b31b keeps the 4-byte result
	// HYPOTHESIS: 0x0060c1c7 passes the sum of two prestige values.
	virtual void vfunction106(int n);
	virtual void vfunction107();
	virtual void vfunction108();
	virtual void vfunction109();
#if defined( TOBJECT_0092DEB4_VFUNCTION30_110_ONE_ARGUMENT )
	virtual void vfunction110(int player);
#else
	virtual void vfunction110();
#endif
	virtual void vfunction111(int n);	// HYPOTHESIS: 0x0046ed6a passes a word it keeps per player.
	virtual void vfunction112(int player, unsigned int index, int id, tString *className, tString *name);	// HYPOTHESIS: 0x00472d0e passes the members of a ship's entry.
	// HYPOTHESIS: 0x004b49d6 passes a ship of the entity list.
	// MATCH-ONLY: only its unit sets the switch.
#if defined( fn_004B4000_cpp )
	virtual void vfunction113(class tEntity *ship);
#else
	virtual void vfunction113();
#endif
	virtual void vfunction114(int n);	// HYPOTHESIS: 0x0046ed6a passes 1.

	// HYPOTHESIS: locks and returns the character the logon information procedure reads its
	// database identifier from. It returns with ret 4: the result pointer is its only argument.
	tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > > fn_004d16b2();
	void fn_004d16ec();
};

extern tObject_0092deb4 *gObject_0092deb4;

#endif // tObject_0092deb4_h

//	fn_004587a5_Object.h: the class of the object at 0x0090bf18.
// Evidence:  class (original name and file unknown)

#ifndef fn_004587a5_Object_h
#define fn_004587a5_Object_h 1

struct fn_0045c2be_arg;
struct tNetMsg_kCreateShipFromSpec;
class tString;

// HYPOTHESIS: a constructor (it returns `this`) of a class the exe gives no name; the types of
// its members are guesses, and the ones not written here are padding.
class fn_004587a5_Object
{
public:
	fn_004587a5_Object();
	~fn_004587a5_Object();
	// HYPOTHESIS: members of this class: 0x004589a0 tests the byte at +0x1 and calls 0x0045a4f9
	// on this.
	int fn_004589a0();	// one frame's update of every entity; always returns 0
	void fn_0045a4f9();
	bool fn_0045884c();	// HYPOTHESIS: the application's start-up calls it on g_0090bf18
	void fn_00458928();	// shuts the game's objects down
	void fn_0045a720();
	void fn_0045a3f7();
	int fn_00458b0c();	// handles the network messages that have arrived; always returns 0
	void fn_0045b26e( tNetMsg_kCreateShipFromSpec *aMessage );	// it may store a new ID in the message
	void fn_0045b6ec( int aID, tString *aName, char *aShipName, int aShipID, int a, int b );	// 0x0045b26e calls it on itself; it does not read this
	void fn_0045a112( int aPlayer );	// HYPOTHESIS: argument type unknown
	void fn_0045a76a();	// HYPOTHESIS: the application's heartbeat calls it on g_0090bf18
	// HYPOTHESIS: 0x0047ad51 calls it on g_0090bf18 with 1; 0x004730ba passes a byte in a register.
	void fn_0045b76b( unsigned char a );
	void fn_0045b82f( const char *aName );	// HYPOTHESIS: 0x00534fc1 passes a script's name
	// HYPOTHESIS: these are methods of this class: 0x0045bed7 passes its own this to the other
	// three and clears the byte at +0x10, and they stand beside 0x0045b82f.
	void fn_0045a51a();	// HYPOTHESIS: 0x00434439 calls it on g_0090bf18 with no arguments
	void fn_0045a580();
	void fn_0045b7ad( const char *aName );
	void fn_0045b97d();
	// HYPOTHESIS: 0x0047c021 calls this and 0x0045a51a on g_0090bf18.
	void fn_0045a837( const char *aMap, const char *aScript, int a );
	// HYPOTHESIS: a member, as its neighbours are; it does not use this and its callers are not
	// written yet. The first two arguments are only passed on.
	void fn_0045a8e2( int a1, int a2, short aIndex );
	// HYPOTHESIS: members: 0x0045ac69 and 0x0045acf2 pass their own this on; 0x0045a9c4 does not
	// use it.
	void fn_0045a9c4( const char *aClassName, int aID, int aTeam, int aIndex );
	void fn_0045ac69( const unsigned char *aBuffer );
	void fn_0045acf2();
	// HYPOTHESIS: a member, as its neighbours are; it does not use this.
	void fn_0045ad95( const unsigned char *aBuffer );
	// HYPOTHESIS: 0x00426f1a passes a team record's +0x4c and +0x50 and keeps the result as a race.
	int fn_0045ba1b( unsigned int aKind, unsigned int aMask );
	void fn_0045bed7( const unsigned char *aBuffer, unsigned long aSize );
	// HYPOTHESIS: 0x0052ec40 calls 0x0045a51a and then this once for each ship of the mission.
	void fn_0045c2be( fn_0045c2be_arg *aShip );
	char m00;
	char m01;
	long m04;
	char m08;
	long m0c;
	char m10[2];
	// HYPOTHESIS: volatile: 0x00458b0c clears it with a plain store, and the members beside it with
	// the shorter `and` the compiler uses for a member that is not.
	volatile char m12;
};

extern fn_004587a5_Object g_0090bf18;

#endif	// fn_004587a5_Object_h

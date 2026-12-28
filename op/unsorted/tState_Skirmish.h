//	tState_Skirmish.h: tState_Skirmish, the skirmish setup state.
// Evidence:  class (RTTI; original file unknown)

#ifndef tState_Skirmish_h
#define tState_Skirmish_h 1

#include <vector>
#include "unsorted/tGameState.h"
#include "unsorted/tCampaignState.h"	// c_0045dece
#include "unsorted/tShipUI.h"
#include "unsorted/tReconnector.h"
#include "unsorted/tPlayingTeamInfo.h"
#include "unsorted/fn_005d97a8_object.h"
#include "unsorted/fn_0046b6ac_Object.h"

// HYPOTHESIS: derives from tGameState (12 bytes: vtable, the list link, the number). The vtable
// at 0x0079f9f0 has 22 slots: tGameState's 19, which this class overrides at slots 1, 2, 3, 5, 12
// and 14 and inherits otherwise, and three of its own (slots 19 to 21). Slot names follow the
// disassembler's (slot N is vfunction(N+1), slot 0 the destructor).
// The members are placed by the offsets the constructor (0x0047f7b5) and the recovered bodies use.
// The object is a static (constructed at 0x00482a0e, pointer kept at 0x00915540), so no
// allocation size records its size: no size check is written. Members not seen are left as gaps.

// HYPOTHESIS: 0x14 bytes at 0x1124 and 0x1138: an allocator byte, three words and a count, all
// zeroed by the constructor; the original class is not known. Its destructor is 0x005d97a8, claimed
// as fn_005d97a8_object's, which has the same layout.
class fn_0047f7ab_VectorAndWord
{
public:
	// MATCH-ONLY: the library container's default constructor, inline.
	explicit fn_0047f7ab_VectorAndWord( const std::allocator<int>& al = std::allocator<int>() )
		: fAllocator( al ), fItems( 0 ), fCount( 0 ), fFirst( 0 ), fWord( 0 ) {}
	~fn_0047f7ab_VectorAndWord() { ( (fn_005d97a8_object *)this )->~fn_005d97a8_object(); }
	unsigned int mSize() const { return fWord; }
	bool mEmpty() const { return mSize() == 0; }
	// HYPOTHESIS: the queue's begin, end and range erase, claimed on c_0045dece (0x0045df74).
	c_0045dece_iterator mBegin() { return c_0045dece_iterator( fFirst, (c_0045dece *)this ); }
	c_0045dece_iterator mEnd() { return c_0045dece_iterator( fWord + fFirst, (c_0045dece *)this ); }
	c_0045dece_iterator fn_0045df74( const c_0045dece_iterator &first, const c_0045dece_iterator &last )
		{ return ( (c_0045dece *)this )->fn_0045df74( first, last ); }
	std::allocator<int>	fAllocator;
	void **				fItems;
	int					fCount;
	int					fFirst;
	long				fWord;
};

class tString;
class tShipSystemMask;
class fn_0058b4b8_owner;
class c_00468677_source;
class c_00546027;
class tObject_0042496f;

// HYPOTHESIS: the class of the object at 0x1154; only the methods declared here are known.
class fn_00482eef_Object
{
public:
	long fn_00482eef( int a, int b );
	long fn_00482fc8( int a );
	// HYPOTHESIS: 0x004817ef passes a team and the low byte of a ship's index; -1 is no value.
	long fn_00482ebb( int a, char b );
	// HYPOTHESIS: the name, the presence and the system mask of a team's ship (0x004802f4).
	tString fn_00482e71( int a, int b );
	bool fn_00482f23( int a, int b );
	tShipSystemMask fn_00482f85( int a, int b );
};

class tState_Skirmish : public tGameState
{
public:
	tState_Skirmish();
	virtual ~tState_Skirmish();
	virtual bool vfunction2();					// slot 1, 0x0047fa30
	virtual void vfunction3();					// slot 2, 0x00480ba3
	virtual bool vfunction4();					// slot 3, 0x00480016; returns true
	virtual void vfunction6( int param_1 );	// slot 5, 0x004817a9
	// HYPOTHESIS: returns the state's name, "skirmish".
	virtual char *vfunction13();				// slot 12, 0x0047f7a5
	virtual void vfunction15( c_0046aa10_message *param_1 );	// slot 14, 0x004817b7
	virtual void vfunction20();					// slot 19, 0x00480152
	virtual void vfunction21();					// slot 20, 0x004801a5
	virtual void vfunction22();					// slot 21, 0x004800f2
	void fn_0047feb1();
	void fn_0047ff4e();
	// HYPOTHESIS: a method of the class of the object at 0x1154 (unknown); declared here until it is known.
	void fn_00482ed3( int a, int b, int c );
	void fn_0047ffe0();
	// HYPOTHESIS: handles a control's id; the four after it are called on this object.
	void fn_004817ef( int id );
	void fn_00481aef( long race, long kind );
	void fn_004821a4();	// HYPOTHESIS: a member, as 0x0048224d calls it on this object; it does not use the object.
	void fn_0048224d();
	void fn_0048232a();
	void fn_00482351();
	// HYPOTHESIS: the first argument is the index of the entry to select; the second only goes on to 0x00481f7b.
	void fn_00481c8e( int index, int param_2 );
	void fn_00481e33( c_00468677_source *control );
	void fn_00481f7b( int index, int param_2 );
	void fn_00482435();
	void fn_0048249b( int team );
	bool fn_004824f6();
	void fn_00482671();	// HYPOTHESIS: a member, as 0x004824f6 calls it on this object.
	void fn_00482688();
	void fn_004826c4();
	// HYPOTHESIS: finds the stored ship an entity stands for, in the teams at field_0x119c.
	c_00546027 *fn_00482963( tObject_0042496f *entity );
	void fn_004819a4();	// HYPOTHESIS: a method of this class taking the object fn_0060e11e returns, called by vfunction20.
	// HYPOTHESIS: both take a team's description; vfunction21 uses no return value.
	void fn_004802f4( tPlayingTeamInfo *team, int index, int *param_3 );
	void fn_004804c5( tPlayingTeamInfo *team, int index );
	void fn_00480677( class C_0060e11e *param_1 );
	// HYPOTHESIS: a method of this class: it uses field_0x1154 and calls 0x00480abf on the object.
	void fn_004807e7( int team );
	// HYPOTHESIS: a method of this class, by its place between 0x00480677 and 0x00480ba3; the body
	// does not use the object.
	void fn_00480abf( int param_1, const std::vector< class tShip > & ships, bool param_3 );

	// HYPOTHESIS: 0x0c is the ship kind 0x00481aef was last given; 0x10 is the argument the helper
	// at 0x004817ef gives the global manager's slot at +0x98.
	long			field_0x0c;
	long			field_0x10;
	// The ship display, constructed at 0x14 by 0x004cd034; the next member starts at 0x1118.
	tShipUI			field_0x14;
	// HYPOTHESIS: a char * compared with the literal "CustomSkmsh" by vfunction15.
	const char *	field_0x1118;
	long			field_0x111c;
	unsigned char	field_0x1120;
	unsigned char	field_0x1121;
	char			fUnknown_1122[0x2];
	// HYPOTHESIS: the constructor zeroes these as two empty containers, the first at 0x1124
	// and the second at 0x1138.
	fn_0047f7ab_VectorAndWord	field_0x1124;
	fn_0047f7ab_VectorAndWord	field_0x1138;
	// HYPOTHESIS: 0x0047fa30 clears these two; their meanings are not known.
	long			field_0x114c;
	unsigned char	field_0x1150;
	// HYPOTHESIS: flags; bit 1 asks 0x00482688 to have the connector restore its saved ships.
	unsigned char	field_0x1151;
	unsigned char	field_0x1152;
	unsigned char	field_0x1153;
	// HYPOTHESIS: an object the destructor deletes through its virtual destructor.
	void *			field_0x1154;
	// A tReconnector (constructed by 0x0047f864 at 0x1158, 0x40 bytes); the rest up to the next member is not recovered.
	tReconnector	field_0x1158;
	c_00468677_source *	field_0x1198;	// HYPOTHESIS: the mission list 0x00481c8e fills.
	// The destructor destroys it with 0x0042784e, the destructor of this vector type.
	std::vector< tPlayingTeamInfo >	field_0x119c;
	// HYPOTHESIS: the team whose ships the controls show (0x0048249b).
	int				field_0x11ac;
	// HYPOTHESIS: per computer team, as field_0x1200; 0x00482435 gives each to its control.
	int				field_0x11b0[5];
	int				field_0x11c4[5];
	int				field_0x11d8[5];
	int				field_0x11ec[5];
	// HYPOTHESIS: per computer team (team index less one); 0x0047ff4e sets the first to 0 and the
	// second to 1, and 0x004804c5 reads the first as the number of ships less one.
	int				field_0x1200[5];
	int				field_0x1214[5];
	// The object 0x0046b650 initializes (0x58 bytes).
	fn_0046b6ac_Object	field_0x1228;
	// HYPOTHESIS: what 0x00481f7b moves the map's area by, across and down.
	long			field_0x1280;
	long			field_0x1284;
	// HYPOTHESIS: the index of the selected entry of the mission list (0x00481f7b).
	int				field_0x1288;
	// HYPOTHESIS: 0x00482688 copies the second to the first.
	long			field_0x128c;
	long			field_0x1290;
	// HYPOTHESIS: 0x0048224d gives it to the control 0x10027.
	long			field_0x1294;
	long			field_0x1298;	// HYPOTHESIS: bits 3 and up mark the values 0x00480ba3 skips.
	unsigned char	field_0x129c;
	char			fUnknown_129d[0x3];
	// HYPOTHESIS: 0x0047fa30 clears these two; their meanings are not known.
	long			field_0x12a0;
	unsigned char	field_0x12a4;
	char			fUnknown_12a5[0x3];
	// HYPOTHESIS: the team index 0x004807e7 is given.
	int				field_0x12a8;
	// HYPOTHESIS: the object that builds ships and holds the clock (0x004804c5).
	fn_0058b4b8_owner *	field_0x12ac;
};

#endif	// tState_Skirmish_h

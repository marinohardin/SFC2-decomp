//	tVarImageBtn.h: tVarImageBtn, tSystemButton and tVariableBtn, the image buttons of the ship
//	panels.
// Evidence:  class (RTTI: tVariableBtn is a tSystemButton, tSystemButton a tVarImageBtn,
// tVarImageBtn a tValueBtn; original file unknown)

#ifndef tVarImageBtn_h
#define tVarImageBtn_h 1

#include "unsorted/tValueBtn.h"

class tIndividualShipSystem;
class tBaseWeapon;

// tVarImageBtn: type descriptor 0x0084cb70, vftables 0x007a456c and 0x007a4560 (tVisNotifiee
// part at +0x110). The constructor (0x004c98c6) runs tValueBtn's (0x004c178f), stores both
// vftables, sets the byte at +0x17c and calls 0x00686080 (tControl's slot 17) on itself. The
// destructor (0x004d6dfd) stores both vftables and runs tValueBtn's. Object size 0x180:
// tSystemButton's constructor starts its members there.
// It adds slots 47 to 49 past tControl's 47 (vftable 0x007a456c: 0x004d4de4, 0x004c9922,
// 0x004c9942).
class tVarImageBtn : public tValueBtn
{
public:
	tVarImageBtn();	// 0x004c98c6
#ifdef TVARIMAGEBTN_INLINE_DESTRUCTOR	// MATCH-ONLY: 0x004d6c92 expands it
	virtual ~tVarImageBtn() {}
#else
	virtual ~tVarImageBtn();	// 0x004d6dfd
#endif
	// 0x004d4de4 (slot 47): tRepairBtn's (0x004d69e1) and tShuttleButton's (0x004d6c5f)
	// overrides call it directly. HYPOTHESIS: the argument's type; both pass an int on.
	virtual void vfunction48( int arg );
	// 0x004c9922 (slot 48, ret 4): stores field_17c; calls 0x00686080 when set, else slot 49.
	virtual void vfunction49( bool a );
	virtual void vfunction50();	// 0x004c9942
#ifndef TVARIABLEBTN_WITHOUT_VFUNCTION48	// MATCH-ONLY: as for vfunction48 below; VC6 compiles 0x0048eb9f differently with it
	// 0x004c990d: tObjBase's slot 7 with the area while field_17c is clear.
	virtual void vfunction8( const tRect *area );
#endif

	// The constructor sets it to 1; tVariableBtn's slot 7 (0x004d5084) draws the button only
	// while it is clear, and calls 0x00686080 instead.
	bool field_17c;
};

typedef char tVarImageBtn_size_is_0x180[ sizeof( tVarImageBtn ) == 0x180 ? 1 : -1 ];

// tSystemButton: type descriptor 0x00854ad8, vftables 0x007a5a54 and 0x007a5a48. The constructor
// (0x004d503e) runs tVarImageBtn's, clears +0x180 and +0x184 and stores both vftables. Object
// size 0x188: tVariableBtn's constructor starts its members there.
class tSystemButton : public tVarImageBtn
{
public:
	tSystemButton();	// 0x004d503e
	// 0x004d4f43: tNotifiee's slot 0, on the part at +0x110.
	virtual void vfunction1( long param_1 );
	// tVariableBtn's override (0x004d5254) takes the button's system.
	virtual void vfunction51( tIndividualShipSystem *system );
	// 0x004d69da (slot 51): returns field_180.
	virtual tIndividualShipSystem *vfunction52();

	// tVariableBtn's slot 50 (0x004d5254) casts it from tIndividualShipSystem; tShieldBtn
	// (0x004d6937) tests it for 0 and passes it on.
	tIndividualShipSystem *field_180;
	int field_184;	// HYPOTHESIS: the type; the constructor clears it
	// HYPOTHESIS: sits where tControl's slot 37 is overridden; the table does not name it.
	void fn_004d4ea2( tAsset *asset );
	// Stores +0x184; on 1, while the state is 0, also sets +0x17c and runs tControl's slot 17.
	// 0x0048a77a hands it its second argument.
	void fn_004d4f20( int arg );
};

typedef char tSystemButton_size_is_0x188[ sizeof( tSystemButton ) == 0x188 ? 1 : -1 ];

// tVariableBtn: type descriptor 0x00854af8, vftables 0x007a5968 and 0x007a595c. The constructor
// (0x004d5000) runs tSystemButton's, sets +0x198 to -1, clears +0x188, +0x18c and +0x190, sets
// the byte at +0x194 and stores both vftables. Its deleting destructor (0x004d5068) calls
// tVarImageBtn's destructor directly. Object size 0x19c (RTTI estimate, and the highest store
// of the constructor).
class tVariableBtn : public tSystemButton
{
public:
	tVariableBtn();	// 0x004d5000
#ifdef fn_tSystemButton_cpp	// MATCH-ONLY: declared for the unit that writes the deleting destructor out
	void* scalar_deleting_destructor( unsigned int flags );	// 0x004d5068
#endif
	// 0x004d50a0: tNotifiee's slot 0, on the part at +0x110.
	virtual void vfunction1( long param_1 );
	// 0x004d5084: tObjBase's slot 7 (0x0067d040) with the area while field_17c is clear, else
	// 0x00686080.
	virtual void vfunction8( const tRect *area );
	// 0x004d5282 (ret 4): hands the control to field_74 (0x0067f090 with 2 and 0), calls slot
	// 42, and slot 53 while field_180 is set; tFlashVarButton's slot 42 (0x004ca138) calls it
	// directly.
	virtual void vfunction43( tPoint pt );
#ifndef TVARIABLEBTN_WITHOUT_VFUNCTION48	// MATCH-ONLY: hidden from the unit of 0x0048eb9f, which VC6 compiles differently with it
	// 0x004d519f: the override of tVarImageBtn's slot 47.
	virtual void vfunction48( int arg );
#endif
	// 0x004d5254: takes the button's system and keeps it also as a weapon, when it is one.
	virtual void vfunction51( tIndividualShipSystem *system );
	virtual void vfunction53();
	virtual void vfunction54( int n );	// 0x004d53b7 (ret 4)
	virtual void vfunction55( int n );

	tBaseWeapon *field_188;	// the system as a weapon (0x004d5254); the constructor clears it
	unsigned char field_18c;	// the constructor clears it
	int field_190;	// HYPOTHESIS: the type; the constructor clears it
	unsigned char field_194;	// the constructor sets it to 1
	// 0x004d540d (slot 55, one int) stores the value given here and, when it changes to -1,
	// calls slot 48 (+0xc0) with 1. The constructor sets it to -1.
	int field_198;
};

typedef char tVariableBtn_size_is_0x19c[ sizeof( tVariableBtn ) == 0x19c ? 1 : -1 ];

#endif	// tVarImageBtn_h

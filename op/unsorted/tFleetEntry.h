//	tFleetEntry.h: tFleetEntry, one entry of the fleet panel, and its bases.
// Evidence:  the RTTI names of the classes (original file unknown)

#ifndef tFleetEntry_h
#define tFleetEntry_h 1

#include "unsorted/tVisObject.h"
#include "unsorted/tVisGroup.h"
#include "unsorted/tNotifiee.h"
#include "Tiger/tstring.h"

class tFleetPanel;
class tGauge;
class tMultiStateText;
class tSFCStatic;
class tValueBtn;
class tObject_004c2669_slot;
class tObject_00412f08;

// tVisNotifiee: RTTI makes it a tNotifiee; vftable 0x007a1eec, 0x30 bytes. Its constructor is
// inline: tValueBtn's (0x004c178f) and tRadioGroup's (0x004befa2) clear tNotifiee's +0x4, store
// tNotifiee's vftable (0x007a0ecc), build the tString at +0x8 (0x006230d0) and store this
// class's. The destructor is out of line at 0x00684940 (deleting form 0x004beb53); it is
// virtual through tNotifiee's. tDragBar puts the part at +0xe4, tGauge at +0x64, tRadioGroup
// at +0xd4 and tValueBtn at +0x110: each of their members starts 0x30 bytes later.
class tVisNotifiee : public tNotifiee
{
public:
#ifdef TVISNOTIFIEE_OUT_OF_LINE_CONSTRUCTOR	// MATCH-ONLY: the unit of the copy at 0x00687010
	TVISNOTIFIEE_OUT_OF_LINE_CONSTRUCTOR tVisNotifiee();	// defined inline there: inlined and also emitted
#else
	tVisNotifiee() {}
#endif
#ifdef fn_00685000_cpp	// MATCH-ONLY: the unit of 0x00685320 alone, which calls the constructor and expands it
	tVisNotifiee( fn_eInlineTwin ) {}
#endif
	~tVisNotifiee();
	// HYPOTHESIS: joins the notifier registered under the name; tVarButtonGroup (0x004becea)
	// calls it with m08 after leaving the old one.
	void fn_00684920( const tString &name );
#ifdef TVISNOTIFIEE_FN_00684900	// MATCH-ONLY: declared only in the unit that calls it, tNotifiee.cpp
	void fn_00684900( const char *name );	// HYPOTHESIS: the same for a plain name
#endif
	// HYPOTHESIS: an inline member that leaves the old notifier and joins the one m08 names;
	// expanded in tGauge's slot 36 (0x004c4347), so it has no address and its name is not known.
	void fn_Rejoin();

	// HYPOTHESIS: a name; tFleetEntry::fn_004c3703 (0x004c3703) compares a tValueBtn's with the
	// name it looks for.
	tString m08;
};

inline void tVisNotifiee::fn_Rejoin()
{
	fn_004a0384();
	fn_00684920( m08 );
}

typedef char tVisNotifiee_size_is_0x30[ sizeof( tVisNotifiee ) == 0x30 ? 1 : -1 ];

// HYPOTHESIS: tFleetEntry's base; its constructor is at 0x004befa2 (the analysis splits off
// its first ten bytes, naming the rest tRadioGroup::tRadioGroup at 0x004befac). Its members
// end before tFleetEntry's first at +0x110.
class tRadioGroup : public tVisGroup, public tVisNotifiee
{
public:
	tRadioGroup();
	virtual int vfunction20();
	virtual void vfunction21(int n);
#ifndef TRADIOGROUP_WITHOUT_ASSET_SLOT	// MATCH-ONLY: the override changes 0x0048eb9f, whose unit hides it
	virtual void vfunction37( tAsset *asset );	// 0x0067e8c0
#endif
#ifdef TRADIOGROUP_UNCALLED_MEMBERS	// MATCH-ONLY: seen by their unit alone; declared in every unit they change 0x0048eb9f
	// HYPOTHESIS: the argument is not read; the slot number is not known.
	void fn_0067e870( int param_1 );
	// HYPOTHESIS: selects the button with the id given.
	void fn_0067e9b0( int id );
#endif
	// The original declares no destructor: its implicit one (0x004bf048) stores no vtable.
#ifdef fn_00685000_cpp	// MATCH-ONLY: the unit of 0x00685320 alone, so that no copy is made there
	virtual ~tRadioGroup();
#endif
	// HYPOTHESIS: called with the button that was pressed.
	void fn_0067e790(tVisGroup *pButton);
	// HYPOTHESIS: a tRadioGroup member next to fn_0067e790, called with the selected button.
	void fn_0067e7b6(tVisGroup *pButton);
	bool vfunction31_for_tVisGroup(int *param_1);
	// HYPOTHESIS: the types; the constructor clears all three.
	int field_104;
	int field_108;
	int field_10c;
};

typedef char tRadioGroup_size_is_0x110[ sizeof( tRadioGroup ) == 0x110 ? 1 : -1 ];

class tFleetEntry : public tRadioGroup
{
public:
	tFleetEntry();
	virtual ~tFleetEntry();
	void vfunction49_for_tVisGroup(tFleetPanel *pPanel);
	// HYPOTHESIS: param_1 is a message: a type at +0x0 (9: a button was pressed) and the
	// button at +0x10.
	bool vfunction31_for_tVisGroup(int *param_1);
	// HYPOTHESIS: a member of tFleetEntry, from its place between tFleetEntry's functions.
	tGauge *fn_004c2aba(tObjBase *pParent);
	// HYPOTHESIS: a member of tFleetEntry, like fn_004c2aba beside it.
	tMultiStateText *fn_004c2b66(tObjBase *pParent);
	// HYPOTHESIS: a member of tFleetEntry, like fn_004c2b66 beside it.
	tSFCStatic *fn_004c2ba1(tObjBase *pParent);
	// HYPOTHESIS: finds the control named pszName under pParent, as 0x004c2bdc calls it.
	tVisGroup *fn_004c36f9(const char *pszName, tObjBase *pParent);
	// HYPOTHESIS: the function called at 0x004c2af5, whose body the analysis splits off at
	// 0x004c2aff; same shape as fn_004c36f9.
	tVisGroup *fn_004c2af5(const char *pszName, tObjBase *pParent);
	// HYPOTHESIS: param_1 is the entry's index; param_2 and param_3 are passed through to
	// fn_004d3232 as they are.
	void vfunction43_for_tVisGroup(int param_1, int param_2, int param_3);
	void vfunction44_for_tVisGroup();
	void vfunction45_for_tVisGroup();
	void vfunction46_for_tVisGroup();
	void vfunction47_for_tVisGroup(int param_1);
	void vfunction50_for_tVisGroup();
	void vfunction51_for_tVisGroup(float param_1, int param_2, int param_3);
	// HYPOTHESIS: a setter for m_n114 that returns the previous value, from its place after
	// tFleetEntry's functions.
	int fn_004c36e0(int nValue);
	// HYPOTHESIS: the body of fn_004c36f9, whose exception-frame prolog the analysis splits off.
	tValueBtn *fn_004c3703(const char *pszName, tObjBase *pParent);
	// HYPOTHESIS: the member at 0x004c3581 (its body at 0x004c358b); 0x004c3784 calls it with 0.
	void fn_004c3581(int param_1);
	// HYPOTHESIS: the body of vfunction48_for_tVisGroup, whose exception-frame prolog the
	// analysis splits off at 0x004c380b.
	void fn_004c3815(const tObject_00412f08 &dest);
	// HYPOTHESIS: a member of tFleetEntry, from its place after vfunction51_for_tVisGroup.
	// HYPOTHESIS: the body of fn_004c3a2c, whose exception-frame prolog the analysis splits off;
	// 0x0048c418 calls it on each entry and gives the entry slot 44 when it returns false.
	bool fn_004c3a36();


	int m_n110;
	int m_n114;
	tVisGroup *m_p118;
	tVisGroup *m_p11c;
	tFleetPanel *m_p120;
	tObject_004c2669_slot *m_apSlot[6];
	int m_n13c;
	tObjBase *m_p140;
	tObjBase *m_p144;
	tObjBase *m_p148;
	tObjBase *m_p14c;
	tObjBase *m_p150;
	tObjBase *m_p154;
	tObjBase *m_p158;
	tObjBase *m_p15c;
	tGauge *m_p160;
	tSFCStatic *m_p164;
	tMultiStateText *m_p168;
	tGauge *m_p16c;
	tSFCStatic *m_p170;
	char m_sz174[0x40];
	bool m_b1b4;
	char m_pad1b5[0x3];
	tVisGroup *m_ap1b8[4];
	tVisGroup *m_ap1c8[3];
	tVisGroup *m_ap1d4[5];
	tVisGroup *m_p1e8;
	tVisGroup *m_p1ec;
	double m_d1f0;
};

#endif // tFleetEntry_h

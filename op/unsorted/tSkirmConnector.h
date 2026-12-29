//	tSkirmConnector.h: tSkirmConnector, a connector (RTTI: base tConnector).
// Evidence:  class (RTTI; original file unknown)

#ifndef tSkirmConnector_h
#define tSkirmConnector_h 1

#include "unsorted/tConnector.h"
#include "unsorted/tValueI.h"
#include "unsorted/tShipSystemMask.h"
#include "Tiger/tstring.h"

// The constructor and the destructor give the five arrays, their element classes and counts, and
// the two members the constructor clears. RTTI names the class; its vftable is 0x0079fa6c.
class tSkirmConnector : public tConnector
{
public:
	tSkirmConnector();
	virtual ~tSkirmConnector();
	void fn_00482c4b();
	void fn_00482d36();
	void fn_00482d9a();
	// HYPOTHESIS: set a team's ship name and number; no caller is recovered.
	void fn_00482e2a( int team, char slot, tString name );
	void fn_00482e9f( int team, char slot, int value );
	void fn_00482ed3( int team, char slot, int value );
	// HYPOTHESIS: set a ship's presence and system mask, and clear a ship; no caller is recovered.
	void fn_00482f07( int team, char slot, bool value );
	void fn_00482f3b( int team, char slot, tShipSystemMask mask );
	void fn_00482fd6( int team, int slot );
	// HYPOTHESIS: set and get one of the six numbers; no caller is recovered.
	void fn_00482fb6( int index, int value );
	int fn_00482fc8( int index );
	// HYPOTHESIS: gives a team its race's default ship; no caller is recovered.
	void fn_0048301f( int team, int race );
	// HYPOTHESIS: takes a team's index, 1 to 5; 0x00482d9a calls 0x004831f7 for team 0.
	void fn_00483190( int team );
	void fn_004831f7();
	// HYPOTHESIS: a member, as 0x004824f6 calls it on this object; its result is tested for zero.
	int fn_00483290();

	tValueI<tString> field_28[3];
	tValueI<tString> field_e8[3];
	// HYPOTHESIS: six numbers; 0x00482c4b sets each to its own index.
	int field_1a8[6];
	// HYPOTHESIS: the arrays of 18 hold three entries for each of six teams, at team * 3 + slot.
	tString field_1c0[18];
	int field_490[18];
	int field_4d8[18];
	bool field_520[18];
	tShipSystemMask field_534[18];
	// HYPOTHESIS: 0x00482d9a copies these three back to field_1c0, field_490 and field_520.
	tString field_1614[18];
	int field_18e4[18];
	bool field_192c[18];
	// HYPOTHESIS: a dword; its type is not known.
	long field_1940;
	// HYPOTHESIS: a byte; its type is not known.
	bool field_1944;
};

#endif	// tSkirmConnector_h

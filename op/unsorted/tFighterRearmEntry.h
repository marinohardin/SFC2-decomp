//	tFighterRearmEntry.h: tFighterRearmEntry, an entry of the panel's fighter page.
// Evidence:  class (functions 0x0048eb9f to 0x0048ed63; original file unknown)

#ifndef tFighterRearmEntry_h
#define tFighterRearmEntry_h 1

#include "unsorted/tVisGroup.h"
#include "unsorted/tGauge.h"

// HYPOTHESIS: laid out as tShuttleConversionEntry: +0xd4 is a control name.
class tFighterRearmEntry : public tVisGroup
{
public:
	// HYPOTHESIS: the first argument is two pairs of floats, the second of each pair the gauge's
	// value when the first is the larger; then the parent object, the entry's number and its position.
	tFighterRearmEntry( const float *param_1, long param_2, short param_3, short param_4, short param_5 );
	virtual ~tFighterRearmEntry();
	// HYPOTHESIS: a member (the destructor calls it with this still in place).
	void fn_0048ecde( short x, short y );
	// HYPOTHESIS: takes what the constructor's first argument points to; 0x0048ea58 calls it on an
	// entry that exists already and uses no result.
	void fn_0048ed0a( const float *param_1 );

	char m_szD4[0x20];
	// HYPOTHESIS: the control the constructor makes, and the gauge among its children.
	tObjBase *field_f4;
	tGauge *field_f8;
	bool field_fc;
	int field_100;	// the y of the last position
	int field_104;	// the x of the last position
};

#endif	// tFighterRearmEntry_h

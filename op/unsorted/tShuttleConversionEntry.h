//	tShuttleConversionEntry.h: tShuttleConversionEntry, a row of the shuttle conversion panel.
// Evidence:  class (RTTI; functions 0x0048e7be to 0x0048ea03; original file unknown)

#ifndef tShuttleConversionEntry_h
#define tShuttleConversionEntry_h 1

#include "unsorted/tVisGroup.h"

class tGauge;

// HYPOTHESIS: +0xd4 is a control name. The constructor stores its first argument at +0xf4.
class tShuttleConversionEntry : public tVisGroup
{
public:
	// HYPOTHESIS: the object kept at +0xf4, the parent control, the row's number (the control is
	// named by it), and the position handed to 0x0048e947.
	tShuttleConversionEntry( void *param_1, tObjBase *parent, short index, int x, int y );
	virtual ~tShuttleConversionEntry();
	// HYPOTHESIS: a member (the destructor calls it with this still in place).
	void fn_0048e947( short x, short y );
	// HYPOTHESIS: a member: it puts the percentage in the gauge and says whether it is 100.
	bool fn_0048e98b();

	char m_szD4[0x20];
	void *field_f4;
	// HYPOTHESIS: the first object takes a position through slot 6, the second supplies its origin.
	tObjBase *field_f8;
	tObjBase *field_fc;
	tGauge *field_100;	// the first gauge among the children of field_f8
	bool field_104;
	int field_108;
	int field_10c;
};
typedef char tShuttleConversionEntry_size_is_0x110[ sizeof( tShuttleConversionEntry ) == 0x110 ? 1 : -1 ];	// 0x0048e372 allocates it

// HYPOTHESIS: a member of tShuttleConversionEntry: it sets the byte at +0x104, which that class's
// constructor clears, and calls slot 4 of the object the constructor stores at +0xf4. No class is
// recorded for it, so it is declared free, taking the object in ecx.
void __fastcall fn_0048e1fa( tShuttleConversionEntry *entry );

#endif	// tShuttleConversionEntry_h

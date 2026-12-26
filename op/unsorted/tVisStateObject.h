//	tVisStateObject.h: tVisStateObject, the visual object with a state, the base of tControl.
// Evidence:  class (RTTI: tVisStateObject is a tVisObject, tObjBase; type descriptor 0x00853ba0;
// original file unknown)

#ifndef tVisStateObject_h
#define tVisStateObject_h 1

#include "unsorted/tVisObject.h"

// HYPOTHESIS: the original declares no destructor: tControl's (0x004c0861) stores tVisObject's
// vftable (0x007a2340) right after its members, with no tVisStateObject vftable between.
// The state flags at +0x68 are read by slot 14 (0x004c0850, bit 0) and slot 16 (0x004c0857,
// bit 2), which tControl, tDragBar and tDropList keep. Where the class ends is not known: the
// members up to tControl's +0x70 are declared here.
class tVisStateObject : public tVisObject
{
public:
	// 0x004cc126, defined in fn_004CC000.cpp; tControl's constructor (0x00684a70) expands it.
#ifdef TVISSTATEOBJECT_INLINE_CONSTRUCTOR	// MATCH-ONLY: seen by the unit of 0x00684a70 alone; tSFCStatic's constructor calls it
	tVisStateObject()
	{
		field_68 = 0;
		field_64 = 0;
		field_6c = 0;
	}
#else
	tVisStateObject();
#endif
#ifdef fn_tStaticText_cpp
	// MATCH-ONLY: the inline twin of the constructor, which tStaticText's (0x0068a840) expands; an
	// inline definition of the constructor itself would clash with the out-of-line one. Only
	// tStaticText.cpp sees it: the added declarations change the code VC6 generates for 0x0048eb9f.
	enum fn_eInlineTwin { fn_kInlineTwin };
	tVisStateObject( fn_eInlineTwin )
	{
		field_68 = 0;
		field_64 = 0;
		field_6c = 0;
	}
#endif
	// HYPOTHESIS: non-virtual here; the two look like the class's slots 14 and 16.
#ifdef TVISSTATEOBJECT_STATE_MEMBERS	// MATCH-ONLY: declared in every unit they change 0x0048eb9f
	void fn_00685b10( bool a );
	void fn_00685b70( bool a );
#endif
#ifdef fn_tVisStateObject_cpp	// MATCH-ONLY: only the unit that defines them sees these
	int fn_004c0850();
	int fn_004c0857();
#endif
	int field_64;	// HYPOTHESIS: not read by any function written so far
	int field_68;	// the state flags
	int field_6c;	// HYPOTHESIS: not read by any function written so far
};

typedef char tVisStateObject_size_is_0x70[ sizeof( tVisStateObject ) == 0x70 ? 1 : -1 ];

#endif	// tVisStateObject_h

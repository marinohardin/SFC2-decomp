// Unit:      unsorted/fn_004C1565.cpp
// Functions: 0x004c1565 to 0x004c178f, 14 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tButtonAsset.h"
#include "unsorted/tDropItem.h"	// fn_004c2095_twin
#include "unsorted/tDropList.h"
#include "unsorted/tDropListData.h"	// tListData
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object is not known.
// FUNCTION: STARFLEETOP 0x004c1559
void fn_004c1559()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x004c15d3
void tDropList::vfunction37( tAsset *asset )
{
	tValueBtnAsset *btn = dynamic_cast< tValueBtnAsset * >( asset );
	if ( btn == 0 )
		return;

	tString text;
	// HYPOTHESIS: the asset's text, word and short as tDisableToggle::vfunction37 reads them.
	tString &name = *(tString *)&btn->field_B0[ 0 ];
	// The text is taken out of the asset while tValueBtn loads it, and put back after.
	if ( name.mStrLen() )
	{
		text = name;
		name = "";
	}
	tValueBtn::vfunction37( btn );
	if ( text.mStrLen() )
	{
		int count = (*(std::vector<void*> *)&btn->field_11C.field_08).size();
		unsigned short id = *(unsigned short *)&btn->field_B0[ 0xdc - 0xb0 ];
		field_1cc.fn_004c22b0( id, *(int *)&btn->field_B0[ 0xd8 - 0xb0 ], text.mCharStr(), count );
		name = text;
	}
}

// FUNCTION: STARFLEETOP 0x004c16ba
tDropList *fn_004c16ba()
{
	return new tDropList;
}

// MATCH-ONLY: see unsorted/tDropList.h.
inline tDropList_Bytes1bc::tDropList_Bytes1bc( void *listData )
{
	( (tListData *)listData )->tListData::tListData();
}

// MATCH-ONLY: 0x004c2292 under the one name its other caller (0x004c1ef5) uses.
// It is called for the first member, so that no unwind state of that member stands around the call.
inline fn_004c2095_member::fn_004c2095_member( void *owner )
{
	( (fn_004c2095_twin *)owner )->fn_004c2095_twin::fn_004c2095_twin();
}

inline fn_004c229e_owner::fn_004c229e_owner()
	: m_00( this )
{
}

// FUNCTION: STARFLEETOP 0x004c16ef
tDropList::tDropList()
	: field_1bc( &field_1a0 )
{
	field_70 = 0;
	field_1b4 = 0;
	field_1b8 = 0;
	field_18c = 0;
}

#include "unsorted/tValueBtn.h"

// The analysis names it tNotifiee::~tNotifiee; the body is tValueBtn's constructor.
// FUNCTION: STARFLEETOP 0x004c178f
tValueBtn::tValueBtn()
{
	field_140 = 0;
}

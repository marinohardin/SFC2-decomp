// Unit:      unsorted/tMultiStateSel.cpp
// Functions: 0x004c974c to 0x004c980d, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMultiStateSel.h"
#include "unsorted/tValueBase.h"

// FUNCTION: STARFLEETOP 0x004c974c
// FUNCTION: STARFLEETOP 0x004c9768
tMultiStateSel::~tMultiStateSel()
{
}

// FUNCTION: STARFLEETOP 0x004c977d
void tMultiStateSel::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 2:
		vfunction15( true );
		break;
	case 1:
		vfunction15( false );
		// The original's case 1 runs on into case 3.
	case 3:
		{
			tValue<long> *value = dynamic_cast< tValue<long> * >( field_0x4 );
			if ( value && field_180 != *value << 1 )
			{
				field_180 = *value << 1;
				field_70 = field_180;
				if ( field_17c )
					field_70++;
				vfunction42();
				fn_0045f4c2();
			}
		}
		break;
	}
}

// HYPOTHESIS: the click handler (slot 43): toggles the selection and shows its state.
// FUNCTION: STARFLEETOP 0x004c980d
void tMultiStateSel::vfunction43( tPoint pt )
{
	field_17c = !field_17c;
	field_70 = field_180;
	if ( field_17c )
		field_70++;
	vfunction42();
	fn_0045f4c2();
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004cacba ??_EtMultiStateSel@@WBBA@AEPAXI@Z

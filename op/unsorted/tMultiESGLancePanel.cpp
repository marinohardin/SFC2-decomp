// Unit:      unsorted/tMultiESGLancePanel.cpp
// Functions: 0x0049542a to 0x004954d4, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMultiplePanel.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: as tMultiMaulerPanel; only the slots 0x004954d4 uses are declared.
class tMultiESGLancePanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );
	virtual tBaseWeapon *vfunction9( int n );
};

// Defined in unsorted/fn_004D3143.cpp; reads the value of a named radio in a group.
long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x004954d4
void tMultiESGLancePanel::vfunction5( int *p )
{
	if ( *p == 0x100b4 )
	{
		tBaseWeapon *pWeapon = 0;
		// The radio's values start at 1.
		int mode = fn_004d3551( (long)"A6_ESGLANCE", (long)"ESGLanceRadio" ) - 1;
		switch ( mode )
		{
		case 0:
			while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 )
				pWeapon->vfunction63();
			break;
		case 1:
			while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 )
			{
				pWeapon->vfunction62();
				vfunction2( 1 );
			}
			break;
		}
	}
}

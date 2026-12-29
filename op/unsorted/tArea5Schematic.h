//	tArea5Schematic.h: tArea5Schematic, the schematic panel of area 5.
// Evidence:  RTTI (original file unknown). Moved from tArea5Schematic.cpp for its other users.

#ifndef tArea5Schematic_h
#define tArea5Schematic_h 1

#include "unsorted/tSchematicPanel.h"

// RTTI: tArea5Schematic : tSchematicPanel (vtable 0x007a0f5c).
class tArea5Schematic : public tSchematicPanel
{
public:
	tArea5Schematic( long param_1 );
	virtual ~tArea5Schematic();
	virtual void vfunction2( c_0046aa10_message *msg );
	virtual void vfunction3();
	virtual void vfunction7();

	// HYPOTHESIS: the time of vfunction3's last step plus a random part of 105991.
	double m_160;
};

#endif	// tArea5Schematic_h

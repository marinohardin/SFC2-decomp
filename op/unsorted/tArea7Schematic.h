//	tArea7Schematic.h: tArea7Schematic, the schematic panel of area 7.
// Evidence:  RTTI (original file unknown). Moved from tArea7Schematic.cpp for its other users.

#ifndef tArea7Schematic_h
#define tArea7Schematic_h 1

#include "unsorted/tSchematicPanel.h"

// HYPOTHESIS: the member names are their offsets; the constructor's parameter is only stored.
class tArea7Schematic : public tSchematicPanel
{
public:
	tArea7Schematic( long param_1 );
	virtual ~tArea7Schematic();
	virtual void vfunction2( c_0046aa10_message *msg );
	virtual void vfunction3();

	double m_160;	// HYPOTHESIS: the time of the next update
};
typedef char tArea7Schematic_size_is_0x168[ sizeof( tArea7Schematic ) == 0x168 ? 1 : -1 ];

#endif	// tArea7Schematic_h

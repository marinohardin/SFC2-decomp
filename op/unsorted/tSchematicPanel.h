//	tSchematicPanel.h: tSchematicPanel (RTTI), the base of tArea7Schematic.
// Evidence:  RTTI and vtable class names (original file unknown)

#ifndef tSchematicPanel_h
#define tSchematicPanel_h 1

#include "unsorted/tReconnector.h"

class tShadowShip;

// HYPOTHESIS: the member names are their offsets; the layout is what vfunction5, vfunction6 and
// tArea7Schematic's constructor (0x004a65a7) and update (0x004a66e1) use. vfunctionN is slot N-1.
class tSchematicPanel
{
public:
	tSchematicPanel();
	virtual ~tSchematicPanel();
	virtual void vfunction2( int *param_1 );
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	// HYPOTHESIS: a member of this class, by its address and the members it uses.
	void fn_004a6069( const char* text );

	// HYPOTHESIS: what the shadow ship's slots 3 and 4 returned at the last refresh.
	long m_04;
	long m_08;
	long m_0c;
	long m_10;	// HYPOTHESIS: the parent the controls are made under
	const char* m_psz14;
	// HYPOTHESIS: control names, as fn_004d3340 takes one.
	const char* m_psz18;
	char m_1c[0x3c];
	const char* m_psz58;
	const char* m_psz5c;
	char m_60[0x3c];
	char m_9c[0x3c];
	char m_d8[0x3c];
	bool m_114;	// HYPOTHESIS: the schematic's controls are made
	bool m_115;	// HYPOTHESIS: the control m_psz58 names is made
	tShadowShip* m_p118;
	// HYPOTHESIS: a tReconnector, as 0x004d3592 and 0x00671880 take one; tArea7Schematic's
	// constructor does not construct it, so it is this class's.
	tReconnector m_11c;
};
typedef char tSchematicPanel_size_is_0x15c[ sizeof( tSchematicPanel ) == 0x15c ? 1 : -1 ];

#endif	// tSchematicPanel_h

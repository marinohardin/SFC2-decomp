//	tSchematicPanel.h: tSchematicPanel (RTTI, vtable 0x007a0f3c), the base of tArea5Schematic and
//	tArea7Schematic.
// Evidence:  RTTI and vtable class names (original file unknown)

#ifndef tSchematicPanel_h
#define tSchematicPanel_h 1

#include "unsorted/tReconnector.h"

class tShadowShip;
struct c_0046aa10_message;

// HYPOTHESIS: the member names are their offsets; the members up to m_15c are this class's, since
// tArea5Schematic's constructor (0x004a627b) uses the tReconnector without constructing it.
class tSchematicPanel
{
public:
	tSchematicPanel();
	virtual ~tSchematicPanel();
	// Slot 1 takes a message; slot 2 is the periodic step (tArea5Schematic's 0x004a6360 and
	// 0x004a6505).
	virtual void vfunction2( c_0046aa10_message *msg );
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	// HYPOTHESIS: a member of this class, by its address and the members it uses.
	void fn_004a6069( const char* text );
	// HYPOTHESIS: a member of this class, by its address and the members it uses.
	void fn_004a6048();

	// HYPOTHESIS: the results of slots 3, 4 and 6 of m_118 last shown (0x004a6505 compares them);
	// the third is m_15c.
	long m_04;
	long m_08;
	long m_0c;
	// HYPOTHESIS: the constructor argument of tArea5Schematic, the parent the controls are made under.
	long m_10;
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
	tShadowShip* m_118;
	tReconnector m_11c;
	long m_15c;
};
typedef char tSchematicPanel_size_is_0x160[ sizeof( tSchematicPanel ) == 0x160 ? 1 : -1 ];

#endif	// tSchematicPanel_h

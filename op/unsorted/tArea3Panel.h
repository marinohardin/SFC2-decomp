//	tArea3Panel.h: tArea3Panel, the base class of the fleet panel.
// Evidence:  the analysis's class names for the panel's functions (original file unknown)

#ifndef tArea3Panel_h
#define tArea3Panel_h 1

class tObject_0042496f;
class tVisGroup;
class tVisObject;

void fn_004d3340(const char *pszName);
// HYPOTHESIS: base class of the fleet panel; its constructor is at 0x0048a734.
class tArea3Panel
{
public:
	tArea3Panel();
	// Inline: tFleetPanel's destructor (0x0048c05c) ends with this body.
	virtual ~tArea3Panel();
	// HYPOTHESIS: the vtable slot between the destructor and 0x0048a9c1.
	virtual void vfunction2();
	// HYPOTHESIS: the base handler at 0x0048a9c1 that 0x0048c3a6 falls back to.
	virtual void vfunction3(int *param_1);
	// vtable 0x0079ffa0 slot 3 is _purecall; tFleetPanel (0x0048c418), t2DMapPanel (0x0048de82)
	// and tEnergyPanel (0x0048b317) fill it.
	virtual void vfunction4() = 0;
	// Slot 4: 0x004bd431 (folded, empty) in the base; tEngineeringPanel (0x0048b84e) and
	// tDefensePanel (0x0048b118) override it.
	virtual void vfunction5();
	// HYPOTHESIS: a member of this class (it lies between its functions, and 0x0048b84e calls it
	// on the panel): makes a ship's schematic under a parent and returns it. The two buffers
	// hold its names; the second argument's meaning is not known.
	tVisGroup *fn_0048a77a(tObject_0042496f *pShip, int param_2, char *pszName, char *pszForm, tVisObject *pParent);
	// HYPOTHESIS: a string handed to 0x004d3331 by the fleet panel.
	const char *m_psz04;
};
// The destructor at 0x0048b2de (16 bytes, sets the vtable and hands m_psz04 to 0x004d3340)
// is the out-of-line copy t2DMapPanel's and tEnergyPanel's deleting destructor (0x0048ddcf)
// call; it lies in tEnergyPanel.cpp's address range.
typedef char tArea3Panel_size_is_0x8[ sizeof( tArea3Panel ) == 0x8 ? 1 : -1 ];

// FUNCTION: STARFLEETOP 0x0048a754
// FUNCTION: STARFLEETOP 0x0048ac38
inline tArea3Panel::~tArea3Panel()
{
	fn_004d3340(m_psz04);
}

#endif // tArea3Panel_h

//	tHelmPanel.cpp: tHelmPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "Tiger/tstring.h"
#include "unsorted/tArea3Panel.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityControl.h"
#include "unsorted/tHelmOfficerSystem.h"
#include "unsorted/fn_0090be9c_type.h"

extern "C" int sprintf(char *, const char *, ...);
long fn_004d33a8( long arg1, long arg2 );

extern tEntityMgr g_008e1060;
// HYPOTHESIS: the current time.
extern double g_00c7c148;
// HYPOTHESIS: the button of the helm group last selected.
extern int g_0084c5f8;

// HYPOTHESIS: layout recovered from the functions below; unknown members are padding.
class tHelmPanel : public tArea3Panel
{
public:
	tHelmPanel();
	virtual ~tHelmPanel();
	virtual void vfunction4();

	int m_n08;	// HYPOTHESIS: the panel's kind; the constructor sets 1
	char m_pad0c[4];
	tString m_str10;	// HYPOTHESIS: the text shown as "A3_HetPercent"
	double m_d38;	// HYPOTHESIS: the time of the next update
};

// HYPOTHESIS: slot 7 of the entity returns its controller (0x004b14db calls tEntityControlShip's
// 0x00423025 on it), and slot 79 of the ship's systems its helm officer.
// FUNCTION: STARFLEETOP 0x0048c689
tHelmPanel::tHelmPanel()
{
	m_n08 = 1;
	m_psz04 = "A3_HELM";
	fn_004d3331(m_psz04);

	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
	if (ship)
	{
		tEntityControl *control = (tEntityControl *)((tEntity *)ship)->vfunction8();
		fn_004d3564(m_psz04, "HelmGroup", control->fn_0043666d() + 1);
		if (ship->field_0xad4)
		{
			tHelmOfficerSystem *helm = (tHelmOfficerSystem *)ship->field_0xad4->vfunction80();
			if (helm)
			{
				fn_004d33a8(0x10040, ((fn_owner_slot79_result *)helm)->fn_0043c019() != 0);
				tString name(*helm->vfunction106());
				fn_004d3179("A3_HelmName", name);
				fn_004d3179("A3_HetPercent", m_str10);
			}
		}
	}
	m_d38 = 0.0;
}

// FUNCTION: STARFLEETOP 0x0048c78c
// FUNCTION: STARFLEETOP 0x0048c7a8
tHelmPanel::~tHelmPanel()
{
}

// HYPOTHESIS: the panel's periodic update, as tCommunicationsPanel's (0x0048adfe).
// FUNCTION: STARFLEETOP 0x0048c7eb
void tHelmPanel::vfunction4()
{
	double now = g_00c7c148;
	if (now - m_d38 < 201234.0)
		return;

	fn_0090be9c_type *rate = g_0090be9c;
	m_d38 = (double)rate->vfunction7() / (double)rate->field_20 * 109991.0 + now;

	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
	if (ship)
	{
		tEntityControl *control = (tEntityControl *)((tEntity *)ship)->vfunction8();
		int button = control->fn_0043666d() + 1;
		if (g_0084c5f8 != button)
			fn_004d3564("A3_HELM", "HelmGroup", button);
		g_0084c5f8 = button;

		if (ship->field_0xad4)
		{
			tHelmOfficerSystem *helm = (tHelmOfficerSystem *)ship->field_0xad4->vfunction80();
			if (helm)
			{
				tString name(*helm->vfunction106());
				fn_004d3179("A3_HelmName", name);
				char text[25];
				sprintf(text, "%3.1f", helm->fn_0043c547() * 100.0f);
				m_str10 = tString(text);
				fn_004d3179("A3_HetPercent", m_str10);
				fn_004d33a8(0x10040, ((fn_owner_slot79_result *)helm)->fn_0043c019() != 0);
			}
		}
	}
}

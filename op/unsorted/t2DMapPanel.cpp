//	t2DMapPanel.cpp: t2DMapPanel, a tArea3Panel.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tArea3Panel.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/t2DMapControl.h"

// HYPOTHESIS: the type; t2DMapControl's destructor clears it, so it is likely the map control.
extern int g_00916f74;

// HYPOTHESIS: only the members the functions written so far need are declared.
class t2DMapPanel : public tArea3Panel
{
public:
	t2DMapPanel();
	virtual ~t2DMapPanel();
	virtual void vfunction3(int *param_1);
	virtual void vfunction4();

	int m_08;
	int m_0c;
	float m_10;
	int m_14;
	double m_18;
};

t2DMapPanel::t2DMapPanel()
{
	m_08 = 7;
	m_psz04 = "A3_2DMAP";
	// HYPOTHESIS: an unsigned count at +0x14c of the object g_00916f74 points to.
	m_10 = g_00916f74 ? (float) ((unsigned int *) g_00916f74)[0x14c / 4] : 0.0f;
	fn_004d3331(m_psz04);
	m_18 = 0.0;
}

// MATCH-ONLY: the panel has nothing of its own to destroy (0x0048ddcf calls tArea3Panel's
// destructor directly); declaring it keeps that call out of line, as in the original.
// FUNCTION: STARFLEETOP 0x0048ddcf
inline t2DMapPanel::~t2DMapPanel()
{
}

// Two events step m_10 up or down by one; the map control takes it and its own count is read back.
// FUNCTION: STARFLEETOP 0x0048ddeb
void t2DMapPanel::vfunction3(int *param_1)
{
	switch (*param_1)
	{
	case 0x1006f:
		if (g_00916f74)
		{
			m_10 += 1.0f;
			((t2DMapControl *) g_00916f74)->fn_004ceb50((int) m_10);
			m_10 = (float) ((t2DMapControl *) g_00916f74)->field_14c;
		}
		break;
	case 0x1006e:
		if (g_00916f74)
		{
			m_10 -= 1.0f;
			((t2DMapControl *) g_00916f74)->fn_004ceb50((int) m_10);
			m_10 = (float) ((t2DMapControl *) g_00916f74)->field_14c;
		}
		break;
	}
}

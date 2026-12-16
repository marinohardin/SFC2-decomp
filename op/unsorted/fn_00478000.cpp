//	fn_00478000.cpp: functions by 4 KB page, 0x0047835f to 0x00478f66.
// Evidence:  page (original file unknown)

#include "unsorted/tState_CampaignSelector.h"
#include "unsorted/c_0046aa10_msg.h"

namespace tState_Namespace_CampaignSelector
{

// FUNCTION: STARFLEETOP 0x0047835f
void tState_CampaignSelector::vfunction15(c_0046aa10_message *param_1)
{
	switch (param_1->m_04)
	{
	case 0x103:
		param_1->id = 0x102;
		break;
	}
}

}

#include "Source/network/NetMsgClass.h"
#include "unsorted/fn_0051d5d9_Holder.h"
#include "unsorted/tNetControl.h"

// HYPOTHESIS: field names unknown; the types come from the sender at 0x0051d7cf.
struct tNetMsg_kAICalculation: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	char fIndex;
	long field_8;
	long field_c;
};

extern char g_00859020[];

// HYPOTHESIS: the symbol table calls this the message's destructor, but it takes the holder at
// 0x0096e7c8 as this and only builds the message as a local.
// FUNCTION: STARFLEETOP 0x0051d7cf
void fn_0051d5d9_Holder::fn_0051d7cf()
{
	for (int i = 0; i < m00; i++) {
		fn_0051d7cf_Entry *entry = mA8[m04[i].m00];
		if (entry != 0) {
			if (entry->m04 == 0) {
				entry->m0c(entry->m08, m04[i].m00, m04[i].m04, m04[i].m08, m04[i].m0c);
			} else if (entry->m04 == 1) {
				tNetMsg_kAICalculation msg;
				msg.fIndex = m04[i].m00;
				msg.field_8 = m04[i].m04;
				msg.field_c = m04[i].m08;
				gNetControl.mQueueMsg(&msg, tNetMsg::kAICalculation,gNetControl.fn_00431c79(), entry->m08, 0.0);
			}
			if (m04[i].m04 == 1)
				fn_0051d6de(m04[i].m00);
		}
	}
	m00 = 0;
}

// HYPOTHESIS: the first virtual is the SDK's mGetMap, returning the class's static map; its fields are not known.
// FUNCTION: STARFLEETOP 0x0051d87e
const tNetMsg::tMapItem *tNetMsg_kAICalculation::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00859020;
}

// Unit:      unsorted/fn_00530000.cpp
// Functions: 0x005306c2 to 0x00530a10, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "unsorted/c_0043127f_node.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kDisplayInGameMessage.h"
#include "unsorted/tObject_0096ed60.h"

// HYPOTHESIS: the lines a text is split into by 0x00530c03: a count, then a number and a string
// for each of up to 62 lines. The number is sent as the message's time. The name is unknown.
class C_00530b76
{
public:
	C_00530b76();
	~C_00530b76();	// 0x00530bed
	void fn_00530c03(std::string aText);

	int m_000;
	int m_004[62];
	std::string m_0fc[62];
};

// HYPOTHESIS: queues every line of a text as a tNetMsg_kDisplayInGameMessage, to one player when
// aPlayer is found and to the player 0x004324ab gives otherwise. The symbol table calls this
// tNetMsg::~tNetMsg, from the message's vtable, but it takes four arguments. No object is read,
// so it could also be a member of a class that is not known.
// FUNCTION: STARFLEETOP 0x0053080e
void __stdcall fn_0053080e(int aPlayer, const char *aText, int a3, int a4)
{
	if (gNetControl.fn_004317c3())
	{
		c_0043127f_node *player = gNetControl.fn_00431523(aPlayer);
		std::string text(aText);
		C_00530b76 lines;

		lines.fn_00530c03(text);

		for (int i = 0; i < lines.m_000; i++)
		{
			tNetMsg_kDisplayInGameMessage msg;

			C_0052ccf9 *record = gObject_0096ed60.fn_0052ccf9();
			record->m_14f0 = a4;
			{
				tString line(lines.m_0fc[i]);
				msg.fField4 = line;
			}
			msg.fField4 = *gObject_0096ed60.fn_0052ce67(&msg.fField4);
			msg.fField30 = a4;
			msg.fField2C = a3;

			if (player)
			{
				int id = player->field_68;
				gNetControl.mQueueMsg(&msg, 0x45, id, -1, lines.m_004[i]);
			}
			else
			{
				gNetControl.mQueueMsg(&msg, 0x45, gNetControl.fn_004324ab(), -1, lines.m_004[i]);
			}
		}
	}
}

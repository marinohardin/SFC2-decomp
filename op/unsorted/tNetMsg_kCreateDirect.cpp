#include "unsorted/tNetMsg_kCreateDirect.h"

extern char g_0083d06c[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x004197b3
const tNetMsg::tMapItem *tNetMsg_kCreateDirect::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0083d06c;
}

#include "unsorted/tPhaserBank.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"

extern tEntityMgr g_008e1060;
extern double g_00799f68;

// HYPOTHESIS: sorts the recovery timers of the banks into ascending order.
// FUNCTION: STARFLEETOP 0x004e340e
void tPhaserBank::fn_004e340e()
{
	int n = vfunction106();
	for( int i = 0; i < n; i++ )
	{
		for( int j = i + 1; j < n; j++ )
		{
			if( field_470[i] > field_470[j] )
				fn_004d871f( &field_470[i], &field_470[j] );
		}
	}
}

// HYPOTHESIS: sends the create message for the bank's shot to its target, delayed by the
// frame time plus three times the argument, as tPhaserB's 0x004e5022.
// FUNCTION: STARFLEETOP 0x004e3b3e
void tPhaserBank::fn_004e3b3e(float param_1)
{
	int value = fn_004e3598(-1, 0);
	tNetMsg_kCreateDirect msg;
	msg.field_0x4 = fTarget;
	msg.field_0x8 = g_008e1060.mGetNextPlayerID();
	// MATCH-ONLY: the byte at +0xc4 lies in tBaseWeapon's unnamed padding.
	msg.field_0xd = field_c4;
	msg.field_0xc = (unsigned char)fWeaponType;
	msg.field_0xe = field_fc;
	msg.field_0x10 = value;
	msg.field_0x14 = (unsigned char)vfunction140();
	fn_0090be9c_type *source = g_0090be9c;
	unsigned int count = source->vfunction7();
	unsigned int frame = (int)(count * g_00799f68 / source->field_20);
	gNetControl.mQueueMsg(&msg, 6, vfunction37(), param_1 * 3.0f + (frame + 1) * 50);
}

#include "unsorted/tNetMsg_kClearPreviousStoresTrigger.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
extern tEntityMgr g_008e1060;
extern long g_0083bb28;

// HYPOTHESIS: the symbol table gives 0x0044255f no class; only the three members it uses are declared.
class fn_0044255f_Object
{
public:
	void fn_0044255f( long a );

	char m_pad0[0x474];
	long field_0x474;
	char m_pad478[0x47c - 0x478];
	long field_0x47c;
	long field_0x480;
};

// HYPOTHESIS: the symbol table gives 0x00442a2d and its two callees no class.
class fn_00442a2d_Object
{
public:
	// HYPOTHESIS: three ints; only the third is written here.
	struct Data
	{
		long field_0x0;
		long field_0x4;
		long field_0x8;
	};

	void fn_0044282e( long a, long b, Data *data, int c );
	void fn_004428a8( Data *data, int b );
	void fn_00442a2d( long a, long b, long c );
};

// FUNCTION: STARFLEETOP 0x004422a5
void tNetMsg_kClearPreviousStoresTrigger::fn_004422a5( int a, int b )
{
	if( field_0x4 == -1 && field_0x8 )
		// HYPOTHESIS: field_0x8 points at an object whose ID sits at +0x1c.
		field_0x4 = ((int *)field_0x8)[7];
	if( g_008e1060.fn_004235fa( field_0x4 ) )
		fn_004423ac( a, b );
	else
	{
		tNetMsg_kClearPreviousStoresTrigger msg;
		msg.field_0x4 = a;
		msg.field_0x8 = b;
		gNetControl.mQueueMsg( &msg, 0x66, g_008e1060.fn_0042370f( field_0x4 ), field_0x4, -1.0 );
	}
}

// FUNCTION: STARFLEETOP 0x0044255f
void fn_0044255f_Object::fn_0044255f( long a )
{
	// HYPOTHESIS: the first statement reads the delay through a reference, the second reads the member.
	long &delay = field_0x474;
	field_0x480 = g_0083bb28 - delay + a;
	field_0x47c = g_0083bb28 + field_0x474;
}

// FUNCTION: STARFLEETOP 0x00442a2d
void fn_00442a2d_Object::fn_00442a2d( long a, long b, long c )
{
	Data data;
	fn_0044282e( a, b, &data, 0 );
	data.field_0x8 = c;
	fn_004428a8( &data, 0 );
}

#include "unsorted/tGameState.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tValueBase.h"

void fn_004d3306( long arg1 );
long fn_004d33a8( long arg1, long arg2 );

// 0x004caf40 walks eight-byte entries, comparing the name at +4 and reading
// the control ID at +0. The entry with a null name terminates the table.
struct s_0084c448
{
	long m_00;
	const char *m_04;
};
extern s_0084c448 g_0084c448[12];
extern const char g_0079ff34[];
extern const char g_0079ff0c[];
extern const char g_0079ff28[];

// RTTI and vtable 0x0079ff44 identify the derived state. The constructor at
// 0x0048a64f calls tGameState::tGameState and initializes through +0x1160.
// Only the fields used by the recovered helpers are declared here.
namespace tState_Namespace_VesselLibrary { class tState_VesselLibrary : public tGameState
{
public:
	virtual char *vfunction13();	// slot 12
	virtual void vfunction15( c_0046aa10_message *msg );	// slot 14
	void fn_00489946();
	void fn_00489973();
	int fn_004899d0( int control );
	// HYPOTHESIS: the parameter types and bool return are inferred from the index comparison at +0x44 and the result in AL.
	bool fn_0048a1b4( long value, int filter );
	void fn_0048a55f( int value );

private:
	// 0x00489946 sets the name passed to the control helpers.
	const char *m_0c;
	char m_pad_10[0x2c - 0x10];
	// 0x0048a64f constructs tValueBase at +0x2c and installs the tValue<long> vtable.
	tValue<long> m_2c;
	char m_pad_48[0x1164 - 0x48];
};
}

// HYPOTHESIS: returns the state's name.
// FUNCTION: STARFLEETOP 0x00489744
char *tState_Namespace_VesselLibrary::tState_VesselLibrary::vfunction13()
{
	return "VesselLibrary";
}

// FUNCTION: STARFLEETOP 0x00489946
void tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_00489946()
{
	m_0c = g_0079ff34;
	fn_004d31ed( m_0c, 1, g_0084c448, 640, 480 );
	fn_004d3306( (long) g_0079ff28 );
}

// FUNCTION: STARFLEETOP 0x00489973
void tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_00489973()
{
	m_0c = g_0079ff0c;
	fn_004d31ed( m_0c, 1, g_0084c448, 640, 480 );
	int control = 0x10009;
	do
	{
		const long value = m_2c.m18;
		const int filter = fn_004899d0( control );
		fn_004d34c5( control, !fn_0048a1b4( value - 1, filter ) );
	}
	while (++control <= 0x1000c);
}

// FUNCTION: STARFLEETOP 0x004899d0
int tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_004899d0( int control )
{
	switch (control)
	{
	case 0x10009:
		return 4;
	case 0x1000a:
		return 3;
	case 0x1000b:
		return 2;
	case 0x1000c:
		return 0;
	default:
		return -1;
	}
}
// FUNCTION: STARFLEETOP 0x0048a322
void tState_Namespace_VesselLibrary::tState_VesselLibrary::vfunction15( c_0046aa10_message *msg )
{
	switch ( msg->m_04 )
	{
	case 0x103:
		msg->id = 0x104;
		break;
	case 0x102:
		msg->id = 0x105;
		break;
	}
}

// 0x0048a59c maps inputs 0 through 8 to arguments 0, 0, 1, 2, 3, 7, 6, 4, 5. The cases follow ascending target addresses.
// FUNCTION: STARFLEETOP 0x0048a55f
void tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_0048a55f( int value )
{
	switch (value)
	{
	case 2:
		fn_004d33a8( 0x10005, 1 );
		break;
	case 3:
		fn_004d33a8( 0x10005, 2 );
		break;
	case 4:
		fn_004d33a8( 0x10005, 3 );
		break;
	case 7:
		fn_004d33a8( 0x10005, 4 );
		break;
	case 8:
		fn_004d33a8( 0x10005, 5 );
		break;
	case 6:
		fn_004d33a8( 0x10005, 6 );
		break;
	case 5:
		fn_004d33a8( 0x10005, 7 );
		break;
	default:
		fn_004d33a8( 0x10005, 0 );
		break;
	}
}

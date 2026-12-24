// Unit:      unsorted/fn_00428417.cpp
// Functions: 0x00428417 to 0x00428e53, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tTransporterHoldItem.h"

void __stdcall fn_005248bf(float, float);

extern const float g_00798360;

// FUNCTION: STARFLEETOP 0x00428417
void tTransporterHoldItem::fn_00428417( nDataStore::tOutput& output )
{
	output << (int32u)m_0c << (int32u)m_10;
}

// HYPOTHESIS: a constructor of a class that nothing names.
struct fn_004285dd_Holder
{
	int m_00;
	float m_04;
	int m_08;
	char m_0c;
	float m_10;
	int m_14[25];
	fn_004285dd_Holder();
};

// FUNCTION: STARFLEETOP 0x004285dd
fn_004285dd_Holder::fn_004285dd_Holder()
{
	m_00 = 0;
	m_04 = g_00798360;
	m_08 = -1;
	m_0c = -1;
	m_10 = 0.0f;
	for( int i = 0; i < 25; i++ )
	{
		m_14[i] = 0;
	}
}

// HYPOTHESIS: a constructor of a class that nothing names.
struct fn_0042874c_Holder
{
	int m_00;
	int m_04;
	fn_0042874c_Holder( int a, float b, float c );
};

// FUNCTION: STARFLEETOP 0x0042874c
fn_0042874c_Holder::fn_0042874c_Holder( int a, float b, float c )
{
	fn_005248bf( b, c );
	m_04 = a;
}

// HYPOTHESIS: the callee at 0x004d6eb6 is the base class's constructor; nothing names either class.
struct fn_004d6eb6_Base
{
	char pad00[0x14];
	fn_004d6eb6_Base();
};

struct fn_00428771_Holder : public fn_004d6eb6_Base
{
	int m_14;
	char m_18[10];
	fn_00428771_Holder( int a );
};

// FUNCTION: STARFLEETOP 0x00428771
fn_00428771_Holder::fn_00428771_Holder( int a )
{
	m_14 = a;
	for( int i = 0; i < 10; i++ )
	{
		m_18[i] = 0;
	}
}

// HYPOTHESIS: a constructor of a class that nothing names, and the types of what it stores.
struct fn_00428791_Holder : public fn_00428771_Holder
{
	int m_24;
	int m_28;
	int m_2c;
	int m_30;
	int m_34;
	fn_00428791_Holder( int a, int b, int c, int d, int e );
};

// FUNCTION: STARFLEETOP 0x00428791
fn_00428791_Holder::fn_00428791_Holder( int a, int b, int c, int d, int e )
	: fn_00428771_Holder( 0 )
{
	m_24 = a;
	m_28 = b;
	m_2c = c;
	m_30 = d;
	m_34 = e;
}

// HYPOTHESIS: the callee at 0x004d6ec7 is a member's constructor; nothing names either class.
// It is the one tBaseWeapon holds at +0x148.
#include "unsorted/fn_004e2895_field148_type.h"



struct fn_004287c3_Holder : public fn_00428771_Holder
{
	fn_004e2895_field148_type m_24;
	fn_004287c3_Holder();
};

// FUNCTION: STARFLEETOP 0x004287c3
fn_004287c3_Holder::fn_004287c3_Holder()
	: fn_00428771_Holder( 1 )
{
}

// HYPOTHESIS: 8-byte entries; the element type is unknown.
extern short g_008f5280[][4];

// FUNCTION: STARFLEETOP 0x00428bcc
short* __stdcall fn_00428bcc( int index )
{
	return g_008f5280[index];
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00428cb5_owner
{
public:
	int fn_00428cb5();

	char	pad00[0x164];
	int	m_164;
};

// FUNCTION: STARFLEETOP 0x00428cb5
int fn_00428cb5_owner::fn_00428cb5()
{
	return m_164;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00428cbc_owner
{
public:
	char fn_00428cbc();

	char	pad00[0x168];
	char	m_168;
};

// FUNCTION: STARFLEETOP 0x00428cbc
char fn_00428cbc_owner::fn_00428cbc()
{
	return m_168;
}

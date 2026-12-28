// Unit:      unsorted/fn_00407D98.cpp

#include "unsorted/fn_00407d98_Object.h"
#include "unsorted/fn_004026ec_Dest.h"
#include "unsorted/fn_004021d1_Checksum.h"
#include "unsorted/tShipSpecs.h"














// HYPOTHESIS: no evidence names the class of the getters from 0x00407e00 on, nor ties it to
// the classes above; sized only as far as the bytes need. The member's type is a 32-bit value.
// The setters 0x00407db2-0x00407df3, which write the same fields, are declared on
// fn_004026ec_Dest in unsorted/fn_00402000.cpp, so this may be that class.
class fn_00407db2_Object
{
public:
	long fn_00407e00();
	long fn_00407e07();
	long fn_00407e0e();
	long fn_00407e15();
	long fn_00407e1c();
	long fn_00407e23();

	char m_00[0x654];
	long m_654;
	long m_658;
	long m_65c;
	long m_660;
	long m_664;
	long m_668;
};

// FUNCTION: STARFLEETOP 0x00407d98
long fn_00407d98_Object::fn_00407d98( fn_00407e2a_Object* object )
{
	if( object )
		return object->fn_00407e2a( m_18 );
	else
		return 0;
}

// FUNCTION: STARFLEETOP 0x00407db2
void fn_004026ec_Dest::fn_00407db2(int v)
{
	((fn_00407db2_Object*)this)->m_654 = v;
}

// FUNCTION: STARFLEETOP 0x00407dbf
void fn_004026ec_Dest::fn_00407dbf(int v)
{
	((fn_00407db2_Object*)this)->m_658 = v;
}

// FUNCTION: STARFLEETOP 0x00407dcc
void fn_004026ec_Dest::fn_00407dcc(int v)
{
	((fn_00407db2_Object*)this)->m_65c = v;
}

// FUNCTION: STARFLEETOP 0x00407dd9
void fn_004026ec_Dest::fn_00407dd9(int v)
{
	((fn_00407db2_Object*)this)->m_660 = v;
}

// FUNCTION: STARFLEETOP 0x00407de6
void fn_004026ec_Dest::fn_00407de6(int v)
{
	((fn_00407db2_Object*)this)->m_664 = v;
}

// FUNCTION: STARFLEETOP 0x00407df3
void fn_004026ec_Dest::fn_00407df3(int v)
{
	((fn_00407db2_Object*)this)->m_668 = v;
}

// FUNCTION: STARFLEETOP 0x00407e00
long fn_00407db2_Object::fn_00407e00()
{
	return m_654;
}

// FUNCTION: STARFLEETOP 0x00407e07
long fn_00407db2_Object::fn_00407e07()
{
	return m_658;
}

// FUNCTION: STARFLEETOP 0x00407e0e
long fn_00407db2_Object::fn_00407e0e()
{
	return m_65c;
}

// FUNCTION: STARFLEETOP 0x00407e15
long fn_00407db2_Object::fn_00407e15()
{
	return m_660;
}

// FUNCTION: STARFLEETOP 0x00407e1c
long fn_00407db2_Object::fn_00407e1c()
{
	return m_664;
}

// FUNCTION: STARFLEETOP 0x00407e23
long fn_00407db2_Object::fn_00407e23()
{
	return m_668;
}

// Feeds the ship's fields to the running checksum and returns the complement of its value. The
// three values of each entry at +0x3c8 go through copies, as in the original.
// HYPOTHESIS: the object is a tShipSpecs: 0x004085c2 passes one, and the offsets agree.
// FUNCTION: STARFLEETOP 0x00407e2a
long fn_00407e2a_Object::fn_00407e2a( fn_004021d1_Checksum* checksum )
{
	tShipSpecs* specs = (tShipSpecs*)this;
	int i;

	checksum->Update( &specs->m_0c, sizeof( specs->m_0c ) );
	checksum->Update( &specs->m_10, sizeof( specs->m_10 ) );
	checksum->Update( &specs->m_378, sizeof( specs->m_378 ) );
	checksum->Update( &specs->m_388, sizeof( specs->m_388 ) );
	checksum->Update( &specs->m_38c, sizeof( specs->m_38c ) );
	checksum->Update( &specs->m_390, sizeof( specs->m_390 ) );
	checksum->Update( &specs->m_37c, sizeof( specs->m_37c ) );
	checksum->Update( &specs->m_380, sizeof( specs->m_380 ) );
	checksum->Update( &specs->m_384, sizeof( specs->m_384 ) );
	checksum->Update( &specs->m_394, sizeof( specs->m_394 ) );
	checksum->Update( &specs->m_398, sizeof( specs->m_398 ) );
	checksum->Update( &specs->m_39c, sizeof( specs->m_39c ) );
	checksum->Update( &specs->m_3a0, sizeof( specs->m_3a0 ) );
	checksum->Update( &specs->m_3a4, sizeof( specs->m_3a4 ) );
	checksum->Update( &specs->m_3a8, sizeof( specs->m_3a8 ) );
	checksum->Update( &specs->m_3c4, sizeof( specs->m_3c4 ) );

	for( i = 0; i < 6; i++ )
		checksum->Update( &specs->m_3ac[i], sizeof( specs->m_3ac[i] ) );

	for( i = 0; i < 25; i++ )
	{
		long first = specs->m_3c8[i].m00;
		long second = specs->m_3c8[i].m04;
		long third = specs->m_3c8[i].m08;
		checksum->Update( &first, sizeof( first ) );
		checksum->Update( &second, sizeof( second ) );
		checksum->Update( &third, sizeof( third ) );
	}

	checksum->Update( &specs->m_558, sizeof( specs->m_558 ) );
	checksum->Update( &specs->m_55c, sizeof( specs->m_55c ) );
	checksum->Update( &specs->m_560, sizeof( specs->m_560 ) );
	checksum->Update( &specs->m_564, sizeof( specs->m_564 ) );
	checksum->Update( &specs->m_568, sizeof( specs->m_568 ) );
	checksum->Update( &specs->m_56c, sizeof( specs->m_56c ) );
	checksum->Update( &specs->m_570, sizeof( specs->m_570 ) );
	checksum->Update( &specs->m_574, sizeof( specs->m_574 ) );
	checksum->Update( &specs->m_578, sizeof( specs->m_578 ) );
	checksum->Update( &specs->m_57c, sizeof( specs->m_57c ) );
	checksum->Update( &specs->m_580, sizeof( specs->m_580 ) );
	checksum->Update( &specs->m_584, sizeof( specs->m_584 ) );
	checksum->Update( &specs->m_588, sizeof( specs->m_588 ) );
	checksum->Update( &specs->m_58c, sizeof( specs->m_58c ) );
	checksum->Update( &specs->m_590, sizeof( specs->m_590 ) );
	checksum->Update( &specs->m_594, sizeof( specs->m_594 ) );
	checksum->Update( &specs->m_598, sizeof( specs->m_598 ) );
	checksum->Update( &specs->m_59c, sizeof( specs->m_59c ) );
	checksum->Update( &specs->m_5a0, sizeof( specs->m_5a0 ) );

	for( i = 0; i < 4; i++ )
		checksum->Update( &specs->m_5a4[i], sizeof( specs->m_5a4[i] ) );

	checksum->Update( &specs->m_5b4, sizeof( specs->m_5b4 ) );
	checksum->Update( &specs->m_5b8, sizeof( specs->m_5b8 ) );
	checksum->Update( &specs->m_5bc, sizeof( specs->m_5bc ) );
	checksum->Update( &specs->m_5c0, sizeof( specs->m_5c0 ) );
	checksum->Update( &specs->m_5c4, sizeof( specs->m_5c4 ) );
	checksum->Update( &specs->m_5c8, sizeof( specs->m_5c8 ) );
	checksum->Update( &specs->m_5cc, sizeof( specs->m_5cc ) );
	checksum->Update( &specs->m_5d0, sizeof( specs->m_5d0 ) );
	checksum->Update( &specs->m_5d4, sizeof( specs->m_5d4 ) );
	checksum->Update( &specs->m_5d8, sizeof( specs->m_5d8 ) );
	checksum->Update( &specs->m_5dc, sizeof( specs->m_5dc ) );
	checksum->Update( &specs->m_5e0, sizeof( specs->m_5e0 ) );
	checksum->Update( &specs->m_5e4, sizeof( specs->m_5e4 ) );
	checksum->Update( &specs->m_5e8, sizeof( specs->m_5e8 ) );
	checksum->Update( &specs->m_5ec, sizeof( specs->m_5ec ) );
	checksum->Update( &specs->m_5f0, sizeof( specs->m_5f0 ) );
	checksum->Update( &specs->m_5f4, sizeof( specs->m_5f4 ) );
	checksum->Update( &specs->m_5f8, sizeof( specs->m_5f8 ) );
	checksum->Update( &specs->m_5fc, sizeof( specs->m_5fc ) );
	checksum->Update( &specs->m_600, sizeof( specs->m_600 ) );
	checksum->Update( &specs->m_604, sizeof( specs->m_604 ) );
	checksum->Update( &specs->m_608, sizeof( specs->m_608 ) );
	checksum->Update( &specs->m_60c, sizeof( specs->m_60c ) );
	checksum->Update( &specs->m_610, sizeof( specs->m_610 ) );
	checksum->Update( &specs->m_614, sizeof( specs->m_614 ) );
	checksum->Update( &specs->m_618, sizeof( specs->m_618 ) );
	checksum->Update( &specs->m_61c, sizeof( specs->m_61c ) );
	checksum->Update( &specs->m_620, sizeof( specs->m_620 ) );
	checksum->Update( &specs->m_624, sizeof( specs->m_624 ) );
	checksum->Update( &specs->m_628, sizeof( specs->m_628 ) );
	checksum->Update( &specs->m_62c, sizeof( specs->m_62c ) );
	checksum->Update( &specs->m_650, sizeof( specs->m_650 ) );

	return ~checksum->m04;
}

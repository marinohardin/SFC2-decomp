// Unit:      unsorted/fn_00407D98.cpp

#include "unsorted/fn_00407d98_Object.h"
#include "unsorted/fn_004026ec_Dest.h"
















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

// Unit:      unsorted/fn_00407D98.cpp

// HYPOTHESIS: no evidence names either class; the return type is a 32-bit value.
class fn_00407e2a_Object
{
public:
	long fn_00407e2a( long value );
};

// HYPOTHESIS: sized only as far as the bytes need.
class fn_00407d98_Object
{
public:
	long fn_00407d98( fn_00407e2a_Object* object );

	char m_00[0x18];
	long m_18;
};

// HYPOTHESIS: no evidence names the class of the accessors from 0x00407db2 on, nor ties it to
// the classes above; sized only as far as the bytes need. The member's type is a 32-bit value.
class fn_00407db2_Object
{
public:
	void fn_00407dbf( long value );
	void fn_00407dcc( long value );
	void fn_00407dd9( long value );
	void fn_00407de6( long value );
	void fn_00407df3( long value );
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

// FUNCTION: STARFLEETOP 0x00407dbf
void fn_00407db2_Object::fn_00407dbf( long value )
{
	m_658 = value;
}

// FUNCTION: STARFLEETOP 0x00407dcc
void fn_00407db2_Object::fn_00407dcc( long value )
{
	m_65c = value;
}

// FUNCTION: STARFLEETOP 0x00407dd9
void fn_00407db2_Object::fn_00407dd9( long value )
{
	m_660 = value;
}

// FUNCTION: STARFLEETOP 0x00407de6
void fn_00407db2_Object::fn_00407de6( long value )
{
	m_664 = value;
}

// FUNCTION: STARFLEETOP 0x00407df3
void fn_00407db2_Object::fn_00407df3( long value )
{
	m_668 = value;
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

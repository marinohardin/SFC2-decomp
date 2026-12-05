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

// FUNCTION: STARFLEETOP 0x00407d98
long fn_00407d98_Object::fn_00407d98( fn_00407e2a_Object* object )
{
	if( object )
		return object->fn_00407e2a( m_18 );
	else
		return 0;
}

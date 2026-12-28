//	fn_00407d98_Object.h: the object whose member at +0x18 0x00407d98 hands on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00407d98_Object_h
#define fn_00407d98_Object_h 1

class fn_004021d1_Checksum;

// HYPOTHESIS: no evidence names either class; the return type is a 32-bit value.
class fn_00407e2a_Object
{
public:
	long fn_00407e2a( fn_004021d1_Checksum* checksum );
};

// HYPOTHESIS: sized only as far as the bytes need.
class fn_00407d98_Object
{
public:
	long fn_00407d98( fn_00407e2a_Object* object );

	char m_00[0x18];
	fn_004021d1_Checksum* m_18;
};

#endif // fn_00407d98_Object_h

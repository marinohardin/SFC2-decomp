//	fn_00407d98_Object.h: the object whose member at +0x18 0x00407d98 hands on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00407d98_Object_h
#define fn_00407d98_Object_h 1

class fn_004021d1_Checksum;

class tShipSpecs;

// HYPOTHESIS: no evidence names the class; sized only as far as the bytes need.
class fn_00407d98_Object
{
public:
	long fn_00407d98( tShipSpecs* object );

	char m_00[0x18];
	fn_004021d1_Checksum* m_18;
};

#endif // fn_00407d98_Object_h

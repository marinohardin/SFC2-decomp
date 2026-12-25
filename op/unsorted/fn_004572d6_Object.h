//	fn_004572d6_Object.h: the object tShipSystemsExt keeps at +0x964, 0x58 bytes.
// Evidence:  its constructor at 0x004572d6 and the calls from 0x0044a5a1 (original name and file
//            unknown)

#ifndef fn_004572d6_Object_h
#define fn_004572d6_Object_h 1

// HYPOTHESIS: the class of 0x004572d6 is not known (no vtable); it returns this, so it is
// written as a constructor. Member types follow the widths of its stores.
class fn_004572d6_Object
{
public:
	fn_004572d6_Object();
	// HYPOTHESIS: 0x0044a5a1 passes tShipSystemsExt's m94c, widened to an int.
	void fn_00457338(int param_1);
	// HYPOTHESIS: a member of this class, from the members it fills; its one argument is not read.
	void fn_00457d23(int param_1);
	// HYPOTHESIS: the parameter's meaning; 0x00448efd passes 2.
	void fn_00457fb4(int param_1);

	long field_0;		// HYPOTHESIS: 0x0044a5a1 stores what tShipSystemsExt::vfunction108 returns
	bool field_4;
	bool field_5;
	long field_8[5];
	long field_1c;
	bool field_20;
	bool field_21;
	bool field_22;
	bool field_23;
	bool field_24;
	bool field_25;
	long field_28;
	long field_2c;
	long field_30;
	char field_34[11];
	char field_3f[11];
	long field_4c;
	long field_50;
	long field_54;
};

#endif	// fn_004572d6_Object_h

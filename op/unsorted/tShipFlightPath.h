//	tShipFlightPath.h: tShipFlightPath and the element of its array.

#ifndef tShipFlightPath_h
#define tShipFlightPath_h 1

// HYPOTHESIS: the type of the 24 elements of 0x58 bytes at +0x38 of tShipFlightPath, copied one by
// one through 0x00526d57, taken to be its assignment; no class name is known for it. Member types
// follow the widths of the copies, the double from its x87 load and store, and the float at +0x14
// from its use in 0x005263a3.
class fn_00526d57_Element
{
public:
	fn_00526d57_Element& operator=(const fn_00526d57_Element& other);
	long field_0;
	long field_4;
	long field_8;
	short field_c;
	long field_10;
	float field_14;
	short field_18;
	short field_1a;
	long field_1c;
	long field_20;
	long field_24;
	long field_28;
	short field_2c;
	double field_30;
	long field_38;
	long field_3c;
	long field_40;
	long field_44;
	long field_48;
	long field_4c;
	long field_50;
};

// HYPOTHESIS: the member types and names; the virtual's name and signature are unknown. The
// original stores the vtable after the copies, as a compiler-generated copy constructor does, so
// this constructor was probably not written out.
class tShipFlightPath
{
public:
	// HYPOTHESIS: 0x00527aa4, which tRealitiveFlightPath's constructor calls first, with a float;
	// that class's own members start where this class ends.
	tShipFlightPath(float a);
	tShipFlightPath(const tShipFlightPath& other);
	virtual void vfunction1();
	long field_8;
	long field_c;
	long field_10;
	long field_14;
	long field_18;
	double field_20;
	long field_28;
	long field_2c;
	short field_30;
	long field_34;
	fn_00526d57_Element field_38[24];
};

#endif	// tShipFlightPath_h

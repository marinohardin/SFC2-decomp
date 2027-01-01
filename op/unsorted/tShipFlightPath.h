//	tShipFlightPath.h: tShipFlightPath and the element of its array.

#ifndef tShipFlightPath_h
#define tShipFlightPath_h 1

// HYPOTHESIS: the type of the 24 elements of 0x58 bytes at +0x38 of tShipFlightPath, copied one by
// one through 0x00526d57, taken to be its assignment; no class name is known for it. Member types
// follow the widths of the copies, the double from its x87 load and store, and the float at +0x14
// from its use in 0x005263a3. The other floats follow the x87 stores in 0x00527908 and 0x00527972.
class fn_00526d57_Element
{
public:
	// HYPOTHESIS: 0x00527908 returns this, so it is probably the constructor; a declared
	// constructor changes 0x00526cdc, so it is claimed as a member.
	fn_00526d57_Element* fn_00527908();
	fn_00526d57_Element& operator=(const fn_00526d57_Element& other);
#ifdef SHIP_FLIGHT_PATH_IMPLICIT_COPY
	// MATCH-ONLY: an inline copy constructor that calls 0x00526d57, so the compiler makes
	// 0x00526cdc itself; only the unit that claims it asks for this.
	fn_00526d57_Element(const fn_00526d57_Element& other) { *this = other; }
#endif
	float field_0;
	float field_4;
	float field_8;
	short field_c;
	float field_10;
	float field_14;
	short field_18;
	short field_1a;
	long field_1c;
	long field_20;
	long field_24;
	long field_28;
	short field_2c;
	double field_30;
	float field_38;
	float field_3c;
	float field_40;
	float field_44;
	float field_48;
	float field_4c;
	float field_50;
};

#ifdef SHIP_FLIGHT_PATH_ELEMENT_CONSTRUCTOR
// MATCH-ONLY: the element with 0x00527908 as its constructor, for the two constructors of
// tShipFlightPath, which build the array before they store the vtable. Only their unit asks for
// it, because a declared constructor changes 0x00526cdc.
class fn_00527908_Element : public fn_00526d57_Element
{
public:
	fn_00527908_Element() { fn_00527908(); }
};
#else
typedef fn_00526d57_Element fn_00527908_Element;
#endif

// HYPOTHESIS: the member types and names; the virtual's name and signature are unknown. The
// original stores the vtable after the copies, as a compiler-generated copy constructor does, so
// this constructor was probably not written out.
class tShipFlightPath
{
public:
	// HYPOTHESIS: 0x00527aa4, which tRealitiveFlightPath's constructor calls first, with a float;
	// that class's own members start where this class ends.
	tShipFlightPath(float a);
	// HYPOTHESIS: 0x00527a43, which 0x00526214 calls first with the three dwords at +0x10 of a path
	// and a float.
	tShipFlightPath(long a, long b, long c, float d);
	// HYPOTHESIS: 0x00527ba5; the element is found by index, and both results are optional.
	void fn_00527ba5(char index, float* start, float* end);
#ifndef SHIP_FLIGHT_PATH_IMPLICIT_COPY
	tShipFlightPath(const tShipFlightPath& other);
#endif
	virtual bool vfunction1(class tView3D* view);
	// HYPOTHESIS: slot 1; 0x00528b17 and 0x00528ddb call it on each path they return.
	virtual void vfunction2();
	// HYPOTHESIS: 0x00528698 is a member because it draws the elements of the path in ecx.
	void fn_00528698(class tView3D* view);
	// HYPOTHESIS: members because 0x00527c91 calls both with its this; the signatures follow that.
	void fn_00527ccd(class tObject_00423a6a_entity* entity);
	void fn_00528032();
	// HYPOTHESIS: a member because 0x00528032 calls it with its this and the address of a leg.
	void fn_005283f8(fn_00526d57_Element* leg);
	float field_8;
	float field_c;
	long field_10;
	long field_14;
	long field_18;
	double field_20;
	long field_28;
	long field_2c;
	short field_30;
	long field_34;
	fn_00527908_Element field_38[24];
};

#endif	// tShipFlightPath_h

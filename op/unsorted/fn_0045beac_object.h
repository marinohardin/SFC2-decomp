//	fn_0045beac_object.h
//
#if !defined( fn_0045beac_object_h )
#define fn_0045beac_object_h

// HYPOTHESIS: the member at +0x10 of the class below. It is assigned by 0x0045c707, taken to be
// its assignment operator; its class is not identified.
class fn_0045c707_object
{
public:
	void fn_0045c707( const fn_0045c707_object& other );
};

// HYPOTHESIS: the class whose assignment is 0x0045beac; no name is known. +0x00 is not assigned,
// so it is likely a vtable pointer.
class fn_0045beac_object
{
public:
	fn_0045beac_object& operator=( const fn_0045beac_object& other );

	long fField00;
	long fField04;
	bool fField08;
	long fField0c;
	fn_0045c707_object fField10;
};

#endif

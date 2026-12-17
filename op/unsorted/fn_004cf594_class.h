//	fn_004cf594_class.h: the object fn_005e488e returns, as tMetaMapControl sees it; shared with the unit of 0x004c2288.

#if !defined( fn_004cf594_class_h )
#define fn_004cf594_class_h

// HYPOTHESIS: the object fn_005e488e returns; 0x005e326c hands it the map view state.
class fn_004cf594_class
{
public:
	void fn_004cf594( int param_1 );
	void fn_004c2288();

	char pad_00[ 0x18 ];
	// HYPOTHESIS: the view state 0x005e4426 passes on to fn_005e4315.
	int field_18;
};

#endif // fn_004cf594_class_h

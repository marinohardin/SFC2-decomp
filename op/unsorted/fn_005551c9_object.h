//	fn_005551c9_object.h: the object the getters of unsorted/fn_00555000.cpp read.

#if !defined( fn_005551c9_object_h )
#define fn_005551c9_object_h

// HYPOTHESIS: the object has two 32-bit fields and a byte at these offsets.
class fn_005551c9_object {
public:
	char field_000[0x178];
	int field_178;
	int field_17c;
	char field_180;
	int fn_005551c9();
	int fn_005551d0();
	char fn_005551d7();
};

#endif

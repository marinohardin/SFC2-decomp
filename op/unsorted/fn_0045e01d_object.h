//	fn_0045e01d_object.h: the block queue whose map 0x0045e01d grows.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0045e01d_object_h
#define fn_0045e01d_object_h 1

// HYPOTHESIS: the 4-byte element held in blocks of 1024; its type is not known.
struct fn_0045e01d_value;

// HYPOTHESIS: a queue laid out like the one whose map 0x005f7dea grows; the owner is not known.
class fn_0045e01d_object
{
public:
	void fn_0045e01d( unsigned int count ); // HYPOTHESIS: grows the block map
	// HYPOTHESIS: reports a length error (the analysis names it for length_error)
	void fn_0045e12d();

	char field_00[0x04];
	fn_0045e01d_value** field_04; // HYPOTHESIS: the map of blocks
	unsigned int field_08; // HYPOTHESIS: the map size
	unsigned int field_0c; // HYPOTHESIS: the index of the first value
};

#endif

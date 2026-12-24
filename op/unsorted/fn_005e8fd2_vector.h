//	fn_005e8fd2_vector.h: the vector whose checked element access is 0x005e8fd2.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005e8fd2_vector_h
#define fn_005e8fd2_vector_h 1

// HYPOTHESIS: bounds-checked element access of a vector of 100-byte elements (first at +4,
// last at +8); the call is the library's throw helper.
class fn_005e8fd2_vector
{
public:
	void fn_005e9627();
	void* field_0;
	char* first;
	char* last;
	void* fn_005e8fd2( unsigned int pos );
};

#endif	// fn_005e8fd2_vector_h

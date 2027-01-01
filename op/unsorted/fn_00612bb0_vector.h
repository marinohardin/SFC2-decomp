//	fn_00612bb0_vector.h: the vector helper at 0x00612bb0.

#ifndef fn_00612bb0_vector_h
#define fn_00612bb0_vector_h 1

class fn_0060f640_str;

// HYPOTHESIS: the library vector's _Destroy for the string class at 0x0060f640; the element type
// is read from its size and its virtual destructor.
struct fn_00612bb0_vector
{
	void fn_00612bb0( fn_0060f640_str* first, fn_0060f640_str* last );
};

#endif	// fn_00612bb0_vector_h

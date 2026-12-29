//	fn_0057f820_vector.h: the vector whose swap is 0x0057f820.
// Evidence:  calls; the function is in unsorted/fn_0057F000.cpp

#if !defined( fn_0057f820_vector_h )
#define fn_0057f820_vector_h

// HYPOTHESIS: swaps the three pointers of two vectors (std::vector's swap); the element type and
// the class are not known.
class fn_0057f820_vector
{
public:
	void fn_0057f820( fn_0057f820_vector& other );

	char	m00[0x4];
	char*	m04_first;
	char*	m08_last;
	char*	m0c_end;
};

#endif

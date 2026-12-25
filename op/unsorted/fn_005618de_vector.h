//	fn_005618de_vector.h: shared by unsorted/fn_00561735.cpp, which claims its function, and
//	unsorted/fn_00589D9C.cpp.

#if !defined( fn_005618de_vector_h )
#define fn_005618de_vector_h

// HYPOTHESIS: the library's single-element vector insert for a 16-byte element; the classes and
// the element are not known. 0x0042b50c is the counted insert.
struct fn_005618de_elem
{
	char	f_00[0x10];
};

class fn_005618de_vector
{
public:
	fn_005618de_elem *fn_005618de( fn_005618de_elem *aWhere, const fn_005618de_elem &aValue );
	void fn_0042b50c( fn_005618de_elem *aWhere, unsigned int aCount, const fn_005618de_elem &aValue );
	fn_005618de_elem *begin() { return f_04; }
	// The library vector's end and push_back, which 0x00589d9c expands in place.
	fn_005618de_elem *end() { return f_08; }
	void push_back( const fn_005618de_elem &aValue ) { fn_005618de( end(), aValue ); }

	char				f_00[4];
	fn_005618de_elem	*f_04;
	fn_005618de_elem	*f_08;
};

#endif

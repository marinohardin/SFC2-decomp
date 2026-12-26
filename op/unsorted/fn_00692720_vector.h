//	fn_00692720_vector.h: the copy and fill of a vector of 8-byte elements (0x00692720, 0x00692760).

#ifndef fn_00692720_vector_h
#define fn_00692720_vector_h 1

// HYPOTHESIS: the library vector's _Ucopy and _Ufill for an 8-byte element of two words; the
// element type and the owning class are not known.
struct fn_00692720_vector
{
	struct entry
	{
		int	f_00;
		int	f_04;
	};

	entry *fn_00692720( const entry *first, const entry *last, entry *dest );
	void fn_00692760( entry *dest, unsigned int count, const entry &value );
};

#endif	// fn_00692720_vector_h

//	Integer.h: CryptoPP::Integer, as far as its callers show it.
// Evidence:  library (0x0060f790 is its assignment)

#ifndef CryptoPP_Integer_h
#define CryptoPP_Integer_h 1

namespace CryptoPP { class Integer
{
public:
	Integer &operator=( const Integer &t );
#ifdef CryptoPP_Integer_DESTRUCTOR
	~Integer() { fn_00611ea0(); }	// MATCH-ONLY: so that ~vector calls 0x00611ea0
	void fn_00611ea0();	// HYPOTHESIS: the destructor's body, which frees the digits
#elif defined( CryptoPP_Integer_DESTRUCTOR_BODY )
	void fn_00611ea0();	// HYPOTHESIS: the destructor's body, which frees the digits
#endif

	// 0x00616d30 copies a struct that holds one on a 4-byte boundary after a char.
	long	pad00[3];
};
}

#endif	// CryptoPP_Integer_h

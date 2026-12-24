//	Integer.h: CryptoPP::Integer, as far as its callers show it.
// Evidence:  library (0x0060f790 is its assignment)

#ifndef CryptoPP_Integer_h
#define CryptoPP_Integer_h 1

namespace CryptoPP { class Integer
{
public:
	Integer &operator=( const Integer &t );

	char	pad00[0xc];
};
}

#endif	// CryptoPP_Integer_h

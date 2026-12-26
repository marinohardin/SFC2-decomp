//	CryptoPP__GF2NP.h: CryptoPP::GF2NP, a class of the public Crypto++ library.
// Evidence:  symbol (the name of 0x005610f5, by a library match)

#ifndef CryptoPP__GF2NP_h
#define CryptoPP__GF2NP_h 1

namespace CryptoPP { class PolynomialMod2; }

// HYPOTHESIS: the function at 0x005610f5 that the predicate of 0x00561192 calls on itself is named
// after a library function it is folded with; only as much of that class is declared as the call needs.
namespace CryptoPP { class GF2NP
{
public:
	virtual bool IsUnit( const CryptoPP::PolynomialMod2& a ) const;
};
}

#endif	// CryptoPP__GF2NP_h

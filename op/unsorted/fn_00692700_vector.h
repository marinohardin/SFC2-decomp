//	fn_00692700_vector.h: the size() (0x00692700) the original shares between vectors of 8-byte
//	elements, known by the name of the vector of CryptoPP::PolynomialMod2.

#ifndef fn_00692700_vector_h
#define fn_00692700_vector_h 1

#include <vector>

// MATCH-ONLY: declared only, so that the call names the folded copy (0x00692700) as the symbol
// table does.
namespace CryptoPP { class PolynomialMod2; }
namespace std
{
template<> class vector< CryptoPP::PolynomialMod2 >
{
public:
	unsigned int	size() const;
protected:
	// HYPOTHESIS: the members size() reads; double stands for any 8-byte element.
	allocator< double >	_Alloc;
	double	*_First, *_Last, *_End;
};
}

#endif	// fn_00692700_vector_h

//	tMapTerrain_vector.h: the library's vector of tMapTerrain, by whose name the symbol table has
//	functions that the vectors of 0xc-byte elements share.

#ifndef tMapTerrain_vector_h
#define tMapTerrain_vector_h 1

#include <vector>

class tMapTerrain;

// MATCH-ONLY: declared only, so that no unit emits a copy of the members.
namespace std
{
template<> class vector< tMapTerrain, allocator< tMapTerrain > >
{
public:
	unsigned int	size() const;

protected:
	void	_Ufill( tMapTerrain* _F, unsigned int _N, const tMapTerrain& _X );
};
}

#endif // tMapTerrain_vector_h

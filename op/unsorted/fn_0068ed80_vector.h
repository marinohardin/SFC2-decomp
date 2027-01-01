//	fn_0068ed80_vector.h: the vector of language tags whose capacity() (0x0068ed80) and helpers the
//	original shares.

#ifndef fn_0068ed80_vector_h
#define fn_0068ed80_vector_h 1

#include <vector>
#include "Common/SmartPtr.h"

class tLanguageTag;

// MATCH-ONLY: a whole-class specialization that only declares, so that VC6 calls the shared copies.
namespace std
{
template<> class vector< tSmartPtr< tLanguageTag > >
{
public:
	unsigned int capacity() const;
protected:
	// The helpers 0x00720d50 calls (0x007212e0, 0x00721310, 0x00721350).
	void _Destroy( tSmartPtr< tLanguageTag >* _F, tSmartPtr< tLanguageTag >* _L );
	tSmartPtr< tLanguageTag >* _Ucopy( const tSmartPtr< tLanguageTag >* _F, const tSmartPtr< tLanguageTag >* _L, tSmartPtr< tLanguageTag >* _P );
	void _Ufill( tSmartPtr< tLanguageTag >* _F, unsigned int _N, const tSmartPtr< tLanguageTag >& _X );
	allocator< tSmartPtr< tLanguageTag > > _Alloc;
	tSmartPtr< tLanguageTag > *_First, *_Last, *_End;
};
}

#endif	// fn_0068ed80_vector_h

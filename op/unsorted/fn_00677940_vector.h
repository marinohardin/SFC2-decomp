//	fn_00677940_vector.h: the library vector members that the sprite controls' assignments call by
//	their folded copies (0x006863b0, 0x00686c60).

#ifndef fn_00677940_vector_h
#define fn_00677940_vector_h 1

#include <vector>
#include "Common/SmartPtr.h"

class tCoopThread;
class tLanguageTag;

// MATCH-ONLY: whole-class specializations that only declare, so that VC6 calls the copies the
// original shares and emits none of its own: the assignment (0x004cab61), capacity() (0x0068ed80),
// size() (0x00677940), _Destroy (0x006dfe40) and _Ucopy (0x0068eda0).
namespace std
{
// MATCH-ONLY: a unit that has instantiated vector<void*> already sets FN_00677940_NO_VOID_VECTOR.
#ifndef FN_00677940_NO_VOID_VECTOR
template<> class vector< void* >
{
public:
	vector& operator=( const vector& _X );
protected:
	allocator< void* > _Alloc;
	void **_First, **_Last, **_End;
};
#endif
template<> class vector< tSmartPtr< tLanguageTag > >
{
public:
	unsigned int capacity() const;
protected:
	// The helpers 0x00720d50 calls (0x007212e0, 0x00721310, 0x00721350).
	void _Destroy( tSmartPtr< tLanguageTag >* _F, tSmartPtr< tLanguageTag >* _L );
	tSmartPtr< tLanguageTag >* _Ucopy( const tSmartPtr< tLanguageTag >* _F, const tSmartPtr< tLanguageTag >* _L, tSmartPtr< tLanguageTag >* _P );
	void _Ufill( tSmartPtr< tLanguageTag >* _F, unsigned int _N, const tSmartPtr< tLanguageTag >& _X );
};
template<> class vector< tCoopThread* >
{
public:
	unsigned int size() const;
protected:
	void _Destroy( tCoopThread** _F, tCoopThread** _L );
	tCoopThread** _Ucopy( tCoopThread* const* _F, tCoopThread* const* _L, tCoopThread** _P );
	allocator< tCoopThread* > _Alloc;
	tCoopThread **_First, **_Last, **_End;
};
}
typedef std::vector< tCoopThread* > fn_00677940_vector;
typedef std::vector< tSmartPtr< tLanguageTag > > fn_0068ed80_vector;

#endif	// fn_00677940_vector_h

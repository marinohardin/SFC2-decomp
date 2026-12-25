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
// size() (0x00677940), _Destroy (0x006dfe40), _Ucopy (0x0068eda0) and copy (0x00687860).
namespace std
{
template<> class vector< void* >
{
public:
	vector& operator=( const vector& _X );
protected:
	allocator< void* > _Alloc;
	void **_First, **_Last, **_End;
};
template<> class vector< tSmartPtr< tLanguageTag > >
{
public:
	unsigned int capacity() const;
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
unsigned long* copy( unsigned long* _F, unsigned long* _L, unsigned long* _X );
}
typedef std::vector< tCoopThread* > fn_00677940_vector;
typedef std::vector< tSmartPtr< tLanguageTag > > fn_0068ed80_vector;

#endif	// fn_00677940_vector_h

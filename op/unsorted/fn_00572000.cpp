// Unit:      unsorted/fn_00572000.cpp
// Functions: 0x005720aa to 0x00572b30, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

#include "unsorted/tMetaMapDesc.h"
#include "unsorted/fn_0054cec5_owner.h"

// The element's construction is claimed below, at 0x00572992.
void fn_00572992(tMetaMapDesc* _P, const tMetaMapDesc& _V);

// HYPOTHESIS: an STL vector (an allocator byte, then first, last and end).
struct fn_005720aa_vector
{
	char m00;
	tMetaMapDesc *_First;
	tMetaMapDesc *_Last;
	tMetaMapDesc *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	void _Destroy(tMetaMapDesc *_F, tMetaMapDesc *_L)
		{for (; _F != _L; ++_F)
			_F->~tMetaMapDesc(); }
	tMetaMapDesc *_Ucopy(const tMetaMapDesc *_F, const tMetaMapDesc *_L, tMetaMapDesc *_P)
		{for (; _F != _L; ++_P, ++_F)
			fn_00572992(_P, *_F);
		return (_P); }
	void _Ufill(tMetaMapDesc *_F, unsigned int _N, const tMetaMapDesc &_X)
		{for (; 0 < _N; --_N, ++_F)
			fn_00572992(_F, _X); }
	// HYPOTHESIS: the library's allocate, fill and copy_backward, inlined.
	tMetaMapDesc *_Allocate(int _N, tMetaMapDesc *)
		{if (_N < 0)
			_N = 0;
		return ((tMetaMapDesc *)operator new((unsigned int)_N * sizeof (tMetaMapDesc))); }
	void _Fill(tMetaMapDesc *_F, tMetaMapDesc *_L, const tMetaMapDesc &_X)
		{for (; _F != _L; ++_F)
			((fn_0054cec5_owner*)_F)->fn_0054cec5(*(const fn_0054cec5_owner*)&_X); }
	tMetaMapDesc *_Copy_backward(tMetaMapDesc *_F, tMetaMapDesc *_L, tMetaMapDesc *_X)
		{while (_F != _L)
			((fn_0054cec5_owner*)(--_X))->fn_0054cec5(*(const fn_0054cec5_owner*)&*--_L);
		return (_X); }
	void fn_005720aa(tMetaMapDesc *_P, unsigned int _M, const tMetaMapDesc &_X);
};

// HYPOTHESIS: the STL vector's insert(_P, _M, _X). The caller 0x00571aab leaves the vector in ecx.
// FUNCTION: STARFLEETOP 0x005720aa
void fn_005720aa_vector::fn_005720aa(tMetaMapDesc *_P, unsigned int _M, const tMetaMapDesc &_X)
{
	if ((unsigned int)(_End - _Last) < _M)
		{unsigned int _N = size() + (_M < size() ? size() : _M);
		tMetaMapDesc *_S = _Allocate(_N, (tMetaMapDesc *)0);
		tMetaMapDesc *_Q = _Ucopy(_First, _P, _S);
		_Ufill(_Q, _M, _X);
		_Ucopy(_P, _Last, _Q + _M);
		_Destroy(_First, _Last);
		operator delete(_First);
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S; }
	else if ((unsigned int)(_Last - _P) < _M)
		{_Ucopy(_P, _Last, _P + _M);
		_Ufill(_Last, _M - (_Last - _P), _X);
		_Fill(_P, _Last, _X);
		_Last += _M; }
	else if (0 < _M)
		{_Ucopy(_Last - _M, _Last, _Last);
		_Copy_backward(_P, _Last - _M, _Last);
		_Fill(_P, _P + _M, _X);
		_Last += _M; }
}

#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/tPoliticalTensionMatrix.h"

// The element's construction is claimed below, at 0x005729bf.
void fn_005729bf(tPoliticalTensionMatrix* _P, const tPoliticalTensionMatrix& _V);

// HYPOTHESIS: the STL vector of tPoliticalTensionMatrix (an allocator byte, then first, last and
// end), with the library's helpers inlined, as fn_005720aa_vector above.
struct fn_005722e0_vector
{
	char m00;
	tPoliticalTensionMatrix *_First;
	tPoliticalTensionMatrix *_Last;
	tPoliticalTensionMatrix *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	void _Destroy(tPoliticalTensionMatrix *_F, tPoliticalTensionMatrix *_L)
		{for (; _F != _L; ++_F)
			_F->~tPoliticalTensionMatrix(); }
	tPoliticalTensionMatrix *_Ucopy(const tPoliticalTensionMatrix *_F, const tPoliticalTensionMatrix *_L, tPoliticalTensionMatrix *_P)
		{for (; _F != _L; ++_P, ++_F)
			fn_005729bf(_P, *_F);
		return (_P); }
	void _Ufill(tPoliticalTensionMatrix *_F, unsigned int _N, const tPoliticalTensionMatrix &_X)
		{for (; 0 < _N; --_N, ++_F)
			fn_005729bf(_F, _X); }
	tPoliticalTensionMatrix *_Allocate(int _N, tPoliticalTensionMatrix *)
		{if (_N < 0)
			_N = 0;
		return ((tPoliticalTensionMatrix *)operator new((unsigned int)_N * sizeof (tPoliticalTensionMatrix))); }
	// HYPOTHESIS: 0x0054e4dc is the matrix's assignment; its declaration takes the source's address.
	void _Fill(tPoliticalTensionMatrix *_F, tPoliticalTensionMatrix *_L, const tPoliticalTensionMatrix &_X)
		{for (; _F != _L; ++_F)
			_F->fn_0054e4dc((unsigned long)&_X); }
	tPoliticalTensionMatrix *_Copy_backward(tPoliticalTensionMatrix *_F, tPoliticalTensionMatrix *_L, tPoliticalTensionMatrix *_X)
		{while (_F != _L)
			(--_X)->fn_0054e4dc((unsigned long)&*--_L);
		return (_X); }
};

// HYPOTHESIS: the STL vector's insert(_P, _M, _X), a member of the class its caller 0x00571abc uses;
// arg is the address of the value, an int as in 0x00571abc, which passes its own on.
// MATCH-ONLY: the casts name the vector above, which has the element type and helpers.
// FUNCTION: STARFLEETOP 0x005722e0
void fn_00571a58_owner::fn_005722e0(fn_00571a58_inner* pos, unsigned int m, int arg)
{
	fn_005722e0_vector *v = (fn_005722e0_vector *)this;
	tPoliticalTensionMatrix *p = (tPoliticalTensionMatrix *)pos;
	const tPoliticalTensionMatrix &x = *(const tPoliticalTensionMatrix *)arg;
	if ((unsigned int)(v->_End - v->_Last) < m)
	{
		unsigned int n = v->size() + (m < v->size() ? v->size() : m);
		tPoliticalTensionMatrix *s = v->_Allocate(n, (tPoliticalTensionMatrix *)0);
		tPoliticalTensionMatrix *q = v->_Ucopy(v->_First, p, s);
		v->_Ufill(q, m, x);
		v->_Ucopy(p, v->_Last, q + m);
		v->_Destroy(v->_First, v->_Last);
		operator delete(v->_First);
		v->_End = s + n;
		v->_Last = s + v->size() + m;
		v->_First = s;
	}
	else if ((unsigned int)(v->_Last - p) < m)
	{
		v->_Ucopy(p, v->_Last, p + m);
		v->_Ufill(v->_Last, m - (v->_Last - p), x);
		v->_Fill(p, v->_Last, x);
		v->_Last += m;
	}
	else if (0 < m)
	{
		v->_Ucopy(v->_Last - m, v->_Last, v->_Last);
		v->_Copy_backward(p, v->_Last - m, v->_Last);
		v->_Fill(p, p + m, x);
		v->_Last += m;
	}
}

#include <memory>
#include "unsorted/tNewsStory.h"

// The element's construction is claimed in unsorted/fn_0055CA3E.cpp (0x0055cbc6).
namespace std
{
template<> void _Construct( tNewsStory* _P, const tNewsStory& _V );
}

// HYPOTHESIS: the STL vector of tNewsStory (an allocator byte, then first, last and end), with the
// library's helpers inlined, as fn_005722e0_vector above.
struct fn_0057253a_vector
{
	char m00;
	tNewsStory *_First;
	tNewsStory *_Last;
	tNewsStory *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	void _Destroy(tNewsStory *_F, tNewsStory *_L)
		{for (; _F != _L; ++_F)
			_F->~tNewsStory(); }
	tNewsStory *_Ucopy(const tNewsStory *_F, const tNewsStory *_L, tNewsStory *_P)
		{for (; _F != _L; ++_P, ++_F)
			std::_Construct(_P, *_F);
		return (_P); }
	void _Ufill(tNewsStory *_F, unsigned int _N, const tNewsStory &_X)
		{for (; 0 < _N; --_N, ++_F)
			std::_Construct(_F, _X); }
	tNewsStory *_Allocate(int _N, tNewsStory *)
		{if (_N < 0)
			_N = 0;
		return ((tNewsStory *)operator new((unsigned int)_N * sizeof (tNewsStory))); }
	void _Fill(tNewsStory *_F, tNewsStory *_L, const tNewsStory &_X)
		{for (; _F != _L; ++_F)
			*_F = _X; }
	tNewsStory *_Copy_backward(tNewsStory *_F, tNewsStory *_L, tNewsStory *_X)
		{while (_F != _L)
			*--_X = *--_L;
		return (_X); }
};

// HYPOTHESIS: the STL vector's insert(_P, _M, _X), a member of the class its caller 0x00571acd uses;
// arg is the address of the value, an int as in 0x00571acd, which passes its own on.
// MATCH-ONLY: the casts name the vector above, which has the element type and helpers.
// FUNCTION: STARFLEETOP 0x0057253a
void fn_00571a58_owner::fn_0057253a(fn_00571a58_inner* pos, unsigned int m, int arg)
{
	fn_0057253a_vector *v = (fn_0057253a_vector *)this;
	tNewsStory *p = (tNewsStory *)pos;
	const tNewsStory &x = *(const tNewsStory *)arg;
	if ((unsigned int)(v->_End - v->_Last) < m)
	{
		unsigned int n = v->size() + (m < v->size() ? v->size() : m);
		tNewsStory *s = v->_Allocate(n, (tNewsStory *)0);
		tNewsStory *q = v->_Ucopy(v->_First, p, s);
		v->_Ufill(q, m, x);
		v->_Ucopy(p, v->_Last, q + m);
		v->_Destroy(v->_First, v->_Last);
		operator delete(v->_First);
		v->_End = s + n;
		v->_Last = s + v->size() + m;
		v->_First = s;
	}
	else if ((unsigned int)(v->_Last - p) < m)
	{
		v->_Ucopy(p, v->_Last, p + m);
		v->_Ufill(v->_Last, m - (v->_Last - p), x);
		v->_Fill(p, v->_Last, x);
		v->_Last += m;
	}
	else if (0 < m)
	{
		v->_Ucopy(v->_Last - m, v->_Last, v->_Last);
		v->_Copy_backward(p, v->_Last - m, v->_Last);
		v->_Fill(p, p + m, x);
		v->_Last += m;
	}
}

// HYPOTHESIS: the tree _Insert of 0x005fb867, for an int key; 0x005728e6 copies the value.
struct fn_005727a2_key
{
	int m_0x00;
};

struct fn_005727a2_node
{
	fn_005727a2_node* m_0x00;
	fn_005727a2_node* m_0x04;
	fn_005727a2_node* m_0x08;
	fn_005727a2_key m_0x0c;
	char m_0x10[0x10];
	bool m_0x20;
	bool m_0x21;
};

struct fn_005727a2_iterator
{
	fn_005727a2_iterator() {}
	fn_005727a2_iterator(fn_005727a2_node* p) : m_0x00(p) {}
	fn_005727a2_node* m_0x00;
};

class fn_005727a2_map
{
public:
	fn_005727a2_iterator fn_005727a2(fn_005727a2_node* x, fn_005727a2_node* y, fn_005727a2_key* value);
	char m_0x00[4];
	fn_005727a2_node* m_0x04;
	fn_005727a2_node* m_0x08;
	bool m_0x0c;
	int m_0x10;
	void fn_00556fd0(fn_005727a2_node* x);
	void fn_00558526(fn_005727a2_node* x);
};

void fn_005728e6(fn_005727a2_key* dest, fn_005727a2_key* src);

// FUNCTION: STARFLEETOP 0x005727a2
fn_005727a2_iterator fn_005727a2_map::fn_005727a2(fn_005727a2_node* x, fn_005727a2_node* y, fn_005727a2_key* value)
{
	fn_005727a2_node* z = new fn_005727a2_node;
	z->m_0x20 = false;
	z->m_0x21 = false;
	z->m_0x04 = y;
	z->m_0x00 = m_0x08;
	z->m_0x08 = m_0x08;
	fn_005728e6(&z->m_0x0c, value);
	++m_0x10;
	if (y == m_0x04 || x != m_0x08 || value->m_0x00 < y->m_0x0c.m_0x00)
	{
		y->m_0x00 = z;
		if (y == m_0x04)
		{
			m_0x04->m_0x04 = z;
			m_0x04->m_0x08 = z;
		}
		else if (y == m_0x04->m_0x00)
			m_0x04->m_0x00 = z;
	}
	else
	{
		y->m_0x08 = z;
		if (y == m_0x04->m_0x08)
			m_0x04->m_0x08 = z;
	}
	for (x = z; x != m_0x04->m_0x04 && !x->m_0x04->m_0x20; )
	{
		if (x->m_0x04 == x->m_0x04->m_0x04->m_0x00)
		{
			y = x->m_0x04->m_0x04->m_0x08;
			if (!y->m_0x20)
			{
				x->m_0x04->m_0x20 = true;
				y->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				x = x->m_0x04->m_0x04;
			}
			else
			{
				if (x == x->m_0x04->m_0x08)
				{
					x = x->m_0x04;
					fn_00556fd0(x);
				}
				x->m_0x04->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				fn_00558526(x->m_0x04->m_0x04);
			}
		}
		else
		{
			y = x->m_0x04->m_0x04->m_0x00;
			if (!y->m_0x20)
			{
				x->m_0x04->m_0x20 = true;
				y->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				x = x->m_0x04->m_0x04;
			}
			else
			{
				if (x == x->m_0x04->m_0x00)
				{
					x = x->m_0x04;
					fn_00558526(x);
				}
				x->m_0x04->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				fn_00556fd0(x->m_0x04->m_0x04);
			}
		}
	}
	m_0x04->m_0x04->m_0x20 = true;
	return fn_005727a2_iterator(z);
}

#include <new>

#include "unsorted/tPreparedMissions.h"
#include "unsorted/tMetaMapDesc.h"
#include "unsorted/tPoliticalTensionMatrix.h"

// HYPOTHESIS: the element of the vector at 0x00571e33 (unsorted/fn_00571000.cpp).
class fn_00571e33_elem;

#include "unsorted/fn_00571b81_vector.h"

// HYPOTHESIS: the value the tree at 0x005727a2 holds: the int key, then that vector.
struct fn_005728e6_value
{
	int m_0x00;
	fn_00571b81_vector m_0x04;
};

// HYPOTHESIS: the library's construct helper held out of line for this value, as 0x005a2162.
// FUNCTION: STARFLEETOP 0x005728e6
void fn_005728e6(fn_005727a2_key* dest, fn_005727a2_key* src)
{
	new ((void*)dest) fn_005728e6_value(*(const fn_005728e6_value*)src);
}

#include "unsorted/tTurn.h"

class fn_00571a58_inner;

// HYPOTHESIS: the library allocator's construct() instantiation for tTurn (the vftables stored are
// tTurn's), with its implicit copy constructor expanded.
// MATCH-ONLY: the callers name the element fn_00571a58_inner.
// FUNCTION: STARFLEETOP 0x0057291e
void fn_0057291e(fn_00571a58_inner* _P, const fn_00571a58_inner& _V)
{
	new ((void*)_P) tTurn((const tTurn&)_V);
}

// HYPOTHESIS: the library allocator's construct() instantiation for the 0x98-byte element.
// MATCH-ONLY: the callers name the element fn_00571e33_elem; the constructor called is tPreparedMissions'.
// FUNCTION: STARFLEETOP 0x00572965
void fn_00572965(fn_00571e33_elem* _P, const fn_00571e33_elem& _V)
{
	new ((void*)_P) tPreparedMissions((const tPreparedMissions&)_V);
}

// HYPOTHESIS: the library allocator's construct() instantiation for tMetaMapDesc.
// FUNCTION: STARFLEETOP 0x00572992
void fn_00572992(tMetaMapDesc* _P, const tMetaMapDesc& _V)
{
	new ((void*)_P) tMetaMapDesc(_V);
}

// HYPOTHESIS: the library allocator's construct() instantiation for tPoliticalTensionMatrix.
// FUNCTION: STARFLEETOP 0x005729bf
void fn_005729bf(tPoliticalTensionMatrix* _P, const tPoliticalTensionMatrix& _V)
{
	new ((void*)_P) tPoliticalTensionMatrix(_V);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00572a3d
void fn_00572a3d()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00572a49
void fn_00572a49()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00572a55
void fn_00572a55()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00572a61
void fn_00572a61()
{
	atexit(fn_004bd431);
}

// The matrix's implicit copy constructor, which the construct() at 0x005729bf makes the compiler emit.
// FUNCTION: STARFLEETOP 0x00572a6d ??0tPoliticalTensionMatrix@@QAE@ABV0@@Z

#include <vector>

// HYPOTHESIS: a 0x20-byte element of the vector copied below; its real type is not known.
struct fn_00572ac3_elem
{
	char	pad00[0x20];
};

// HYPOTHESIS: the out-of-line element copy construction 0x0053c357 (the library's _Construct).
void fn_0053c357( fn_00572ac3_elem* dst, const fn_00572ac3_elem& src );

// MATCH-ONLY: the library's copy constructor of std::vector< fn_00572ac3_elem > (0x20-byte
// elements), written out as the instance's explicit specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x00572ac3
template<>
std::vector< fn_00572ac3_elem >::vector( const std::vector< fn_00572ac3_elem >& x )
	: allocator( x.allocator )
{
	_First = allocator.allocate( x.size(), (void*)0 );
	fn_00572ac3_elem* last = x._Last;
	fn_00572ac3_elem* src = x._First;
	fn_00572ac3_elem* dst = _First;
	for( ; src != last; ++dst, ++src )
		fn_0053c357( dst, *src );
	_Last = dst;
	_End = dst;
}

// MATCH-ONLY: never called; it makes the compiler emit the copy constructor above out of line.
std::vector< fn_00572ac3_elem > fn_00572ac3_use( const std::vector< fn_00572ac3_elem >& x )
{
	return x;
}

#include "unsorted/nAsyncDatabaseProcedure__tAddNotifier.h"
#include "Common/MemberCallback.h"

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

namespace nAsyncDatabaseProcedure
{

// FUNCTION: STARFLEETOP 0x00572b30
tAddNotifier::tAddNotifier( tAsyncDatabase* pDB ) : tAsyncDatabaseProcedure( pDB )
{
	fn_00718f10( 0x3b, new tMemberCallback<tAddNotifier,const nDataStore::tBuffer*>( this, fn_00572bbc ) );
	fn_00719050();
}

}

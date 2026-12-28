//	fn_0045cb3f_vector.h: the vector of tNetMsg_kCreateShipFromSpec.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0045cb3f_vector_h
#define fn_0045cb3f_vector_h 1

#include "unsorted/tNetMsg_kCreateShipFromSpec.h"

struct fn_0045cf36_elem;
void fn_0045cf36(fn_0045cf36_elem* _P, const fn_0045cf36_elem& _V);

// HYPOTHESIS: a vector of tNetMsg_kCreateShipFromSpec; the name of its class is not recovered.
class fn_0045cb3f_vector
{
public:
	void fn_0045cb3f();
	// HYPOTHESIS: the vector's erase of one element.
	tNetMsg_kCreateShipFromSpec* fn_0045cc0e(tNetMsg_kCreateShipFromSpec* _P);
	static tNetMsg_kCreateShipFromSpec* copy(const tNetMsg_kCreateShipFromSpec* _F,
		const tNetMsg_kCreateShipFromSpec* _L, tNetMsg_kCreateShipFromSpec* _X)
		{for (; _F != _L; ++_X, ++_F)
			_X->fn_0045993d(*_F);
		return (_X); }
	void _Destroy(tNetMsg_kCreateShipFromSpec* _F, tNetMsg_kCreateShipFromSpec* _L)
		{for (; _F != _L; ++_F)
			_F->tNetMsg_kCreateShipFromSpec::~tNetMsg_kCreateShipFromSpec(); }
	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	static tNetMsg_kCreateShipFromSpec* allocate(int _N)
		{if (_N < 0)
			_N = 0;
		return ((tNetMsg_kCreateShipFromSpec*)operator new((unsigned int)_N * sizeof(tNetMsg_kCreateShipFromSpec))); }
	static tNetMsg_kCreateShipFromSpec* copy_backward(tNetMsg_kCreateShipFromSpec* _F,
		tNetMsg_kCreateShipFromSpec* _L, tNetMsg_kCreateShipFromSpec* _X)
		{while (_F != _L)
			(--_X)->fn_0045993d(*--_L);
		return (_X); }
	static void fill(tNetMsg_kCreateShipFromSpec* _F, tNetMsg_kCreateShipFromSpec* _L,
		const tNetMsg_kCreateShipFromSpec& _X)
		{for (; _F != _L; ++_F)
			_F->fn_0045993d(_X); }
	tNetMsg_kCreateShipFromSpec* _Ucopy(const tNetMsg_kCreateShipFromSpec* _F,
		const tNetMsg_kCreateShipFromSpec* _L, tNetMsg_kCreateShipFromSpec* _P)
		{for (; _F != _L; ++_P, ++_F)
			fn_0045cf36((fn_0045cf36_elem*)_P, *(const fn_0045cf36_elem*)_F);
		return (_P); }
	void _Ufill(tNetMsg_kCreateShipFromSpec* _F, unsigned int _N, const tNetMsg_kCreateShipFromSpec& _X)
		{for (; 0 < _N; --_N, ++_F)
			fn_0045cf36((fn_0045cf36_elem*)_F, *(const fn_0045cf36_elem*)&_X); }

	char	m00;
	tNetMsg_kCreateShipFromSpec*	_First;
	tNetMsg_kCreateShipFromSpec*	_Last;
	tNetMsg_kCreateShipFromSpec*	_End;
};

#endif	// fn_0045cb3f_vector_h

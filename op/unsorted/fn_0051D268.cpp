#include <algorithm>
#include <functional>
#include "unsorted/fn_0051cb7d_element.h"
#include "unsorted/tAIAdmiral.h"
#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e8a0; its name is not known.
// FUNCTION: STARFLEETOP 0x0051d25c
// FUNCTION: STARFLEETOP 0x0051d50f
g_0096d858_Owner g_0096e8a0;

// The library's _Sort (<algorithm>) for the records 0x0051bfdc sorts, called by 0x0051d1af.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// MATCH-ONLY: 0x0051d497 is claimed without the predicate and over fn_0051cb7d_element, the same
// 0x1a0 bytes; the call here passes the predicate too, so it goes through a cast.
namespace std
{
typedef fn_0051cb7d_element* (*fn_0051d497_plain)( fn_0051cb7d_element*, fn_0051cb7d_element*, fn_0051cb7d_element );
typedef fn_0051bfdc_Record* (*fn_0051d497_call)( fn_0051bfdc_Record*, fn_0051bfdc_Record*, fn_0051bfdc_Record, greater<fn_0051bfdc_Record> );

template<> fn_0051cb7d_element* _Unguarded_partition( fn_0051cb7d_element* _F, fn_0051cb7d_element* _L, fn_0051cb7d_element _Piv );
template<> fn_0051bfdc_Record _Median( fn_0051bfdc_Record _X, fn_0051bfdc_Record _Y, fn_0051bfdc_Record _Z, greater<fn_0051bfdc_Record> _P );

// FUNCTION: STARFLEETOP 0x0051d268
template<> void _Sort( fn_0051bfdc_Record* _F, fn_0051bfdc_Record* _L, greater<fn_0051bfdc_Record> _P, fn_0051bfdc_Record* )
{
	for (; _SORT_MAX < _L - _F; )
	{
		fn_0051bfdc_Record* _M = ((fn_0051d497_call)(fn_0051d497_plain)_Unguarded_partition)(_F, _L,
			_Median(fn_0051bfdc_Record(*_F), fn_0051bfdc_Record(*(_F + (_L - _F) / 2)), fn_0051bfdc_Record(*(_L - 1)), _P), _P);
		if (_L - _M <= _M - _F)
			_Sort(_M, _L, _P, (fn_0051bfdc_Record*)0), _L = _M;
		else
			_Sort(_F, _M, _P, (fn_0051bfdc_Record*)0), _F = _M;
	}
}
}

// HYPOTHESIS: the library's insertion sort (<algorithm>, std::sort's helper) over the 0x1a0-byte
// elements of the vectors at 0x0051cb7d; the element type is taken from its size and place.
// MATCH-ONLY: written as a specialization so the body sits in this unit; it is the template's.
namespace std
{
// FUNCTION: STARFLEETOP 0x0051d354
template<> void _Insertion_sort_1( fn_0051cb7d_element* _F, fn_0051cb7d_element* _L, fn_0051cb7d_element* )
{
	if (_F != _L)
		for (fn_0051cb7d_element* _M = _F; ++_M != _L; )
		{
			fn_0051cb7d_element _V = *_M;
			if (!(_V < *_F))
				_Unguarded_insert(_M, _V);
			else
			{
				copy_backward(_F, _M, _M + 1);
				*_F = _V;
			}
		}
}

// The library's _Median (<algorithm>), which 0x0051d268 calls.
// MATCH-ONLY: written as a specialization, as 0x0051d268.
// FUNCTION: STARFLEETOP 0x0051d416
template<> fn_0051bfdc_Record _Median( fn_0051bfdc_Record _X, fn_0051bfdc_Record _Y, fn_0051bfdc_Record _Z, greater<fn_0051bfdc_Record> _P )
{
	if (_P(_X, _Y))
		return (_P(_Y, _Z) ? _Y : _P(_X, _Z) ? _Z : _X);
	else
		return (_P(_X, _Z) ? _X : _P(_Y, _Z) ? _Z : _Y);
}

// HYPOTHESIS: the library's partition (<algorithm>, std::sort's helper) over the same elements.
// MATCH-ONLY: written as a specialization, as 0x0051d354.
// FUNCTION: STARFLEETOP 0x0051d497
template<> fn_0051cb7d_element* _Unguarded_partition( fn_0051cb7d_element* _F, fn_0051cb7d_element* _L, fn_0051cb7d_element _Piv )
{
	for (; ; ++_F)
	{
		for (; *_F < _Piv; ++_F)
			;
		for (; _Piv < *--_L; )
			;
		if (_L <= _F)
			return (_F);
		iter_swap(_F, _L);
	}
}
};

// HYPOTHESIS: a small record whose constructor stores three values; class name unknown
struct fn_0051d530_Record {
    long m00;
    long m04;
    long m08;
    long m0c;
    fn_0051d530_Record(long a, long b, long c);
};

#include "unsorted/fn_0096e7c8_Object.h"
#include "unsorted/fn_0051d5d9_Holder.h"

// MATCH-ONLY: written inline here so that the global's initializer jumps to 0x0051d592, which is
// claimed as an ordinary member of the holder.
inline fn_0096e7c8_Object::fn_0096e7c8_Object()
{
	((fn_0051d5d9_Holder*)this)->fn_0051d592();
}

// FUNCTION: STARFLEETOP 0x0051d526
fn_0096e7c8_Object g_0096e7c8;

// FUNCTION: STARFLEETOP 0x0051d530
fn_0051d530_Record::fn_0051d530_Record(long a, long b, long c)
{
    m04 = 0;
    m00 = a;
    m08 = b;
    m0c = c;
}

#include "unsorted/fn_0051d5d9_Holder.h"




struct fn_0051d54d_Holder {
    fn_0051d54d_Owned* m00;
    void fn_0051d54d();
};

// FUNCTION: STARFLEETOP 0x0051d54d
void fn_0051d54d_Holder::fn_0051d54d()
{
    if (m00 != 0) {
        delete m00;
        m00 = 0;
    }
}










// FUNCTION: STARFLEETOP 0x0051d561
fn_0051d561_Record* fn_0051d561_Record::fn_0051d561(char a, long b, long c, long d)
{
    m00 = a;
    m04 = b;
    m08 = c;
    m0c = d;
    return this;
}

// FUNCTION: STARFLEETOP 0x0051d581
fn_0051d561_Record* fn_0051d561_Record::fn_0051d581()
{
    m00 = -1;
    m04 = 0;
    m08 = 0;
    m0c = 0;
    return this;
}













// FUNCTION: STARFLEETOP 0x0051d592
fn_0051d5d9_Holder* fn_0051d5d9_Holder::fn_0051d592()
{
    m00 = 0;
    for (int i = 0; i < 10; i++) {
        m04[i].fn_0051d581();
    }
    mA4 = 0;
    for (int j = 0; j < 5; j++) {
        mA8[j] = 0;
        mBc[j] = 0;
        mD0[j] = 0;
    }
    return this;
}

// FUNCTION: STARFLEETOP 0x0051d5d9
void fn_0051d5d9_Holder::fn_0051d5d9()
{
    for (int i = 0; i < 5; i++) {
        if (mBc[i] != 0) {
            delete mBc[i];
            mBc[i] = 0;
        }
        fn_0051d6de(i);
        mD0[i] = 0;
    }
}

#include "unsorted/fn_0045a7c2_Object.h"
#include "unsorted/fn_0051d9ef_Object.h"
#include "unsorted/fn_0096e7c8_Object.h"

// HYPOTHESIS: the object whose first member is the handle passed to the virtual calls
struct fn_0051d9ba_Object {
    long m00;
    void fn_0051d9ba(long param_1);
};

// STAND-IN: fn_0051d6c5_Object 0x0051d6c5 class unknown; owner of a table of five slots at +0xa8
struct fn_0051d6c5_Object {
    char pad[0xa8];
    long m_a8[5];
    char fn_0051d6c5();
};

void __stdcall fn_0051d68e(long param_1, fn_0051d9ba_Object** param_2);

// MATCH-ONLY: 0x0051d612 loads ecx with the holder before it calls 0x0051d68e, as for a member
// that does not use this; 0x0051d68e is claimed as a free stdcall function. The call goes through
// a fastcall type whose stack arguments are wrapped, so that only ecx is loaded.
struct fn_0051d612_Long { long v; };
struct fn_0051d612_Ptr { fn_0051d9ba_Object** v; };
typedef void (__fastcall *fn_0051d612_Call)(void*, fn_0051d612_Long, fn_0051d612_Ptr);

// FUNCTION: STARFLEETOP 0x0051d612
char fn_0051d5d9_Holder::fn_0051d612(long aArg, fn_0051d612_Source* aSource, long aValue1, long aValue2)
{
    char result;
    if (mA4 < 5) {
        mA4++;
        char slot = ((fn_0051d6c5_Object*)this)->fn_0051d6c5();
        result = -1;
        if (slot != result) {
            long handle = aSource->v04(slot);
            fn_0051d530_Record* record = new fn_0051d530_Record(handle, aValue1, aValue2);
            mA8[slot] = (fn_0051d7cf_Entry*)record;
            fn_0051d612_Long arg = { aArg };
            fn_0051d612_Ptr ptr = { (fn_0051d9ba_Object**)record };
            ((fn_0051d612_Call)fn_0051d68e)(this, arg, ptr);
            result = slot;
        }
    }
    else
        result = -1;
    return result;
}

// FUNCTION: STARFLEETOP 0x0051d68e
void __stdcall fn_0051d68e(long param_1, fn_0051d9ba_Object** param_2)
{
    (*param_2)->fn_0051d9ba(param_1);
    fn_0045a7c2()->v18((long)*param_2, 0x4000);
    fn_0045a7c2()->v3c((long)*param_2, 100);
}

// FUNCTION: STARFLEETOP 0x0051d6c5
char fn_0051d6c5_Object::fn_0051d6c5()
{
    for (int i = 0; i < 5; i++) {
        if (m_a8[i] == 0)
            return i;
    }
    return 0xff;
}

// FUNCTION: STARFLEETOP 0x0051d6de
void fn_0051d5d9_Holder::fn_0051d6de(char index)
{
    if (mA8[index] != 0) {
        if (!((fn_0051d9ef_Object*)mA8[index]->m00)->fn_0051d9f4()) {
            ((fn_0051d9ef_Object*)mA8[index]->m00)->fn_0051d9ef();
            fn_0045a7c2()->v50(mA8[index]->m00);
        }
        if (!((fn_0051d9ef_Object*)mA8[index]->m00)->fn_0051d9f4())
            fn_0045a7c2()->v1c(mA8[index]->m00);
        mA4--;
        fn_0051d54d_Holder* entry = (fn_0051d54d_Holder*)mA8[index];
        if (entry != 0) {
            entry->fn_0051d54d();
            operator delete(entry);
        }
        mA8[index] = 0;
    }
}

// HYPOTHESIS: the object at 0x0096e7c8 is the table of pending calculations above.
// FUNCTION: STARFLEETOP 0x0051d75c
bool fn_0096e7c8_Object::fn_0051d75c(char param_1, long param_2, long param_3, tCalculationData* param_4)
{
    fn_0051d5d9_Holder* self = (fn_0051d5d9_Holder*)this;
    if (self->m00 < 10) {
        if (param_4 != 0) {
            if (self->mD0[param_1] == 1)
                return false;
            if (self->mBc[param_1] != 0) {
                delete self->mBc[param_1];
                self->mBc[param_1] = 0;
            }
            self->mBc[param_1] = (fn_0051d54d_Owned*)param_4;
        }
        fn_0051d561_Record record;
        self->m04[self->m00] = *record.fn_0051d561(param_1, param_2, param_3, (long)param_4);
        self->m00++;
        return true;
    }
    return false;
}

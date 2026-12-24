#include <algorithm>
#include "unsorted/fn_0051cb7d_element.h"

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
};

// HYPOTHESIS: a small record whose constructor stores three values; class name unknown
struct fn_0051d530_Record {
    long m00;
    long m04;
    long m08;
    long m0c;
    fn_0051d530_Record(long a, long b, long c);
};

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

// HYPOTHESIS: names and types unknown; fn_0045a7c2 returns an object with virtual functions at 0x18 and 0x3c
struct fn_0045a7c2_Object {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18(long a, long b);
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c(long a, long b);
};

// HYPOTHESIS: the object whose first member is the handle passed to the virtual calls
struct fn_0051d9ba_Object {
    long m00;
    void fn_0051d9ba(long param_1);
};

fn_0045a7c2_Object* fn_0045a7c2();

// FUNCTION: STARFLEETOP 0x0051d68e
void __stdcall fn_0051d68e(long param_1, fn_0051d9ba_Object** param_2)
{
    (*param_2)->fn_0051d9ba(param_1);
    fn_0045a7c2()->v18((long)*param_2, 0x4000);
    fn_0045a7c2()->v3c((long)*param_2, 100);
}

// STAND-IN: fn_0051d6c5_Object 0x0051d6c5 class unknown; owner of a table of five slots at +0xa8
struct fn_0051d6c5_Object {
    char pad[0xa8];
    long m_a8[5];
    char fn_0051d6c5();
};

// FUNCTION: STARFLEETOP 0x0051d6c5
char fn_0051d6c5_Object::fn_0051d6c5()
{
    for (int i = 0; i < 5; i++) {
        if (m_a8[i] == 0)
            return i;
    }
    return 0xff;
}

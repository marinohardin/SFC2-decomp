#include "unsorted/c_auto_ptr.h"

class fn_0060a54d_class;
fn_0060a54d_class* fn_00607d61();

#include "unsorted/c_005cf073_Object.h"
#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006070ed
void fn_006070ed()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global tMatrix at 0x00c3a448; its name is not known.
// FUNCTION: STARFLEETOP 0x006070fe
tMatrix g_00c3a448;

// HYPOTHESIS: a stand-in; the guarded destructor shows a static member, of a class not known.
class g_00c3a440_Owner
{
public:
	static c_auto_ptr<c_005cf073_Object> g_00c3a440;
};

// HYPOTHESIS: the static member at 0x00c3a440 is an auto_ptr; its atexit destructor runs
// 0x004bdccf, where this instance's body is folded.
// FUNCTION: STARFLEETOP 0x00607135
// FUNCTION: STARFLEETOP 0x00607129
// FUNCTION: STARFLEETOP 0x0060711a
c_auto_ptr<c_005cf073_Object> g_00c3a440_Owner::g_00c3a440;

// HYPOTHESIS: a small object that keeps the pointer 0x00607d61 returns; its class is unnamed
class fn_006071ba_Object
{
public:
	fn_006071ba_Object();

	fn_0060a54d_class* field_0;
	// HYPOTHESIS: 0x00607150 allocates 8 bytes; nothing seen uses the last four.
	long field_4;
};

// MATCH-ONLY: the exe calls the assignment at 0x006071f6 and the destructor at 0x004bdccf for this
// global; other types' instances are folded there.
// FUNCTION: STARFLEETOP 0x00607150
fn_006071ba_Object *fn_00607150()
{
	c_auto_ptr<fn_006071ba_Object> &owner = reinterpret_cast<c_auto_ptr<fn_006071ba_Object> &>( g_00c3a440_Owner::g_00c3a440 );
	if ( owner.get() == 0 )
		owner = c_auto_ptr<fn_006071ba_Object>( new fn_006071ba_Object );
	return owner.get();
}

// FUNCTION: STARFLEETOP 0x006071ba
fn_006071ba_Object::fn_006071ba_Object()
{
	field_0 = fn_00607d61();
}

bool fn_0046a62d(char *name);

// FUNCTION: STARFLEETOP 0x006071c8
void fn_006071c8()
{
	fn_0046a62d("PanelMgr");
}

// HYPOTHESIS: a one-byte flag; only the width of the read is known
extern bool g_00c3a688;

// FUNCTION: STARFLEETOP 0x006071d4
bool fn_006071d4()
{
	return g_00c3a688;
}

#include "unsorted/fn_00607150_class.h"
#include "unsorted/tMatchedMission.h"

tMatchedMission* fn_005edc3b();

// FUNCTION: STARFLEETOP 0x006071da
bool fn_00607150_class::fn_006071da()
{
	bool result = fn_006071d4();
	if ( result )
		fn_005edc3b()->fn_005edfc5();
	return result;
}

#include "unsorted/c_005cf073_Object.h"

// FUNCTION: STARFLEETOP 0x006071f6
template<>
c_auto_ptr<c_005cf073_Object> &c_auto_ptr<c_005cf073_Object>::operator=( const c_auto_ptr<c_005cf073_Object> &_Y ) throw()
{
	if ( _Ptr != _Y.get() )
	{
		if ( _Owns )
			delete _Ptr;
		_Owns = _Y._Owns;
		_Ptr = _Y.release();
	}
	else if ( _Y._Owns )
		_Owns = true, _Y.release();
	return *this;
}

// MATCH-ONLY: exists only to make this unit emit the assignment above; not a function of the
// original.
void fn_emit_006071f6( c_auto_ptr<c_005cf073_Object> *p, const c_auto_ptr<c_005cf073_Object> *q )
{
	*p = *q;
}

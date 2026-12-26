// Unit:      unsorted/fn_005F6000.cpp
// Functions: 0x005f6615 to 0x005f6cbb, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

#include "unsorted/fn_004859f4_tree.h"
#include "unsorted/fn_00485d7f_tree.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005f4706_owner.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/fn_0060a60e_owner.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// HYPOTHESIS: the object 0x0060a60e returns; only its tenth virtual function is known, which
// returns an address.
class fn_005f6615_source
{
public:
	virtual void vf00();
	virtual void vf01();
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual void vf07();
	virtual void vf08();
	virtual tSmartPtr<nSwitch::tAddress> vf09();
};

// FUNCTION: STARFLEETOP 0x005f6615
void fn_005f4706_target::fn_005f6615()
{
	tOptex::tGuard lock( &field_b8 );
	fn_005f6615_source* source = (fn_005f6615_source*) ( (fn_0060a60e_owner*) fn_00607d61() )->fn_0060a60e();
	field_cc->fn_00714000( source->vf09().Get(), 4, NULL );
	lock.Leave();
}

// FUNCTION: STARFLEETOP 0x005f6a3f
fn_004859f4_tree& fn_004859f4_tree::operator=( const fn_004859f4_tree& other )
{
	if( this != &other )
	{
		fn_004859f4( iterator( m_head->left ), iterator( m_head ) );
		// HYPOTHESIS: the byte at +1 is the tree's comparison object.
		m_00[1] = other.m_00[1];
		fn_00558f02( other );
	}
	return *this;
}

// HYPOTHESIS: ecx points at a pointer or integer base; its class is unknown, so it is a free __fastcall.
// FUNCTION: STARFLEETOP 0x005f6a75
int __fastcall fn_005f6a75(int* base)
{
	return *base + 0x10;
}

// FUNCTION: STARFLEETOP 0x005f6a7b
fn_00485d7f_tree& fn_00485d7f_tree::operator=( const fn_00485d7f_tree& other )
{
	if( this != &other )
	{
		fn_00485d7f( iterator( m_head->left ), iterator( m_head ) );
		// HYPOTHESIS: the byte at +1 is the tree's comparison object.
		m_00[1] = other.m_00[1];
		fn_00558f64( other );
	}
	return *this;
}

// The class of 0x005f6ab1 is in unsorted/fn_005f6ab1_object.h; empty lines keep the line numbers.
#include "unsorted/fn_005f6ab1_object.h"












// FUNCTION: STARFLEETOP 0x005f6ab1
fn_005f6ab1_object::fn_005f6ab1_object(const char& parg, char marg, const char& al)
{
	m_0 = al;
	m_1 = parg;
	m_c = marg;
	fn_0055b48a();
}

#include "unsorted/tAccessPointer_0060422e.h"

// MATCH-ONLY: the SDK's inline tOptex destructor restated with throw(), as in unsorted/fn_005EA000.cpp;
// without it the build stores an unwind state the original does not.
inline tOptex::~tOptex() throw() { if (fUse != tThreadState::kIgnoreThreadObject) { if (fUseCriticalSections && fpSharedInfo != NULL) ::DeleteCriticalSection(&fpSharedInfo->fCriticalSection); if (fEvent != NULL) ::CloseHandle(fEvent); if (fFileMapping == NULL) { delete fpSharedInfo; } else { ::UnmapViewOfFile(fpSharedInfo); ::CloseHandle(fFileMapping); } } }

// HYPOTHESIS: the wrappers of 0x005f6c0c and 0x005f6c3d (a pointer at +0, a tOptex at +4), as
// the class of 0x005ea858; their Delete is called with ecx only.
struct fn_005f6c0c_owner;
void __fastcall fn_005f6c0c(fn_005f6c0c_owner* owner);
void __fastcall fn_005f6c3d(void* owner);

class tObject_005f6ad7
{
public:
	~tObject_005f6ad7();
	void* m_00;
	tOptex m_04;
};

// FUNCTION: STARFLEETOP 0x005f6ad7
tObject_005f6ad7::~tObject_005f6ad7()
{
	fn_005f6c0c(reinterpret_cast<fn_005f6c0c_owner*>(this));
}

class tObject_005f6b06
{
public:
	~tObject_005f6b06();
	void* m_00;
	tOptex m_04;
};

// FUNCTION: STARFLEETOP 0x005f6b06
tObject_005f6b06::~tObject_005f6b06()
{
	fn_005f6c3d(this);
}

// HYPOTHESIS: the body of 0x005ea9a3 (Done at 0x005f4352, then the tOptex at +0), so a
// tAccessPointer instantiation; which one is not identified. Done is folded, hence the cast.
class tObject_005f6b35
{
public:
	tOptex field_00;
	~tObject_005f6b35();
};

// FUNCTION: STARFLEETOP 0x005f6b35
tObject_005f6b35::~tObject_005f6b35()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: the body of 0x005ea9a3 (Done at 0x005f4352, then the tOptex at +0), so a
// tAccessPointer instantiation; which one is not identified. Done is folded, hence the cast.
class tObject_005f6b60
{
public:
	tOptex field_00;
	~tObject_005f6b60();
};

// FUNCTION: STARFLEETOP 0x005f6b60
tObject_005f6b60::~tObject_005f6b60()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: the body of 0x005ea9a3 (Done at 0x005f4352, then the tOptex at +0), so a
// tAccessPointer instantiation; which one is not identified. Done is folded, hence the cast.
class tObject_005f6b8b
{
public:
	tOptex field_00;
	~tObject_005f6b8b();
};

// FUNCTION: STARFLEETOP 0x005f6b8b
tObject_005f6b8b::~tObject_005f6b8b()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: the body of 0x005ea9a3 (Done at 0x005f4352, then the tOptex at +0), so a
// tAccessPointer instantiation; which one is not identified. Done is folded, hence the cast.
class tObject_005f6bb6
{
public:
	tOptex field_00;
	~tObject_005f6bb6();
};

// FUNCTION: STARFLEETOP 0x005f6bb6
tObject_005f6bb6::~tObject_005f6bb6()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: the body of 0x005ea9a3 (Done at 0x005f4352, then the tOptex at +0), so a
// tAccessPointer instantiation; which one is not identified. Done is folded, hence the cast.
class tObject_005f6be1
{
public:
	tOptex field_00;
	~tObject_005f6be1();
};

// FUNCTION: STARFLEETOP 0x005f6be1
tObject_005f6be1::~tObject_005f6be1()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: a pointer at +0 and a tOptex at +4, as the class of 0x005ea887; neither it nor the
// pointee is named. The pointee's cleanup is fn_005580f9 (ecx only), so it is called by that name.
void __fastcall fn_005580f9(void* object);

struct fn_005f6c0c_owner
{
	void* m_00;
	tOptex m_04;
};

// FUNCTION: STARFLEETOP 0x005f6c0c
void __fastcall fn_005f6c0c(fn_005f6c0c_owner* owner)
{
	owner->m_04.Enter();
	void* object = owner->m_00;
	if (object != NULL) {
		fn_005580f9(object);
		::operator delete(object);
		owner->m_00 = NULL;
	}
	owner->m_04.Leave();
}

// FUNCTION: STARFLEETOP 0x005f6c3d
void __fastcall fn_005f6c3d(void* owner)
{
	fn_005f6c0c_owner* wrapper = reinterpret_cast<fn_005f6c0c_owner*>(owner);
	wrapper->m_04.Enter();
	if (wrapper->m_00 != NULL) {
		::operator delete(wrapper->m_00);
		wrapper->m_00 = NULL;
	}
	wrapper->m_04.Leave();
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f6ca3
void fn_005f6ca3()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f6caf
void fn_005f6caf()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f6cbb
void fn_005f6cbb()
{
	atexit(fn_004bd431);
}

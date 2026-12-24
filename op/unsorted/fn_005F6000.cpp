// Unit:      unsorted/fn_005F6000.cpp
// Functions: 0x005f6615 to 0x005f6cbb, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

#include "unsorted/fn_004859f4_tree.h"
#include "unsorted/fn_00485d7f_tree.h"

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

// HYPOTHESIS: the library's tree constructor, as fn_005e9771_object (unsorted/fn_005E9000.cpp);
// 0x0055b48a is its initializer.
class fn_005f6ab1_object
{
public:
	fn_005f6ab1_object(const char& parg, char marg, const char& al);
	void fn_0055b48a();

	char	m_0;
	char	m_1;
	char	pad02[0xa];
	char	m_c;
};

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

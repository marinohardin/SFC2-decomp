// Unit:      unsorted/fn_006F2000.cpp
// Functions: 0x006f20b0 to 0x006f284c, 51 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define FN_006ED560_OBJECT_FN_005DA180_STRING	// MATCH-ONLY: the string members at 0x005da180 are called by their claimed names
#define FN_005DA180_STRING_COPY_CONSTRUCTOR	// MATCH-ONLY: for 0x006f20b0
#define FN_005DA180_STRING_FN_006F2000	// MATCH-ONLY: _Grow as 0x006f21b0 expands it
#define FN_005DA180_STRING_LIBRARY_ALLOCATOR	// MATCH-ONLY: for <set>, which 0x006f23c0 needs
#define WONAPI_THREAD_DESTRUCTOR_BODIES	// MATCH-ONLY: this unit emits ~Thread (0x006f2690)
#include <windows.h>
#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include "unsorted/fn_006f1ae0_object.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/WONAPI__SocketThreadEx.h"
#include "unsorted/fn_0060b3f4_Object.h"

extern "C" int atexit(void (*func)(void));

class fn_006e0520_owner;
class fn_006d1450_object;

int fn_006cdfe0();
int fn_006ce010();
void fn_006d12d0( bool start, fn_006d1450_object* object );
void fn_006d1310( void* object );
void fn_006d1450();
void fn_006d14a0( unsigned long milliseconds );
void fn_006e0f00();
void fn_006e0f70();
void fn_006e0fb0( fn_006e0520_owner* object );
void fn_006e2670( bool start );
void fn_006e26f0();
void fn_006e2740();
unsigned long fn_006e2750();
// MATCH-ONLY: C linkage, as a C library function (unsorted/fn_006E2000.cpp).
extern "C" unsigned long __cdecl fn_0073a7ea( void (__cdecl* start)( void* ), unsigned int stack, void* param );

// The set's _Buynode (0x00687790), which the original shares between the trees with 4-byte values.
template<> fn_006dc680_tree::_Nodeptr fn_006dc680_tree::_Buynode( _Nodeptr _Parg, char _Carg );

// MATCH-ONLY: 0x006f23c0 expands the constructor (0x006d1e00).
inline WONAPI::Thread::Thread() { m_stopped = true; }

#include "unsorted/WONAPI__SocketThreadSimple.h"











// HYPOTHESIS: an event of an unnamed class (vftable 0x007b9d7c).
class fn_006f2630_event
{
public:
	fn_006f2630_event() { field_4 = CreateEventA( 0, FALSE, FALSE, 0 ); }
	virtual ~fn_006f2630_event();

	HANDLE field_4;
};

// HYPOTHESIS: a thread object of an unnamed class (vftable 0x007bb018); slot 2 asks it to stop.
// Its members are set by a base's inline constructor, which puts its own vftable store last.
class fn_006f2630_base
{
public:
	fn_006f2630_base( int value )
	{
		field_18 = value;
		field_14 = true;
	}
	virtual void vfunction1();
	virtual ~fn_006f2630_base();
	virtual void vfunction3();

	// HYPOTHESIS: the inline start of WONAPI::Thread, as 0x006e2670 expands it.
	void start()
	{
		if( field_14 )
		{
			field_14 = false;
			field_c = (HANDLE)fn_0073a7ea( fn_006d1310, 0, this );
		}
	}

	fn_006f2630_event field_4;
	HANDLE field_c;
	DWORD field_10;
	bool field_14;
	int field_18;
};

class fn_006f2630_object : public fn_006f2630_base
{
public:
	fn_006f2630_object( int value );
	virtual ~fn_006f2630_object();
};

// The class is in the header; empty lines keep the line numbers.










// HYPOTHESIS: a holder with an ownership flag at +0x00, as fn_00607364_holder; the object it deletes has
// two virtual functions before its destructor. The names are unknown.
class fn_006f2270_target
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual ~fn_006f2270_target();
};

class fn_006f2270_holder
{
public:
	void fn_006f2270();

	bool field_0;
	fn_006f2270_target* field_4;
};

// Makes a string of the number's eight bytes, low byte first.
// FUNCTION: STARFLEETOP 0x006f20b0
std::basic_string<char> fn_006f1ae0_object::fn_006f20b0( __int64 value )
{
	std::basic_string<char> bytes( 8, 0 );
	for( int i = 0; i < 8; ++i )
	{
		bytes[i] = (char)value;
		value >>= 8;
	}
	return bytes;
}

// FUNCTION: STARFLEETOP 0x006f21b0
std::basic_string<char, std::char_traits<char>, std::allocator<char> >& std::basic_string<char, std::char_traits<char>, std::allocator<char> >::fn_006f21b0(unsigned int _N, char _C)
{
	if (_N == (unsigned int)-1)
		_Xlen();
	if (_Grow(_N, true))
	{
		std::char_traits<char>::assign(_Ptr, _N, _C);
		_Eos(_N);
	}
	return (*this);
}

// FUNCTION: STARFLEETOP 0x006f2270
void fn_006f2270_holder::fn_006f2270()
{
	if( field_0 )
		delete field_4;
}

// HYPOTHESIS: append( count, character ). Not exact in one pair of loads: for the address of the first
// new character the original loads the length and adds the pointer, this body the pointer and then the
// length. The order of the operands, integer arithmetic, a local, unsigned char, _Grow with its _Trim
// parameter and a template member instead of this specialization do not change it.
// FUNCTION: STARFLEETOP 0x006f2290
std::basic_string<char, std::char_traits<char>, std::allocator<char> >& std::basic_string<char, std::char_traits<char>, std::allocator<char> >::fn_006f2290(unsigned int _M, char _C)
{
	if ((unsigned int)-1 - _Len <= _M)
		_Xlen();
	unsigned int _N;
	if (0 < _M && _GrowAppend(_N = _Len + _M))
	{
		std::char_traits<char>::assign(_Ptr + _Len, _M, _C);
		_Eos(_N);
	}
	return (*this);
}

// Fills count bytes with one value.
// FUNCTION: STARFLEETOP 0x006f2360
unsigned char* fn_006f2360( unsigned char* to, unsigned int count, const unsigned char& value )
{
	unsigned char* first = to;
	for( ; 0 < count; --count, ++to )
		*to = value;
	return first;
}

void fn_004bd431();

// HYPOTHESIS: the atexit registration of std::ctype<unsigned short>::id, written out: the compiler
// gives its own copy a stray library line, so it cannot be claimed by symbol. The destructor is the
// empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006f23b0
void fn_006f23b0()
{
	atexit( fn_004bd431 );
}

// Starts the sockets, the socket thread, the timer thread and, when asked to, a thread that polls.
// FUNCTION: STARFLEETOP 0x006f23c0
fn_006f23c0_object::fn_006f23c0_object( bool start, bool threaded, bool extended )
{
	fn_006cdfe0();
	fn_006e0f00();
	if( extended )
		fn_006d12d0( threaded, reinterpret_cast< fn_006d1450_object* >( new WONAPI::SocketThreadEx ) );
	else
		fn_006d12d0( threaded, reinterpret_cast< fn_006d1450_object* >( new WONAPI::SocketThreadSimple ) );
	fn_006e2670( threaded );
	field_0 = 0;
	field_4 = threaded;
	if( start )
	{
		field_0 = new fn_006f2630_object( (int)this );
		field_0->start();
	}
}

// FUNCTION: STARFLEETOP 0x006f2560
fn_006f23c0_object::~fn_006f23c0_object()
{
	fn_006f2630_object* thread = field_0;
	if( thread != 0 )
	{
		if( !thread->field_14 )
		{
			thread->field_14 = true;
			thread->vfunction3();
			if( GetCurrentThreadId() != thread->field_10 )
			{
				WaitForSingleObject( thread->field_c, INFINITE );
			}
		}
		delete field_0;
	}
	fn_006e26f0();
	fn_006d1450();
	fn_006e0f70();
	fn_006ce010();
}

// FUNCTION: STARFLEETOP 0x006f25c0
void fn_006f23c0_object::fn_006f25c0( unsigned long milliseconds )
{
	unsigned long start = GetTickCount();
	unsigned long elapsed = 0;
	do
	{
		unsigned long left = milliseconds - elapsed;
		if( field_4 )
		{
			fn_006e0fb0( (fn_006e0520_owner*)left );
		}
		else
		{
			unsigned long next = fn_006e2750();
			if( next < left )
			{
				left = next;
			}
			fn_006d14a0( left );
			fn_006e2740();
			fn_006e0fb0( 0 );
		}
		elapsed = GetTickCount() - start;
	} while( elapsed < milliseconds );
}

// Name from the exe's RTTI. HYPOTHESIS: a WONAPI::Thread with the object it pumps at +0x18.
namespace WONAPI { class WONAPIPumpThread : public WONAPI::Thread
	{
	public:
		void fn_006f26b0();

		fn_006f23c0_object* field_18;
	};
}

// FUNCTION: STARFLEETOP 0x006f2630
fn_006f2630_object::fn_006f2630_object( int value )
	: fn_006f2630_base( value )
{
}

// The class has no destructor of its own: its deleting destructor calls Thread's.
// FUNCTION: STARFLEETOP 0x006f2670 ??_GWONAPIPumpThread@WONAPI@@UAEPAXI@Z

// MATCH-ONLY: exists only to make this unit emit the vftable, and with it the function above; not
// a function of the original.
WONAPI::WONAPIPumpThread* fn_emit_006f2670()
{
	return new WONAPI::WONAPIPumpThread;
}

// FUNCTION: STARFLEETOP 0x006f26b0
void WONAPI::WONAPIPumpThread::fn_006f26b0()
{
	do
	{
		field_18->fn_006f25c0( 20 );
	} while( !m_stopped );
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f3b1; its name is not known.
// FUNCTION: STARFLEETOP 0x006f2700
// FUNCTION: STARFLEETOP 0x006f26f0
// FUNCTION: STARFLEETOP 0x006f26e0
fn_0074d41f_Object g_00c7f3b1;

// HYPOTHESIS: a global of an unnamed class at 0x00c7f3b0; its name is not known.
// FUNCTION: STARFLEETOP 0x006f2740
// FUNCTION: STARFLEETOP 0x006f2730
// FUNCTION: STARFLEETOP 0x006f2720
fn_0074d8ad_Object g_00c7f3b0;

// HYPOTHESIS: the atexit registration of std::ctype<unsigned short>::id, written out: the compiler
// gives its own copy a stray library line, so it cannot be claimed by symbol. The destructor is the
// empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006f2770
void fn_006f2770()
{
	atexit( fn_004bd431 );
}

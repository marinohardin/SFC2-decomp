// Unit:      unsorted/fn_006F2000.cpp
// Functions: 0x006f20b0 to 0x006f2860, 52 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define FN_006ED560_OBJECT_FN_005DA180_STRING	// MATCH-ONLY: the string members at 0x005da180 are called by their claimed names
#define FN_005DA180_STRING_COPY_CONSTRUCTOR	// MATCH-ONLY: for 0x006f20b0
#define FN_005DA180_STRING_FN_006F2000	// MATCH-ONLY: _Grow as 0x006f21b0 expands it
#include <windows.h>
#include "unsorted/fn_0074d8ad_Object.h"
#include "unsorted/fn_006f1ae0_object.h"

extern "C" int atexit(void (*func)(void));

class fn_006e0520_owner;

void fn_006ce010();
void fn_006d1450();
void fn_006d14a0( unsigned long milliseconds );
void fn_006e0f70();
void fn_006e0fb0( fn_006e0520_owner* object );
void fn_006e26f0();
void fn_006e2740();
unsigned long fn_006e2750();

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

// HYPOTHESIS: the owner of the thread object; 0x006f25c0 is taken to be its member too.
class fn_006f2560_object
{
public:
	void fn_006f2560();
	void fn_006f25c0( unsigned long milliseconds );

	fn_006f2630_object* field_0;
	bool field_4;
};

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
// HYPOTHESIS: not exact in the order of three instructions: before the call to __allshr the original
// loads the shift count last, this body first.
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

// HYPOTHESIS: not exact in one pair of instructions, as 0x006ee2e0: before the call to 0x005da242 the
// original loads ecx and then pushes the size, this body the other way round.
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

// HYPOTHESIS: append( count, character ). Not exact in three places: the original loads the length and
// adds the count to it, this body copies the count and adds the length; before the call to 0x005da242
// the original loads ecx and then pushes the size, this body the other way round; and for the first new
// character the original adds the pointer to the length, this body the length to the pointer.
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

// HYPOTHESIS: not exact; the original ends in a jump to 0x006ce010, this body in a call and a return.
// FUNCTION: STARFLEETOP 0x006f2560
void fn_006f2560_object::fn_006f2560()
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
void fn_006f2560_object::fn_006f25c0( unsigned long milliseconds )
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

// FUNCTION: STARFLEETOP 0x006f2630
fn_006f2630_object::fn_006f2630_object( int value )
	: fn_006f2630_base( value )
{
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006f2700 is not defined in a unit yet.
void fn_006f2700();

// FUNCTION: STARFLEETOP 0x006f26f0
void fn_006f26f0()
{
	atexit(fn_006f2700);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f3b0; its name is not known.
// FUNCTION: STARFLEETOP 0x006f2730
// FUNCTION: STARFLEETOP 0x006f2720
fn_0074d8ad_Object g_00c7f3b0;

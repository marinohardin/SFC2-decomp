// Unit:      unsorted/fn_006F2000.cpp
// Functions: 0x006f20b0 to 0x006f2860, 52 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include "unsorted/fn_0074d8ad_Object.h"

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

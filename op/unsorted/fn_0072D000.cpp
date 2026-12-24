// Unit:      unsorted/fn_0072D000.cpp
// Functions: 0x0072d010 to 0x0072d730, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the deleting destructor of an unnamed class; fn_0072d270 is its destructor.
struct fn_0072d150_type
{
	void fn_0072d270();
	fn_0072d150_type *fn_0072d150( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x0072d150
fn_0072d150_type *fn_0072d150_type::fn_0072d150( unsigned char flags )
{
	fn_0072d270();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: the deleting destructor of an unnamed class; fn_00722c10 is its destructor.
struct fn_0072d210_type
{
	void fn_00722c10();
	fn_0072d210_type *fn_0072d210( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x0072d210
fn_0072d210_type *fn_0072d210_type::fn_0072d210( unsigned char flags )
{
	fn_00722c10();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: the deleting destructor of an unnamed class; fn_0072a330 is its destructor.
struct fn_0072d230_type
{
	void fn_0072a330();
	fn_0072d230_type *fn_0072d230( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x0072d230
fn_0072d230_type *fn_0072d230_type::fn_0072d230( unsigned char flags )
{
	fn_0072a330();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: the deleting destructor of an unnamed class; fn_0072a340 is its destructor.
struct fn_0072d250_type
{
	void fn_0072a340();
	fn_0072d250_type *fn_0072d250( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x0072d250
fn_0072d250_type *fn_0072d250_type::fn_0072d250( unsigned char flags )
{
	fn_0072a340();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0072d460
void fn_0072d460()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0072d470
void fn_0072d470()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0072d480
void fn_0072d480()
{
	atexit(fn_004bd431);
}

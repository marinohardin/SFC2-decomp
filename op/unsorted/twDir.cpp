// tsay.h carries tpart.h, which tFSSession.h needs.
#include "Tiger/tsay.h"
#include "Tiger/tFSSession.h"

// MATCH-ONLY: the array's cleanup makes this unit emit the original's instance of ~twDir, claimed
// below as the compiler writes it. Not a function of the original.
void fn_emit_twDir()
{
	twDir	dirs[2];
}

// MATCH-ONLY: with inline expansion off, makes this unit emit the original's instance of the part
// binding in Tiger/tFSSession.h. Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_tgFileSystemPart()
{
	BindPart( tgFileSystemPart );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00620f40 ??1twDir@@QAE@XZ

// MATCH-ONLY: the array makes this unit emit the original's instance of twVolume's default
// constructor, claimed below as the compiler writes it. Not a function of the original.
void fn_emit_twVolume()
{
	twVolume	volumes[2];
}

// FUNCTION: STARFLEETOP 0x00621020 ??0twVolume@@QAE@XZ

// FUNCTION: STARFLEETOP 0x006210a0
tString &tgVolume::mGetName( void )
{
	return f_04;
}

// FUNCTION: STARFLEETOP 0x006210b0
iTruth tgVolume::operator==( const tgVolume &other ) const
{
	return f_04 == other.f_04;
}

// FUNCTION: STARFLEETOP 0x006210d0
iTruth tgVolume::operator<( const tgVolume &other ) const
{
	return f_04 < other.f_04;
}

// The destructor is the compiler's own.
// FUNCTION: STARFLEETOP 0x006210f0 ??1tgVolume@@QAE@XZ

// FUNCTION: STARFLEETOP 0x00621100
twDir::twDir()
{
	f_8c = "";
}

// MATCH-ONLY: with inline expansion off, makes this unit emit the original's instance of
// ~tgVolume, claimed above. Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_006210f0( tgVolume *object )
{
	object->tgVolume::~tgVolume();
}
#pragma inline_depth()

// Unit:      unsorted/fn_006F1000.cpp
// Functions: 0x006f1980 to 0x006f1f50, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define FN_006ED560_OBJECT_FN_005DA180_STRING	// MATCH-ONLY: the string members at 0x005da180 are called by their claimed names
#define FN_005DA180_STRING_DEFAULT_CONSTRUCTOR	// MATCH-ONLY: for 0x006f1ae0
#define FN_005DA180_STRING_FN_006F1000	// MATCH-ONLY: the string's members as 0x006f1980, 0x006f1ba0 and 0x006f1d30 expand them
#define FN_005DA180_STRING_COPY_CONSTRUCTOR	// MATCH-ONLY: for 0x006f1f50
#include <windows.h>
#include "unsorted/fn_006f07e0_object.h"
#include "unsorted/fn_006f1ae0_object.h"

// HYPOTHESIS: packs the bytes into count words.
void fn_006f1a80( const char* in, int inIndex, unsigned long* out, int outIndex, int count );

// HYPOTHESIS: makes a seed for 0x006f1ba0; its body never reads the parameter.
std::basic_string<unsigned char> fn_006f1f50( int size );

// Turns the string's bytes into the block's sixteen words and empties the string.
// HYPOTHESIS: not exact in two places, as 0x006f0280: before the call to 0x005da242 the original
// loads ecx and then pushes the size, this body the other way round, and it loads that ecx once,
// ahead of the branch that leads to this call or to the call of 0x005da20a.
// FUNCTION: STARFLEETOP 0x006f1980
void fn_006f07e0_object::fn_006f1980()
{
	fn_006f1a80( field_0.c_str(), 0, field_10, 0, 16 );
	field_0._EraseExpanded();
}

// Stores count words, each from four bytes, low byte first.
// FUNCTION: STARFLEETOP 0x006f1a80
void fn_006f1a80( const char* in, int inIndex, unsigned long* out, int outIndex, int count )
{
	for( int i = 0; i < count; ++i )
	{
		out[outIndex + i] = (unsigned char)in[inIndex++];
		out[outIndex + i] |= (unsigned long)(unsigned char)in[inIndex++] << 8;
		out[outIndex + i] |= (unsigned long)(unsigned char)in[inIndex++] << 16;
		out[outIndex + i] |= (unsigned long)(unsigned char)in[inIndex++] << 24;
	}
}

// FUNCTION: STARFLEETOP 0x006f1ae0
fn_006f1ae0_object::fn_006f1ae0_object()
{
	fn_006f1ba0( fn_006f1f50( 20 ) );
}

// Takes the bytes in: digests what the object holds, then the new bytes, and keeps the result.
// The casts are to the classes that the called members are claimed with.
// FUNCTION: STARFLEETOP 0x006f1ba0
void fn_006f1ae0_object::fn_006f1ba0( const std::basic_string<unsigned char>& bytes )
{
	if( m_0x00.size() != 0 )
		( (fn_006f07e0_object&)m_0x10 ).fn_006f0bd0( (std::basic_string<char>&)m_0x00 );
	( (std::basic_string<char>&)m_0x00 )._AssignExpanded( ( (fn_006f07e0_object&)m_0x10 ).fn_006f08e0( (const std::basic_string<char>&)bytes ) );
}

// Fills the string with bytes, digest after digest.
// HYPOTHESIS: not exact in the same two places as 0x006f1980: the order of ecx and the size before
// the call to 0x005da242, and that ecx loaded once, ahead of the branch to it or to 0x005da20a.
// FUNCTION: STARFLEETOP 0x006f1d30
void fn_006f1ae0_object::fn_006f1d30( std::basic_string<unsigned char>& bytes )
{
	int size = bytes.size();
	int i = 0;
	while( i < size )
	{
		if( m_0xb8.size() == 0 || m_0xc8 == m_0xb8.size() )
		{
			fn_006f07e0_object& digest = (fn_006f07e0_object&)m_0x10;
			digest.fn_006f0bd0( (std::basic_string<char>&)m_0x00 );
			( (std::basic_string<char>&)m_0xb8 ).fn_006dbde0( digest.fn_006f08e0( fn_006f20b0( m_0xd0++ ) ), 0, (unsigned int)-1 );
			m_0xc8 = 0;
		}
		( (std::basic_string<char>&)bytes )._AtCalls( i++ ) = ( (std::basic_string<char>&)m_0xb8 )[m_0xc8++];
	}
}

// HYPOTHESIS: a count, one more each time 0x006f1f50 makes a seed; its name is not known.
extern LONG g_00c7f3ac;

// Makes an eight-byte seed from the free disk space, the tick count, the time and a count.
// FUNCTION: STARFLEETOP 0x006f1f50
std::basic_string<unsigned char> fn_006f1f50( int size )
{
	std::basic_string<unsigned char> bytes( 8, 0 );
	LONG count = InterlockedIncrement( &g_00c7f3ac );
	DWORD sectorsPerCluster;
	DWORD bytesPerSector;
	DWORD freeClusters;
	DWORD clusters;
	GetDiskFreeSpaceA( 0, &sectorsPerCluster, &bytesPerSector, &freeClusters, &clusters );
	clusters -= freeClusters;
	__int64 value = ( clusters < freeClusters ? freeClusters : clusters ) * sectorsPerCluster * bytesPerSector;
	DWORD ticks = GetTickCount();
	( (WORD*)&value )[0] = ( (WORD*)&ticks )[1];
	__int64 now;
	GetSystemTimeAsFileTime( (FILETIME*)&now );
	value = ( now ^ value ) + count;
	bytes._AssignCalls( (const unsigned char*)&value, 8 );
	return bytes;
}

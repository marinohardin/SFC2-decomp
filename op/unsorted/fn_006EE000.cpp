// Unit:      unsorted/fn_006EE000.cpp
// Functions: 0x006ee2e0 to 0x006eefc0, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define WONAPI_BIGINTEGER_NOTHROW	// MATCH-ONLY: see the header
#define FN_006ED560_OBJECT_FN_005DA180_STRING	// MATCH-ONLY: the string members at 0x005da180 are called by their claimed names
#include "unsorted/fn_006ed560_object.h"
#include "unsorted/fn_006ee3d0_result.h"
#include "unsorted/fn_006ee740_result.h"
#include "unsorted/fn_006eed00_Object.h"
#include "unsorted/fn_006f0280_object.h"
#include <string.h>

// Sets the first string to eight 0xff bytes.
// HYPOTHESIS: not exact in one pair of instructions: before the call to 0x005da242 the original
// loads ecx and then pushes the 8, this body the other way round. Tried in _Grow without effect: the
// library's own branches, the second test against _FROZEN, a variable that holds this.
// FUNCTION: STARFLEETOP 0x006ee2e0
void fn_006ed560_object::fn_006ee2e0()
{
	m1048.erase();
	m1048.assign( 8, (char)0xff );
}

// Encrypts a byte buffer, its length in front, in blocks of eight bytes, each exclusive-ored with
// the block before it; an empty result when no key is set.
// HYPOTHESIS: not exact in one operand, the second loop's read of the data: the original encodes
// [ecx+edi-4], the data's pointer as the base, this body [edi+ecx-4]. The loop's own variable, which
// starts at 4, matters: with i from 0 the read is the original's, but the string's address is not. Tried
// without effect: the pointer less 4, the sum in integers, an unsigned variable, one declared first.
// FUNCTION: STARFLEETOP 0x006ee3d0
fn_006ee3d0_result fn_006ed560_object::fn_006ee3d0(long data, long size)
{
	if (!m_0x10b0)
		return 0;

	const unsigned char* in = (const unsigned char*)data;
	int pad = 8 - (size + 4) % 8;
	int length = size + 4 + pad;
	fn_006ee2e0();
	unsigned char* out = new unsigned char[length];

	long header = size;
	int i;
	for (i = 0; i < 4; i++)
		m1048.fn_006dc010_at(i) ^= ((unsigned char*)&header)[i];
	for (int pos = 4; pos - 4 < 4; pos++)
	{
		int c = 0;
		if (pos - 4 < size)
			c = in[pos - 4];
		m1048.fn_006dc010_at(pos) ^= c;
	}
	fn_006ed940((const unsigned char*)m1048.c_str(), out);
	for (i = 0; i < m1048.size(); i++)
		m1048.fn_006dc010_at(i) = out[i];

	int outPos = 8;
	int inPos = 4;
	while (size - inPos >= 8)
	{
		for (i = 0; i < m1048.size(); i++)
			m1048[i] ^= in[inPos + i];
		fn_006ed940((const unsigned char*)m1048.c_str(), out + outPos);
		for (i = 0; i < m1048.size(); i++)
			m1048[i] = out[outPos + i];
		inPos += 8;
		outPos += 8;
	}

	if (size > 4)
	{
		for (i = 0; i < 8; i++)
		{
			int c = 0;
			if (inPos + i < size)
				c = in[inPos + i];
			m1048[i] ^= c;
		}
		fn_006ed940((const unsigned char*)m1048.c_str(), out + outPos);
	}
	return new fn_0046de63_object((const char*)out, length, true);
}

// Decrypts what 0x006ee3d0 made: blocks of eight bytes, each exclusive-ored with the block before
// it, the data's length in front. An empty result when no key is set or the length cannot be right.
// HYPOTHESIS: not exact in one register, two stack slots and the place of the empty return: the original
// keeps the block's first four bytes in esi, also across operator new, and returns empty right after
// the first length test; this body keeps them in ecx and returns empty at the function's end. A copy
// of them made just before the loop gives the original's stack slots, but takes eax for them. Tried
// without effect on the return: a goto to it, a default constructor; three separate tests repeat it.
// FUNCTION: STARFLEETOP 0x006ee740
fn_006ee740_result fn_006ed560_object::fn_006ee740(const unsigned char *data, long size)
{
	if (!m_0x10b0)
		return 0;
	if (size % 8 != 0 || size == 0)
		return 0;

	fn_006ee2e0();
	unsigned char block[8];
	fn_006ede10(data, block);
	int i;
	for (i = 0; i < m1048.size(); i++)
	{
		block[i] ^= m1048.fn_006dc010_at(i);
		m1048[i] = data[i];
	}

	long length = *(long*)block;
	if (*(long*)block < 0 || *(long*)block > size - 4 || (size > 12 && *(long*)block < size - 12))
		return 0;

	unsigned char* out = 0;
	if (*(long*)block > 0)
	{
		out = new unsigned char[*(long*)block];
		memcpy(out, block + 4, *(long*)block < 4 ? *(long*)block : 4);
	}

	int inPos = 8;
	int outPos = 4;
	while (length - outPos >= 8)
	{
		fn_006ede10(data + inPos, out + outPos);
		for (i = 0; i < m1048.size(); i++)
		{
			out[outPos + i] ^= m1048[i];
			m1048[i] = data[inPos + i];
		}
		outPos += 8;
		inPos += 8;
	}

	if (outPos < *(long*)block && inPos < size)
	{
		fn_006ede10(data + inPos, block);
		for (i = 0; i < m1048.size(); i++)
			block[i] ^= m1048[i];
		memcpy(out + outPos, block, length - outPos);
	}
	return new fn_0046de63_object((const char*)out, length, true);
}

// Sets a key of the given number of bytes, 5 to 56, that a 0x006f1ae0 object makes.
// FUNCTION: STARFLEETOP 0x006eead0
bool fn_006ed560_object::fn_006eead0(int size)
{
	if (size < 5 || size > 56)
		return false;

	fn_006f1ae0_object source;
	std::basic_string<unsigned char> key(size, 0);
	source.fn_006f1d30(key);
	return fn_006ed560(key.c_str(), key.size());
}

// FUNCTION: STARFLEETOP 0x006eec50
fn_006eed00_Object::fn_006eed00_Object()
{
	fn_006eede0();
}

// FUNCTION: STARFLEETOP 0x006eed00
fn_006eed00_Object::fn_006eed00_Object( const unsigned char * data, int size, bool flag )
{
	if ( flag )
		fn_006eee10( data, size );
	else
		fn_006eefc0( data, size );
}

// FUNCTION: STARFLEETOP 0x006eede0
void fn_006eed00_Object::fn_006eede0()
{
	m_0x1a0 = false;
	m_0x1a1 = false;
}

#include "unsorted/fn_006eedf0_owner.h"

// FUNCTION: STARFLEETOP 0x006eedf0
char fn_006eedf0_owner::fn_006eedf0()
{
	return m_1a0;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006eee00_owner
{
public:
	char fn_006eee00();

	char	pad00[0x1a1];
	char	m_1a1;
};

// FUNCTION: STARFLEETOP 0x006eee00
char fn_006eee00_owner::fn_006eee00()
{
	return m_1a1;
}

// Reads five integers from a block of DER-encoded data; false when one of them cannot be read.
// FUNCTION: STARFLEETOP 0x006eee10
bool fn_006eed00_Object::fn_006eee10( const unsigned char * data, int size )
{
	fn_006eede0();
	fn_006f0280_object reader( data, size, true );
	bool read = reader.fn_006f06b0( m_0xd8 )
		&& reader.fn_006f06b0( m_0xf8 )
		&& reader.fn_006f06b0( m_0x118 )
		&& reader.fn_006f06b0( m_0x138 )
		&& reader.fn_006f06b0( m_0x158 );
	if ( !read )
		return false;

	m_0x19c = m_0xd8.fn_006ed100() / 8;
	m_0x178.fn_006ed020( m_0xd8.fn_006ed400( m_0x198 ) );
	m_0x1a0 = true;
	m_0x1a1 = true;
	return true;
}

// HYPOTHESIS: a counted byte buffer, the count in the byte before the data; the owner is unknown.
class fn_006eef80_object
{
public:
	void fn_006eef80();

	int				field_0;
	unsigned char*	field_4;
	int				field_8;
	int				field_c;
};

// FUNCTION: STARFLEETOP 0x006eef80
void fn_006eef80_object::fn_006eef80()
{
	if (field_4)
	{
		unsigned char* block = field_4 - 1;
		if (field_4[-1] != 0)
			--*block;
		else
			operator delete( block );
	}
	field_4 = 0;
	field_8 = 0;
	field_c = 0;
}

// Reads four integers, all that 0x006eee10 reads but m_0x158.
// FUNCTION: STARFLEETOP 0x006eefc0
bool fn_006eed00_Object::fn_006eefc0( const unsigned char * data, int size )
{
	fn_006eede0();
	fn_006f0280_object reader( data, size, true );
	bool read = reader.fn_006f06b0( m_0xd8 )
		&& reader.fn_006f06b0( m_0xf8 )
		&& reader.fn_006f06b0( m_0x118 )
		&& reader.fn_006f06b0( m_0x138 );
	if ( !read )
		return false;

	m_0x19c = m_0xd8.fn_006ed100() / 8;
	m_0x178.fn_006ed020( m_0xd8.fn_006ed400( m_0x198 ) );
	m_0x1a1 = true;
	return true;
}

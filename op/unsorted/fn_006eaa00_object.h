#pragma once

class fn_006eaa30_string;

// HYPOTHESIS: a number held as 32-bit words, the lowest first; only these members are known. The
// byte at +0x1c is taken as a flag that leaves out the leading zero byte.
// HYPOTHESIS: the four words at +0x04 are its own storage, m_18 the words it has room for and m_1a
// the words in use.
struct fn_006eaa00_object
{
	char m_00[0x4];
	unsigned long m_04[4];
	unsigned long* m_14;
	unsigned short m_18;
	unsigned short m_1a;
	char m_1c;

	void fn_006eac10( int size, const unsigned long* from, int used );
	void fn_006eac90();
	int fn_006ead60( fn_006eaa30_string& bytes ) const;
	void fn_006eaf60( const fn_006eaa30_string& bytes );
};

//	ProjectivePoint.h: the 0x34-byte element of the vector copies at 0x0067bfc0 and 0x0067c000.
//	Moved from unsorted/fn_0067BFC0.cpp so unsorted/fn_0067C000.cpp can read it.

#ifndef ProjectivePoint_h
#define ProjectivePoint_h 1

// HYPOTHESIS: the elements are the 0x34 bytes the symbol table's name for 0x0067c520 gives
// (CryptoPP::ProjectivePoint); only the size is used.
namespace CryptoPP { struct ProjectivePoint
	{
		char	m_pad[0x34];
	};
}

#endif	// ProjectivePoint_h

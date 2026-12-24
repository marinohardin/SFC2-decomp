// Unit:      unsorted/fn_0067BFC0.cpp
// Functions: 0x0067bfc0 to 0x0067bfc0, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the elements are the 0x34 bytes the symbol table's name for 0x0067c520 gives
// (CryptoPP::ProjectivePoint); only the size is used. This copies a range into raw storage.
namespace CryptoPP { struct ProjectivePoint
	{
		char	m_pad[0x34];
	};
}

struct fn_0067bfc0_vector
{
	CryptoPP::ProjectivePoint* fn_0067bfc0( CryptoPP::ProjectivePoint* first, CryptoPP::ProjectivePoint* last,
		CryptoPP::ProjectivePoint* dest );
};

// The out-of-line element copy construction 0x0067c520 (the library's _Construct).
namespace std {
void _Construct( CryptoPP::ProjectivePoint* dest, const CryptoPP::ProjectivePoint& src );
}

// FUNCTION: STARFLEETOP 0x0067bfc0
CryptoPP::ProjectivePoint* fn_0067bfc0_vector::fn_0067bfc0( CryptoPP::ProjectivePoint* first,
	CryptoPP::ProjectivePoint* last, CryptoPP::ProjectivePoint* dest )
{
	for( ; first != last; ++first, ++dest )
		std::_Construct( dest, *first );
	return dest;
}

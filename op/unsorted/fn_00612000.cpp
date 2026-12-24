// Unit:      unsorted/fn_00612000.cpp
// Functions: 0x0061233e to 0x00612e70, 30 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <memory>
#include <vector>
#include "unsorted/Integer.h"

// The element copy construction 0x00613d40 (the library's _Construct).
namespace std
{
template<> void _Construct( CryptoPP::Integer* _P, const CryptoPP::Integer& _V );
};

// HYPOTHESIS: the library vector's _Ucopy(first, last, dest) for CryptoPP::Integer, as for
// 0x006791d0; written as a member of a placeholder class.
struct fn_00612b10_vector
{
	CryptoPP::Integer* fn_00612b10( CryptoPP::Integer* first, CryptoPP::Integer* last, CryptoPP::Integer* dest );
};

// HYPOTHESIS: the same helper for a 0x10-byte element copied by 0x00613d90; its type is unknown.
struct fn_00612b50_vector
{
	struct entry
	{
		char	m_pad[0x10];
	};

	entry* fn_00612b50( entry* first, entry* last, entry* dest );
};

// HYPOTHESIS: the same helper for a 0xc-byte element copied by 0x00613e50; its type is unknown.
struct fn_00612be0_vector
{
	struct entry
	{
		char	m_pad[0xc];
	};

	entry* fn_00612be0( entry* first, entry* last, entry* dest );
};

// HYPOTHESIS: the owner of a vector of 0xc-byte elements at its start; only its capacity is read.
class fn_00612b90_Owner
{
public:
	int fn_00612b90();

	std::vector<fn_00612be0_vector::entry> field_0;
};

void fn_00613d90( fn_00612b50_vector::entry* dest, fn_00612b50_vector::entry* src );
void fn_00613e50( fn_00612be0_vector::entry* dest, fn_00612be0_vector::entry* src );

// FUNCTION: STARFLEETOP 0x00612b10
CryptoPP::Integer* fn_00612b10_vector::fn_00612b10( CryptoPP::Integer* first, CryptoPP::Integer* last, CryptoPP::Integer* dest )
{
	for( ; first != last; ++first, ++dest )
		std::_Construct( dest, *first );
	return dest;
}

// FUNCTION: STARFLEETOP 0x00612b50
fn_00612b50_vector::entry* fn_00612b50_vector::fn_00612b50( entry* first, entry* last, entry* dest )
{
	for( ; first != last; ++first, ++dest )
		fn_00613d90( dest, first );
	return dest;
}

// FUNCTION: STARFLEETOP 0x00612b90
int fn_00612b90_Owner::fn_00612b90()
{
	return field_0.capacity();
}

// FUNCTION: STARFLEETOP 0x00612be0
fn_00612be0_vector::entry* fn_00612be0_vector::fn_00612be0( entry* first, entry* last, entry* dest )
{
	for( ; first != last; ++first, ++dest )
		fn_00613e50( dest, first );
	return dest;
}

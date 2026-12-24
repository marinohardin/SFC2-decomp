//	fn_0055beb5_elem.h: the value of the tree that 0x0055be5b constructs into.
// Evidence:  its constructors (original class unknown)

#ifndef fn_0055beb5_elem_h
#define fn_0055beb5_elem_h 1

#include <string>
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: a (tID, std::string) pair, the value of the map from tID to string. The symbol
// table names both constructors nDatabase::tID::tID.
struct fn_0055beb5_elem
{
	nDatabase::tID first;
	std::string second;
	// 0x0055beb5, the copy constructor.
	fn_0055beb5_elem( const fn_0055beb5_elem& source );
	// 0x0055c0d0.
	fn_0055beb5_elem( const nDatabase::tID& a, const std::string& b );
};

#endif // fn_0055beb5_elem_h

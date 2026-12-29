// Unit:      unsorted/fn_00532000.cpp
// Functions: 0x005320ae to 0x005320b3, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define FN_0052A11F_OBJECT_DESTRUCTOR	// MATCH-ONLY: the by-value argument is destroyed here
#include <set>

#include "unsorted/fn_00533ce4_map.h"
#include "unsorted/fn_0052a30b_elem.h"
#include "unsorted/tObject_00529e0f.h"
#include "unsorted/fn_0052a11f_object.h"

// The tree's destructor is claimed in unsorted/fn_0052A000.cpp (0x0052a30b).
template<> std::_Tree<fn_0052a30b_elem, fn_0052a30b_elem, std::set<fn_0052a30b_elem>::_Kfn, std::less<fn_0052a30b_elem>, std::allocator<fn_0052a30b_elem> >::~_Tree();

// HYPOTHESIS: the set's compiler-made destructor, a jump to the tree's.
// FUNCTION: STARFLEETOP 0x005320ae ??1?$set@Vfn_0052a30b_elem@@U?$less@Vfn_0052a30b_elem@@@std@@V?$allocator@Vfn_0052a30b_elem@@@3@@std@@QAE@XZ

// MATCH-ONLY: deleting an array takes the destructor's address, so VC6 emits it out of line.
void fn_emit_005320ae( std::set<fn_0052a30b_elem>* a ) { delete[] a; }

// HYPOTHESIS: the two sets are maps keyed by a map code's character, as in the constructor
// (0x00531932).
#define mTypes( a ) ( *(std::map<char, int>*)&( a ).m_00 )
#define mNames( a ) ( *(std::map<char, std::string>*)&( a ).m_14 )

// Takes the other's entry for every code; each code from 'g' to 'z' takes its capital's.
// FUNCTION: STARFLEETOP 0x005320b3
void tObject_00529e0f::fn_005320b3( fn_0052a11f_object other )
{
	mTypes( *this )['G'] = mTypes( other )['G'];
	mTypes( *this )['H'] = mTypes( other )['H'];
	mTypes( *this )['I'] = mTypes( other )['I'];
	mTypes( *this )['J'] = mTypes( other )['J'];
	mTypes( *this )['K'] = mTypes( other )['K'];
	mTypes( *this )['L'] = mTypes( other )['L'];
	mTypes( *this )['M'] = mTypes( other )['M'];
	mTypes( *this )['N'] = mTypes( other )['N'];
	mTypes( *this )['O'] = mTypes( other )['O'];
	mTypes( *this )['P'] = mTypes( other )['P'];
	mTypes( *this )['Q'] = mTypes( other )['Q'];
	mTypes( *this )['R'] = mTypes( other )['R'];
	mTypes( *this )['S'] = mTypes( other )['S'];
	mTypes( *this )['T'] = mTypes( other )['T'];
	mTypes( *this )['U'] = mTypes( other )['U'];
	mTypes( *this )['V'] = mTypes( other )['V'];
	mTypes( *this )['W'] = mTypes( other )['W'];
	mTypes( *this )['X'] = mTypes( other )['X'];
	mTypes( *this )['Y'] = mTypes( other )['Y'];
	mTypes( *this )['Z'] = mTypes( other )['Z'];
	mTypes( *this )['g'] = mTypes( other )['G'];
	mTypes( *this )['h'] = mTypes( other )['H'];
	mTypes( *this )['i'] = mTypes( other )['I'];
	mTypes( *this )['j'] = mTypes( other )['J'];
	mTypes( *this )['k'] = mTypes( other )['K'];
	mTypes( *this )['l'] = mTypes( other )['L'];
	mTypes( *this )['m'] = mTypes( other )['M'];
	mTypes( *this )['n'] = mTypes( other )['N'];
	mTypes( *this )['o'] = mTypes( other )['O'];
	mTypes( *this )['p'] = mTypes( other )['P'];
	mTypes( *this )['q'] = mTypes( other )['Q'];
	mTypes( *this )['r'] = mTypes( other )['R'];
	mTypes( *this )['s'] = mTypes( other )['S'];
	mTypes( *this )['t'] = mTypes( other )['T'];
	mTypes( *this )['u'] = mTypes( other )['U'];
	mTypes( *this )['v'] = mTypes( other )['V'];
	mTypes( *this )['w'] = mTypes( other )['W'];
	mTypes( *this )['x'] = mTypes( other )['X'];
	mTypes( *this )['y'] = mTypes( other )['Y'];
	mTypes( *this )['z'] = mTypes( other )['Z'];
	mTypes( *this )['0'] = mTypes( other )['0'];
	mTypes( *this )['1'] = mTypes( other )['1'];
	mTypes( *this )['2'] = mTypes( other )['2'];
	mTypes( *this )['3'] = mTypes( other )['3'];
	mTypes( *this )['4'] = mTypes( other )['4'];
	mTypes( *this )['5'] = mTypes( other )['5'];
	mTypes( *this )['6'] = mTypes( other )['6'];
	mTypes( *this )['7'] = mTypes( other )['7'];
	mTypes( *this )['8'] = mTypes( other )['8'];
	mTypes( *this )['9'] = mTypes( other )['9'];
	mTypes( *this )['@'] = mTypes( other )['@'];
	mTypes( *this )['('] = mTypes( other )['('];
	mTypes( *this )[')'] = mTypes( other )[')'];
	mTypes( *this )['!'] = mTypes( other )['!'];
	mTypes( *this )['['] = mTypes( other )['['];
	mTypes( *this )[']'] = mTypes( other )[']'];
	mTypes( *this )['*'] = mTypes( other )['*'];
	mTypes( *this )[':'] = mTypes( other )[':'];
	mTypes( *this )[','] = mTypes( other )[','];
	mTypes( *this )['&'] = mTypes( other )['&'];
	mTypes( *this )['?'] = mTypes( other )['?'];
	mTypes( *this )['<'] = mTypes( other )['<'];
	mTypes( *this )['>'] = mTypes( other )['>'];
	mTypes( *this )['%'] = mTypes( other )['%'];
	mTypes( *this )['$'] = mTypes( other )['$'];
	mTypes( *this )['^'] = mTypes( other )['^'];
	mTypes( *this )['#'] = mTypes( other )['#'];
	mTypes( *this )['~'] = mTypes( other )['~'];
	mTypes( *this )['a'] = mTypes( other )['a'];
	mTypes( *this )['A'] = mTypes( other )['A'];
	mTypes( *this )['b'] = mTypes( other )['b'];
	mTypes( *this )['B'] = mTypes( other )['B'];
	mTypes( *this )['c'] = mTypes( other )['c'];
	mTypes( *this )['C'] = mTypes( other )['C'];
	mTypes( *this )['d'] = mTypes( other )['d'];
	mTypes( *this )['D'] = mTypes( other )['D'];
	mTypes( *this )['e'] = mTypes( other )['e'];
	mTypes( *this )['E'] = mTypes( other )['E'];
	mTypes( *this )['f'] = mTypes( other )['f'];

	mNames( *this )['G'] = mNames( other )['G'];
	mNames( *this )['H'] = mNames( other )['H'];
	mNames( *this )['I'] = mNames( other )['I'];
	mNames( *this )['J'] = mNames( other )['J'];
	mNames( *this )['K'] = mNames( other )['K'];
	mNames( *this )['L'] = mNames( other )['L'];
	mNames( *this )['M'] = mNames( other )['M'];
	mNames( *this )['N'] = mNames( other )['N'];
	mNames( *this )['O'] = mNames( other )['O'];
	mNames( *this )['P'] = mNames( other )['P'];
	mNames( *this )['Q'] = mNames( other )['Q'];
	mNames( *this )['R'] = mNames( other )['R'];
	mNames( *this )['S'] = mNames( other )['S'];
	mNames( *this )['T'] = mNames( other )['T'];
	mNames( *this )['U'] = mNames( other )['U'];
	mNames( *this )['V'] = mNames( other )['V'];
	mNames( *this )['W'] = mNames( other )['W'];
	mNames( *this )['X'] = mNames( other )['X'];
	mNames( *this )['Y'] = mNames( other )['Y'];
	mNames( *this )['Z'] = mNames( other )['Z'];
	mNames( *this )['g'] = mNames( other )['G'];
	mNames( *this )['h'] = mNames( other )['H'];
	mNames( *this )['i'] = mNames( other )['I'];
	mNames( *this )['j'] = mNames( other )['J'];
	mNames( *this )['k'] = mNames( other )['K'];
	mNames( *this )['l'] = mNames( other )['L'];
	mNames( *this )['m'] = mNames( other )['M'];
	mNames( *this )['n'] = mNames( other )['N'];
	mNames( *this )['o'] = mNames( other )['O'];
	mNames( *this )['p'] = mNames( other )['P'];
	mNames( *this )['q'] = mNames( other )['Q'];
	mNames( *this )['r'] = mNames( other )['R'];
	mNames( *this )['s'] = mNames( other )['S'];
	mNames( *this )['t'] = mNames( other )['T'];
	mNames( *this )['u'] = mNames( other )['U'];
	mNames( *this )['v'] = mNames( other )['V'];
	mNames( *this )['w'] = mNames( other )['W'];
	mNames( *this )['x'] = mNames( other )['X'];
	mNames( *this )['y'] = mNames( other )['Y'];
	mNames( *this )['z'] = mNames( other )['Z'];
	mNames( *this )['0'] = mNames( other )['0'];
	mNames( *this )['1'] = mNames( other )['1'];
	mNames( *this )['2'] = mNames( other )['2'];
	mNames( *this )['3'] = mNames( other )['3'];
	mNames( *this )['4'] = mNames( other )['4'];
	mNames( *this )['5'] = mNames( other )['5'];
	mNames( *this )['6'] = mNames( other )['6'];
	mNames( *this )['7'] = mNames( other )['7'];
	mNames( *this )['8'] = mNames( other )['8'];
	mNames( *this )['9'] = mNames( other )['9'];
	mNames( *this )['@'] = mNames( other )['@'];
	mNames( *this )['('] = mNames( other )['('];
	mNames( *this )[')'] = mNames( other )[')'];
	mNames( *this )['!'] = mNames( other )['!'];
	mNames( *this )['['] = mNames( other )['['];
	mNames( *this )[']'] = mNames( other )[']'];
	mNames( *this )['*'] = mNames( other )['*'];
	mNames( *this )[':'] = mNames( other )[':'];
	mNames( *this )[','] = mNames( other )[','];
	mNames( *this )['&'] = mNames( other )['&'];
	mNames( *this )['?'] = mNames( other )['?'];
	mNames( *this )['<'] = mNames( other )['<'];
	mNames( *this )['>'] = mNames( other )['>'];
	mNames( *this )['%'] = mNames( other )['%'];
	mNames( *this )['$'] = mNames( other )['$'];
	mNames( *this )['^'] = mNames( other )['^'];
	mNames( *this )['#'] = mNames( other )['#'];
	mNames( *this )['~'] = mNames( other )['~'];
	mNames( *this )['a'] = mNames( other )['a'];
	mNames( *this )['A'] = mNames( other )['A'];
	mNames( *this )['b'] = mNames( other )['b'];
	mNames( *this )['B'] = mNames( other )['B'];
	mNames( *this )['c'] = mNames( other )['c'];
	mNames( *this )['C'] = mNames( other )['C'];
	mNames( *this )['d'] = mNames( other )['d'];
	mNames( *this )['D'] = mNames( other )['D'];
	mNames( *this )['e'] = mNames( other )['e'];
	mNames( *this )['E'] = mNames( other )['E'];
	mNames( *this )['f'] = mNames( other )['f'];
}

#undef mTypes
#undef mNames

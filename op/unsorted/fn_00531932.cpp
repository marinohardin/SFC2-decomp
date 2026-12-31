// Unit:      unsorted/fn_00531932.cpp
// Functions: 0x00531932 to 0x00531932, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_ASSIGN_CHARS	// MATCH-ONLY: assign( const char*, n ) of basic_string is called, never emitted here
#include <stdlib.h>
#include <map>
#include <string>
#include "unsorted/fn_00533ce4_map.h"
#include "unsorted/fn_005bc3de_tree.h"
#include "unsorted/tObject_00529e0f.h"

// The library members the constructor calls, claimed in unsorted/fn_00533000.cpp.
// MATCH-ONLY: whole classes, since VC6 emits or expands a member the library defines in its class
// even where a specialization of that member is declared, and with it copies of the tree's insert
// and rotations. The third tree is the one unsorted/fn_005fb14e_tree.h names fn_0055dd78_tree.
struct fn_0055dd78_less : public std::less<std::string> {};
namespace std
{
// The two maps keyed by a character are in unsorted/fn_00533ce4_map.h; empty lines keep the line numbers.









template<> class map<string, int, fn_0055dd78_less, allocator<int> >
{
public:
	struct _Kfn;
};
template<> class _Tree<string, pair<const string, int>, map<string, int, fn_0055dd78_less, allocator<int> >::_Kfn, fn_0055dd78_less, allocator<int> >
{
public:
	_Tree( const fn_0055dd78_less& _Parg, bool _Marg, const allocator<int>& _Al );	// 0x00533da0
};
}
typedef std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int, fn_0055dd78_less>::_Kfn, fn_0055dd78_less, std::allocator<int> > fn_0055dd78_tree;

// MATCH-ONLY: the first tree's out-of-line constructor is 0x005bc3de, shared by every tree of this
// layout and claimed as fn_005bc3de_tree's, so this calls it.
template<> inline std::_Tree<fn_0052a2d3_elem, fn_0052a2d3_elem, std::set<fn_0052a2d3_elem>::_Kfn, std::less<fn_0052a2d3_elem>, std::allocator<fn_0052a2d3_elem> >::_Tree( const std::less<fn_0052a2d3_elem>& _Parg, bool _Marg, const std::allocator<fn_0052a2d3_elem>& _Al )
{
	( (fn_005bc3de_tree*)this )->fn_005bc3de_tree::fn_005bc3de_tree(
		*(const fn_005bc3de_tree::_Pr*)&_Parg, _Marg, *(const fn_005bc3de_tree::_A*)&_Al );
}

// MATCH-ONLY: the second tree's, by the name 0x00533da0 is claimed with.
inline fn_0052a30b_set::fn_0052a30b_set()
{
	( (fn_0055dd78_tree*)this )->fn_0055dd78_tree::_Tree( fn_0055dd78_less(), false, std::allocator<int>() );
}

// The names of the ten digits' entries.
extern const char g_0083b388[];
extern const char g_0083b390[];
extern const char g_0083b394[];
extern const char g_0083b398[];
extern const char g_0083b39c[];
extern const char g_0083b3a0[];
extern const char g_0083b3a4[];
extern const char g_0083b3a8[];
extern const char g_0083b3ac[];
extern const char g_0083b3b0[];

// HYPOTHESIS: the two sets are maps keyed by a map code's character: the first holds the group
// that 0x00533b80 returns for the character, the second a name for each digit.
#define mTypes ( *(std::map<char, int>*)&m_00 )
#define mNames ( *(std::map<char, std::string>*)&m_14 )

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x00531926
void fn_00531926()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x00531932
tObject_00529e0f::tObject_00529e0f()
{
	mTypes['G'] = 0;
	mTypes['H'] = 0;
	mTypes['I'] = 0;
	mTypes['J'] = 0;
	mTypes['K'] = 0;
	mTypes['L'] = 0;
	mTypes['M'] = 0;
	mTypes['N'] = 0;
	mTypes['O'] = 0;
	mTypes['P'] = 0;
	mTypes['Q'] = 0;
	mTypes['R'] = 0;
	mTypes['S'] = 0;
	mTypes['T'] = 0;
	mTypes['U'] = 0;
	mTypes['V'] = 0;
	mTypes['W'] = 0;
	mTypes['X'] = 0;
	mTypes['Y'] = 0;
	mTypes['Z'] = 0;
	mTypes['g'] = 0;
	mTypes['h'] = 0;
	mTypes['i'] = 0;
	mTypes['j'] = 0;
	mTypes['k'] = 0;
	mTypes['l'] = 0;
	mTypes['m'] = 0;
	mTypes['n'] = 0;
	mTypes['o'] = 0;
	mTypes['p'] = 0;
	mTypes['q'] = 0;
	mTypes['r'] = 0;
	mTypes['s'] = 0;
	mTypes['t'] = 0;
	mTypes['u'] = 0;
	mTypes['v'] = 0;
	mTypes['w'] = 0;
	mTypes['x'] = 0;
	mTypes['y'] = 0;
	mTypes['z'] = 0;
	mTypes['0'] = 8;
	mTypes['1'] = 8;
	mTypes['2'] = 8;
	mTypes['3'] = 8;
	mTypes['4'] = 8;
	mTypes['5'] = 8;
	mTypes['6'] = 8;
	mTypes['7'] = 8;
	mTypes['8'] = 8;
	mTypes['9'] = 8;
	mTypes['@'] = 8;
	mTypes['('] = 7;
	mTypes[')'] = 7;
	mTypes['!'] = 7;
	mTypes['['] = 9;
	mTypes[']'] = 9;
	mTypes['*'] = 9;
	mTypes[':'] = 2;
	mTypes[','] = 2;
	mTypes['&'] = 1;
	mTypes['?'] = 1;
	mTypes['<'] = 10;
	mTypes['>'] = 10;
	mTypes['%'] = 6;
	mTypes['$'] = 3;
	mTypes['^'] = 4;
	mTypes['#'] = 11;
	mTypes['~'] = 5;
	mTypes['{'] = 21;
	mTypes['a'] = 9;
	mTypes['A'] = 9;
	mTypes['b'] = 2;
	mTypes['B'] = 2;
	mTypes['c'] = 1;
	mTypes['C'] = 1;
	mTypes['d'] = 10;
	mTypes['D'] = 10;
	mTypes['e'] = 3;
	mTypes['E'] = 6;
	mTypes['f'] = 4;

	mNames['0'] = g_0083b388;
	mNames['1'] = g_0083b3b0;
	mNames['2'] = g_0083b3ac;
	mNames['3'] = g_0083b3a8;
	mNames['4'] = g_0083b3a4;
	mNames['5'] = g_0083b3a0;
	mNames['6'] = g_0083b39c;
	mNames['7'] = g_0083b398;
	mNames['8'] = g_0083b394;
	mNames['9'] = g_0083b390;
}

#undef mTypes
#undef mNames

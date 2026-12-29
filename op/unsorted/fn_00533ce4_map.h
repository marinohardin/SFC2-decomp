//	fn_00533ce4_map.h: the two maps keyed by a character that tObject_00529e0f's functions fill, with
//	the members claimed in unsorted/fn_00533000.cpp declared only.
// Evidence:  calls (original file unknown)

#ifndef fn_00533ce4_map_h
#define fn_00533ce4_map_h 1

#include <map>
#include <string>

// MATCH-ONLY: whole classes, since VC6 emits or expands a member the library defines in its class
// even where a specialization of that member is declared.
namespace std
{
template<> class map<char, int, less<char>, allocator<int> >
{
public:
	int& operator[]( const char& _Kv );	// 0x00533ce4
};
template<> class map<char, string, less<char>, allocator<string> >
{
public:
	string& operator[]( const char& _Kv );	// 0x00533d0d
};
}

#endif

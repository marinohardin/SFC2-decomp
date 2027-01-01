// Unit:      unsorted/fn_0040A000.cpp
// Functions: 0x0040a5f5 to 0x0040a9ca, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <string.h>

#include "unsorted/fn_0040233b_Object.h"
#include "unsorted/fn_0040a5f5_Object.h"
#include "unsorted/fn_0040a621_List.h"
#include "unsorted/tValueBase.h"

class tMetaClientMapQueue;
extern tMetaClientMapQueue g_008930f8;	// HYPOTHESIS: 0x0040a621 calls 0x0040233b on it
extern long g_0083bb28;	// what a tObfuscatedNumber adds to its value
int fn_0040f9ea(char *a, char *b);
int __stdcall fn_00408320(char *name, char **names, int count, int defaultIndex);
extern char* g_0083d2a0[];
extern char* g_0083d350[];
extern char* g_0083d370[];
extern char* g_0083d3c4[];
extern char* g_0083e2ec[];
extern char* g_00841ddc[];
extern char* g_00842038[];

// HYPOTHESIS: the owner is unknown; it holds an array of strings at +0x66c.
class fn_0040a941_owner
{
public:
	void fn_0040a941(short a1, std::string a2);
	std::string fn_0040a98a(short a1);

	char	pad00[0x66c];
	std::string	m_66c[1];
};

#include "unsorted/fn_0040a6c3_owner.h"
#include "unsorted/fn_00406c05_Source.h"
// MATCH-ONLY: the library's string constructor, specialized inline so that it is claimed here;
// defined at the end of the file.
template<> inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string(const char* _S, const std::allocator<char>& _Al);



// HYPOTHESIS: a tValue<long> sits at +0xd8 (field_0xf0 is its value), followed by an
// obfuscated copy at +0xf4.
// FUNCTION: STARFLEETOP 0x0040a5f5
void fn_0040a5f5_Object::fn_0040a5f5(int a)
{
	*(tValue<long> *)((char *)this + 0xd8) = a;
	*(long *)((char *)this + 0xf4) = g_0083bb28 + a;
}

// 0x0040a9ca, the string constructor it calls, is at the end.
// FUNCTION: STARFLEETOP 0x0040a621
bool fn_0040a621_List::dc_FindShipSpecs(const char *name, tShipSpecs *specs)
{
	if (!name)
		return false;
	if (!strlen(name))
		return false;
	for (tShipSpecs *p = (tShipSpecs *)vfunction3(); p; p = (tShipSpecs *)mGetNextListMember(p))
	{
		if (!fn_0040f9ea(p->m_14, (char *)name))
		{
			specs->fn_00408bc8((fn_004082c3_Source *)p);
			return true;
		}
	}
	return ((fn_0040233b_Object *)&g_008930f8)->fn_0040233b(name, (int)specs);
}

// FUNCTION: STARFLEETOP 0x0040a699
fn_00402452_Record *fn_0040a621_List::dc_GetSpecsAt(int index)
{
	if (!index)
		return (fn_00402452_Record *)vfunction3();
	tListMember *p = (tListMember *)vfunction3();
	for (; index > 0; index--)
		p = mGetNextListMember(p);
	return (fn_00402452_Record *)p;
}

// FUNCTION: STARFLEETOP 0x0040a6c3
void fn_0040a6c3_owner::fn_0040a6c3(int a1)
{
	m_10 = a1;
}

// Copies the name of each entry that matches both numbers into the next element of the buffer.
// FUNCTION: STARFLEETOP 0x0040a6cd
int fn_0040a621_List::dc_GetNamesOfMatchingSpecs(int a, int b, char *buffer, int maxCount, int elementSize)
{
	int count = 0;
	int length = 0x20;
	if (elementSize < 0x20)
		length = elementSize;
	for (tShipSpecs *p = (tShipSpecs *)vfunction3(); p && count < maxCount; p = (tShipSpecs *)mGetNextListMember(p))
	{
		if (b == p->m_10 && a == p->m_0c)
		{
			strncpy(buffer + count * elementSize, p->m_14, length);
			count++;
		}
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x0040a741
bool fn_00406c05_Source::fn_0040a741(int target, const char* s)
{
	bool result = false;
	int index = fn_00408320((char *)s, g_0083e2ec, 26, -1);
	if (index != -1)
	{
		((tShipSpecs *)target)->m_0c = index;
		result = true;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x0040a76a
bool fn_00406c05_Source::fn_0040a76a(int target, const char* s)
{
	((tShipSpecs *)target)->m_10 = fn_00408320((char *)s, g_0083d2a0, 44, -1);
	return true;
}

// FUNCTION: STARFLEETOP 0x0040a788
bool fn_00406c05_Source::fn_0040a788(int target, const char* s)
{
	bool result = false;
	int index = fn_00408320((char *)s, g_0083d370, 20, -1);
	if (index != -1)
	{
		((tShipSpecs *)target)->m_34 = index;
		result = true;
	}
	else
	{
		((tShipSpecs *)target)->m_34 = -1;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x0040a7bb
bool fn_00406c05_Source::fn_0040a7bb(int target, const char* s)
{
	((tShipSpecs *)target)->m_378 = fn_00408320((char *)s, g_0083d350, 8, -1);
	return true;
}

// FUNCTION: STARFLEETOP 0x0040a7dc
bool fn_00406c05_Source::fn_0040a7dc(int target, const char* s)
{
	((tShipSpecs *)target)->m_380 = fn_00408320((char *)s, g_0083d3c4, 9, -1);
	return true;
}

// Half of the number goes to each of the two shields named; shields are counted from 1.
// FUNCTION: STARFLEETOP 0x0040a7fd
bool fn_00406c05_Source::fn_0040a7fd(int target, const char* s, int first, int second)
{
	int value = fn_00408365(s, 0) / 2;
	if (first > 0)
		((tShipSpecs *)target)->m_3ac[first - 1] = value;
	if (second > 0)
		((tShipSpecs *)target)->m_3ac[second - 1] = value;
	return true;
}

// HYPOTHESIS: the target is not used; the number is kept on the parsing object itself.
// FUNCTION: STARFLEETOP 0x0040a834
bool fn_00406c05_Source::fn_0040a834(int target, const char* s)
{
	m_1c = fn_00408365(s, 0);
	return true;
}

// HYPOTHESIS: the target and the last argument are not used; both numbers stay on the parsing object.
// FUNCTION: STARFLEETOP 0x0040a84b
bool fn_00406c05_Source::fn_0040a84b(int target, const char* s, int value, int unused)
{
	m_24 = fn_00408320((char *)s, g_00841ddc, 54, -1);
	m_20 = value;
	return true;
}

// Writes the number, weapon and arc held on the parsing object to that weapon's entry; weapons
// are counted from 1.
// FUNCTION: STARFLEETOP 0x0040a870
bool fn_00406c05_Source::fn_0040a870(int target, const char* s)
{
	m_28 = fn_00408320((char *)s, g_00842038, 48, -1);
	((tShipSpecs *)target)->m_3c8[m_20 - 1].m00 = m_1c;
	((tShipSpecs *)target)->m_3c8[m_20 - 1].m04 = m_24;
	((tShipSpecs *)target)->m_3c8[m_20 - 1].m08 = m_28;
	return true;
}

// HYPOTHESIS: the last argument is not used.
// FUNCTION: STARFLEETOP 0x0040a8c1
bool fn_00406c05_Source::fn_0040a8c1(int target, const char* s, int bay, int unused)
{
	((tShipSpecs *)target)->m_5a4[bay] = fn_00408365(s, 0);
	return true;
}

// HYPOTHESIS: the last argument is not used; 0x00406add is given this function's address.
// FUNCTION: STARFLEETOP 0x0040a8e0
bool __stdcall fn_0040a8e0(fn_0040a941_owner *owner, const char *name, short index, int unused)
{
	owner->fn_0040a941(index, name);
	return true;
}

// FUNCTION: STARFLEETOP 0x0040a921
bool fn_00406c05_Source::fn_0040a921(int target, const char* s)
{
	int value = fn_00408365(s, 0);
	((tShipSpecs *)target)->m_5d0 = value;
	((tShipSpecs *)target)->m_5d4 = value;
	return true;
}

// FUNCTION: STARFLEETOP 0x0040a941
void fn_0040a941_owner::fn_0040a941(short a1, std::string a2)
{
	m_66c[a1].assign( a2 );
}

// FUNCTION: STARFLEETOP 0x0040a98a
std::string fn_0040a941_owner::fn_0040a98a(short a1)
{
	return m_66c[a1];
}

// The library's string constructor from a C string.
// FUNCTION: STARFLEETOP 0x0040a9ca
template<> inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string(const char* _S, const std::allocator<char>& _Al)
    : allocator(_Al)
{
    _Tidy(), assign(_S);
}

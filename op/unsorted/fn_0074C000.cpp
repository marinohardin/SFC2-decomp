// Unit:      unsorted/fn_0074C000.cpp
// Functions: 0x0074c010 to 0x0074c33c, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <ios>
#include <new>

// Evidence: the compiler's own <xiosbase>, which <ios> includes, declares the members below.

extern std::ios_base *g_00c802d4[];
extern unsigned char g_00c802f8[];

// FUNCTION: STARFLEETOP 0x0074c0ee
void std::ios_base::_Callfns(event action)
{
	for (_Fnarray *entry = _Calls; entry; entry = entry->_Next)
		entry->_Pfn(action, *this, entry->_Index);
}

// FUNCTION: STARFLEETOP 0x0074c110
void std::ios_base::_Addstd()
{
	std::_Lockit lock;
	while (_Stdstr < 8 && g_00c802d4[_Stdstr] && g_00c802d4[_Stdstr] != this)
		++_Stdstr;
	g_00c802d4[_Stdstr] = this;
	++g_00c802f8[_Stdstr];
}

// FUNCTION: STARFLEETOP 0x0074c196
void std::ios_base::_Tidy()
{
	_Callfns(erase_event);
	_Iosarray *item = _Arr;
	while (item) {
		_Iosarray *next = item->_Next;
		delete item;
		item = next;
	}
	_Arr = 0;
	_Fnarray *entry = _Calls;
	while (entry) {
		_Fnarray *next = entry->_Next;
		delete entry;
		entry = next;
	}
	_Calls = 0;
}

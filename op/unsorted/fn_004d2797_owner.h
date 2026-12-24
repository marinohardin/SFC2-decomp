//	fn_004d2797_owner.h: the object 0x004d2797 works on, and its map.
// Evidence:  its own functions in fn_004D2000.cpp (original class unknown)

#ifndef fn_004d2797_owner_h
#define fn_004d2797_owner_h 1

#include "unsorted/fn_004d2636_object.h"

// HYPOTHESIS: a map from an id to fn_004d2353_holder* (operator[] is 0x004d2b4c) at +0x14; name unknown.
struct fn_004d2b4c_pair
{
	unsigned long first;
	fn_004d2353_holder* second;
};

struct fn_004d2b4c_node
{
	char m_0x00[0xc];
	fn_004d2b4c_pair m_0x0c;
};

struct fn_004d2b4c_iterator
{
	fn_004d2b4c_node* m_0x00;
};

struct fn_004d2b4c_insert_result
{
	fn_004d2b4c_iterator first;
	bool second;
};

class fn_004d2b4c_map
{
public:
	fn_004d2353_holder*& fn_004d2b4c(const unsigned long& key);
	fn_004d2b4c_insert_result fn_0057f946(const fn_004d2b4c_pair& value);
	char m_0x00[0xc];
};

class fn_004d2797_owner
{
public:
	void fn_004d2797(unsigned long a, const char* text, int b);
	char m_0x00[0x14];
	fn_004d2b4c_map m_0x14;
};

#endif // fn_004d2797_owner_h

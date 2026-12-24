//	fn_004d27fa_owner.h: the object 0x004d27fa works on, and its map.
// Evidence:  its own functions in fn_004D2000.cpp (original class unknown)

#ifndef fn_004d27fa_owner_h
#define fn_004d27fa_owner_h 1

#include "unsorted/fn_004d2636_object.h"

// HYPOTHESIS: a map from string to fn_004d2420_holder* (operator[] is 0x004d2b75) at +0x28; name unknown.
struct fn_004d2b75_pair
{
	inline fn_004d2b75_pair(const fn_004d2238_string& a, fn_004d2420_holder* b);
	fn_004d2238_string first;
	fn_004d2420_holder* second;
};

// MATCH-ONLY: the original inlined the pair constructor into its callers.
inline fn_004d2b75_pair::fn_004d2b75_pair(const fn_004d2238_string& a, fn_004d2420_holder* b) : first(a), second(b)
{
}

struct fn_004d2b75_node
{
	char m_0x00[0xc];
	fn_004d2b75_pair m_0x0c;
};

struct fn_004d2b75_iterator
{
	fn_004d2b75_node* m_0x00;
};

struct fn_004d2b75_insert_result
{
	fn_004d2b75_iterator first;
	bool second;
};

class fn_004d2b75_map
{
public:
	fn_004d2420_holder*& fn_004d2b75(const fn_004d2238_string& key);
	fn_004d2b75_insert_result fn_004d2cca(const fn_004d2b75_pair& value);
	// HYPOTHESIS: the lookup is the map's find (0x005d0e94, called at 0x004d28d8); a node holds its value at +0x1c.
	struct fn_node
	{
		char m_0x00[0x1c];
		fn_004d2420_holder* m_0x1c;
	};
	struct fn_iterator
	{
		fn_iterator() {}
		fn_node* m_0x00;
	};
	fn_iterator fn_005d0e94(const fn_004d2238_string& key);
	char m_0x00[4];
	fn_node* m_0x04; // end node
};

class fn_004d27fa_owner
{
public:
	void fn_004d27fa(const char* text);
	fn_004d2420_holder* fn_004d288f(const char* text);
	char m_0x00[0x28];
	fn_004d2b75_map m_0x28;
	char m_0x30[0x24];
	fn_004d2420_holder m_0x54;
};

#endif // fn_004d27fa_owner_h

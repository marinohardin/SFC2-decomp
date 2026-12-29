//	fn_00524daa_Class.h: the object fn_00426988_Class holds at mdc.
// Evidence:  its destructor 0x00524daa and the allocation in 0x00426bcc (original class unknown)

#ifndef fn_00524daa_Class_h
#define fn_00524daa_Class_h 1

#include <list>
#include "unsorted/fn_005d6a72_list.h"
#include "unsorted/fn_00525b71_elem.h"
#include "unsorted/fn_00525bd0_elem.h"

// The node allocators of the lists below, in unsorted/fn_00525000.cpp.
template<> std::list<fn_00525b71_elem>::_Nodeptr std::list<fn_00525b71_elem>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );
template<> std::list<fn_00525bd0_elem>::_Nodeptr std::list<fn_00525bd0_elem>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );

// MATCH-ONLY: reach the library's protected _Buynode.
class fn_00525bac_access : public std::list<fn_00525b71_elem>
{
public:
	int fn_00525bac_call() { return (int)_Buynode(0, 0); }
};

class fn_00525c0b_access : public std::list<fn_00525bd0_elem>
{
public:
	int fn_00525c0b_call() { return (int)_Buynode(0, 0); }
};

// Defined in unsorted/fn_00520000.cpp; declared here so that it stays a call.
template<> std::list<int>::_Nodeptr std::list<int>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );

// HYPOTHESIS: the lists' elements differ (0x1c bytes, 0x18 bytes and an int) while the exe has one
// destructor for all of them, so each has its own constructor, the library's (the allocator
// copied, an empty head node, no elements), and hands its destruction to 0x005d6a72.
class fn_00525bac_list
{
public:
	fn_00525bac_list(const std::allocator<int>& a = std::allocator<int>())
		: m00(a), m04(((fn_00525bac_access*)this)->fn_00525bac_call()), m08(0)
	{
	}
	~fn_00525bac_list() { ((fn_005d6a72_list*)this)->~fn_005d6a72_list(); }
	std::allocator<int> m00;
	int m04;
	int m08;
};

class fn_00525c0b_list
{
public:
	fn_00525c0b_list(const std::allocator<int>& a = std::allocator<int>())
		: m00(a), m04(((fn_00525c0b_access*)this)->fn_00525c0b_call()), m08(0)
	{
	}
	~fn_00525c0b_list() { ((fn_005d6a72_list*)this)->~fn_005d6a72_list(); }
	std::allocator<int> m00;
	int m04;
	int m08;
};

// MATCH-ONLY: reaches the library's protected _Buynode.
class fn_0052090a_access : public std::list<int>
{
public:
	int fn_0052090a_call() { return (int)_Buynode(0, 0); }
};

class fn_0052090a_list
{
public:
	fn_0052090a_list(const std::allocator<int>& a = std::allocator<int>())
		: m00(a), m04(((fn_0052090a_access*)this)->fn_0052090a_call()), m08(0)
	{
	}
	~fn_0052090a_list() { ((fn_005d6a72_list*)this)->~fn_005d6a72_list(); }
	std::allocator<int> m00;
	int m04;
	int m08;
};

// HYPOTHESIS: a formation: four of the 0x005d6a72 lists at +0, +0xc, +0x18 and +0x54; size 0x64
// from the allocation in fn_00426bcc. The class declares no destructor: 0x00524daa is taken to be
// the compiler's own. The constructor's stores place the members between the lists.
class fn_00524daa_Class
{
public:
	fn_00524daa_Class();
	// HYPOTHESIS: removes the ship with this ID; false when it is not in the formation.
	bool fn_00524ead(int aID);
	// HYPOTHESIS: 0x00524ead passes the ID of the ship that follows a removed leader, and 1.
	void fn_00525001(int aID, int param_2);
	// HYPOTHESIS: adds the ship with this ID and returns its place, or -1 without a captain.
	short fn_00524dfa(int aID);

	fn_00525bac_list m00;
	fn_00525c0b_list m0c;
	fn_0052090a_list m18;
	// HYPOTHESIS: the leader's ID, the first ship added.
	int m24;
	int m28;
	int m2c;
	int m30;
	char pad34[0xc];
	int m40;
	short m44;
	short m46;
	bool m48;
	int m4c;
	short m50;
	bool m52;
	fn_0052090a_list m54;
	short m60;
};

typedef char fn_00524daa_Class_size_check[ sizeof( fn_00524daa_Class ) == 0x64 ? 1 : -1 ];

#endif // fn_00524daa_Class_h

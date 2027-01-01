//	WONAPI__ServerContext.h: the servers an operation of the lobby service may use.
// Evidence:  class (RTTI, vftable 0x007b4a6c; original file unknown)

#ifndef WONAPI__ServerContext_h
#define WONAPI__ServerContext_h 1

#include <windows.h>
#include <list>
#include <functional>
#include "unsorted/tWONMemberCallback.h"
#include "unsorted/fn_005d6b60_tree.h"
#include "unsorted/fn_005e9771_object.h"

// MATCH-ONLY: the library's list destructor, claimed at 0x005d6a72.
template<> std::list<int>::~list();

#include "unsorted/fn_005d6b3c_list.h"

class fn_006cf290_object;

// HYPOTHESIS: a critical section that lives as long as its owner.
class fn_005d5377_section
{
public:
	fn_005d5377_section() { ::InitializeCriticalSection( &field_00 ); }
	~fn_005d5377_section() { ::DeleteCriticalSection( &field_00 ); }

	CRITICAL_SECTION field_00;
};

// HYPOTHESIS: a set or a map (the library's tree): the allocator, the order, the head and nil
// nodes, the multiple-keys flag and the size.
class fn_005d5377_tree
{
public:
	fn_005d5377_tree( const std::allocator<int>& a = std::allocator<int>(),
		const std::less<int>& order = std::less<int>() )
		: field_00( a ), field_01( order ), field_0c( false )
	{
		( (fn_005e9771_object*)this )->fn_005d6e96();
	}
	~fn_005d5377_tree() { ( (fn_005d6b60_tree*)this )->~fn_005d6b60_tree(); }

	std::allocator<int> field_00;
	std::less<int> field_01;
	int field_04;
	int field_08;
	bool field_0c;
	int field_10;
};

// 0x005d4ee3 allocates 0x44 bytes.
namespace WONAPI { class ServerContext : public RefCount
	{
	public:
		ServerContext();	// 0x005d5377
		// HYPOTHESIS: adds one server's address; returns nothing.
		void fn_006de3a0( const fn_006cf290_object& address );

	private:
#ifndef WONAPI_REFCOUNT_COUNT	// MATCH-ONLY: the count, where RefCount is declared without it
		long field_04;
#endif
		bool field_08;
		fn_005d5377_section field_0c;
		fn_005d5377_tree field_24;
		fn_005d6b3c_list field_38;
	};
}

#endif	// WONAPI__ServerContext_h

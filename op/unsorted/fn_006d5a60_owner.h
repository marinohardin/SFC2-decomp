//	fn_006d5a60_owner.h: the class of unsorted/fn_006D5000.cpp that keeps a map of entries with two
//	byte strings under a lock.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006d5a60_owner_h
#define fn_006d5a60_owner_h 1

#include <windows.h>
#include <string>

class tObject_006e3240;

// HYPOTHESIS: the node of a map from a name to an entry with two byte strings; the entry's first
// members are not known.
struct fn_006d5a60_node
{
	fn_006d5a60_node* _Left;
	fn_006d5a60_node* _Parent;
	fn_006d5a60_node* _Right;
	std::wstring name;
	char m_1c[ 0x34 - 0x1c ];
	std::basic_string<unsigned char> field_34;
	std::basic_string<unsigned char> field_44;
	char _Color;
	bool _Isnil;
};

// MATCH-ONLY: the library's iterator, whose step tests for a right child first, as in
// fn_006d5300_iterator.
class fn_006d5a60_iterator
{
public:
	fn_006d5a60_iterator( fn_006d5a60_node* node ) : _Ptr( node ) {}
	fn_006d5a60_node* operator->() const { return _Ptr; }
	bool operator!=( const fn_006d5a60_iterator& other ) const { return _Ptr != other._Ptr; }
	void operator++()
	{
		if ( !_Ptr->_Right->_Isnil )
		{
			fn_006d5a60_node* x = _Ptr->_Right;
			while ( !x->_Left->_Isnil )
				x = x->_Left;
			_Ptr = x;
		}
		else
		{
			fn_006d5a60_node* y;
			while ( _Ptr == ( y = _Ptr->_Parent )->_Right )
				_Ptr = y;
			if ( _Ptr->_Right != y )
				_Ptr = y;
		}
	}

	fn_006d5a60_node* _Ptr;
};

// HYPOTHESIS: a class with a lock and that map. Whether it is the class of the functions above is
// not known; only the lock at +8 is the same.
class fn_006d5a60_owner
{
public:
	void fn_006d5a60( tObject_006e3240& buffer, const std::basic_string<unsigned char>& seed );
	fn_006d5a60_iterator begin() const { return field_94->_Left; }
	fn_006d5a60_iterator end() const { return field_94; }

	char m_00[ 0x8 ];
	CRITICAL_SECTION field_08;
	char m_20[ 0x94 - 0x20 ];
	fn_006d5a60_node* field_94;	// the map's head node
};

#endif	// fn_006d5a60_owner_h

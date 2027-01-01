//	fn_006e9590_tree.h: the tree and the list of a directory operation, shared by fn_006E8000.cpp
//	and fn_006E9000.cpp.
// Evidence:  calls (original names and file unknown)

#ifndef fn_006e9590_tree_h
#define fn_006e9590_tree_h 1

#include <windows.h>
#include <list>
#include <set>

// HYPOTHESIS: the class is not known; this is its scalar deleting destructor, written as a member.
class fn_006e9b10_object
{
public:
	void *fn_006e9b10( unsigned int flags );
	void fn_006e9290();
};

// HYPOTHESIS: the tree's value type is not known; a stand-in of its size (0x1c bytes), whose
// destructor is 0x006e9290.
class fn_006e96a0_elem
{
public:
	~fn_006e96a0_elem() { ((fn_006e9b10_object*)this)->fn_006e9290(); }
	bool operator<( const fn_006e96a0_elem & other ) const { return m_0 < other.m_0; }

	int	m_0;
	char	m_4[0x18];
};

// HYPOTHESIS: as 0x006dcc50, the library's range erase for the same tree.
class fn_006e9590_Tree : public std::set<fn_006e96a0_elem>::_Imp
{
public:
	iterator fn_006e9590( iterator _F, iterator _L );
};

// HYPOTHESIS: a counted object with its count at +4, released through its virtual destructor.
class fn_006e9640_counted
{
public:
	virtual ~fn_006e9640_counted();

	LONG mRefCount;
};

class fn_006e9640_element
{
public:
	static void release( fn_006e9640_counted* object )
	{
		if( InterlockedDecrement( &object->mRefCount ) <= 0 )
			delete object;
	}
	~fn_006e9640_element() { if( m_00 ) release( m_00 ); }

	fn_006e9640_counted* m_00;
};

// HYPOTHESIS: the library's single-element list erase, for a list of those pointers.
class fn_006e9640_list : public std::list<fn_006e9640_element>
{
public:
	iterator fn_006e9640( iterator _P );
};

#endif	// fn_006e9590_tree_h

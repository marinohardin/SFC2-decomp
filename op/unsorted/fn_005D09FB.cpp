// Unit:      unsorted/fn_005D09FB.cpp
// Functions: 0x005d09fb to 0x005d0fb7, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include "unsorted/fn_00402fe2_sstream.h"
#include <string>
#include "unsorted/c_00546027.h"
#include "unsorted/fn_00402d77_Obj.h"
#include "unsorted/fn_0052aad3_Iterator.h"
#include "unsorted/fn_005d0d65_map.h"
#include "unsorted/fn_0055fe12_value.h"
#include "unsorted/fn_005f762d_object.h"
#include "unsorted/fn_005d0e0c_tree.h"
#include "unsorted/fn_004d2b75_map.h"
#include "unsorted/tExtractor.h"
#include "unsorted/tVerification.h"

void fn_0055fde5(fn_0055fe12_value* _P, const fn_0055fe12_value& _V);

// HYPOTHESIS: the operator[] of a map from string to a 4-byte value, whose insert is 0x005d0ed5;
// the map's types beyond that are not known.
struct fn_005d0d65_pair
{
	fn_005d0d65_pair(const std::string& a, int b) : first(a), second(b) {}

	std::string first;
	int second;
};

struct fn_005d0d65_node
{
	char m_0x00[0xc];
	fn_005d0d65_pair m_0x0c;
};

struct fn_005d0fb7_iterator;

struct fn_005d0d65_iterator
{
	fn_005d0d65_iterator(const fn_005d0fb7_iterator& a);
	fn_005d0d65_node* m_0x00;
};

struct fn_005d0d65_result
{
	fn_005d0d65_result(const fn_005d0fb7_iterator& a, bool b);
	fn_005d0d65_iterator first;
	bool second;
};

// HYPOTHESIS: returns a string made from another; the parameter's type is not known.
std::string fn_005d11f8( const std::string& text );

// The string inserter (unsorted/fn_00404000.cpp).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// The copy unsorted/fn_00402000.cpp defines (0x00402d42).
template<> std::vector<std::string>::~vector();

// FUNCTION: STARFLEETOP 0x005d09fb
void tVerification::fn_005d09fb( const std::vector<std::string>& files )
{
	for( std::vector<std::string>::const_iterator file = files.begin(); file != files.end(); ++file )
	{
		tExtractor extractor;
		std::string name = fn_005d11f8( extractor.GetFilenameFromFullPath( *file ) );

		( (fn_005d0d65_map*)&field_0c )->fn_005d0d65( name ) = field_20.CalcFileCRC( *file );
	}
}

// Compares this verification's files with another's and reports each that is missing or differs.
// HYPOTHESIS: the parameters are the other verification and the stream the report goes to; they
// stay ints because 0x005d037d, which passes its own on, is claimed with ints.
// MATCH-ONLY: 0x0055e60f is one folded body, claimed on another class; here it returns the map at
// +0x0c, whose find is 0x005d0e94, claimed on a placeholder class.
// FUNCTION: STARFLEETOP 0x005d0aab
bool tVerification::fn_005d0aab( int a, int b )
{
	typedef std::map<std::string, int, fn_0055dd78_less> tMap;

	c_00427db2* other = (c_00427db2*)a;
	std::stringstream& report = *(std::stringstream*)b;
	bool result = true;
	const tMap& map = *(const tMap*)( (c_00427db2*)this )->fn_0055e60f();

	for( tMap::const_iterator it = map.begin(); it != map.end(); ( (fn_0052aad3_Iterator*)&it )->fn_0052aad3() )
	{
		std::string name = it->first;
		fn_004d2b75_map* entries = (fn_004d2b75_map*)other->fn_0055e60f();
		fn_004d2b75_map::fn_iterator found = entries->fn_005d0e94( name );

		if( (tMap::const_iterator&)found == ( (const tMap*)other->fn_0055e60f() )->end() )
		{
			fn_00404e8a( report, name ) << "| Missing File |" << " ";
			result = false;
		}
		else if( ( (tMap::const_iterator&)found )->second != it->second )
		{
			fn_00404e8a( report, name ) << "| Found Bad CRC |" << " ";
			result = false;
		}
	}

	return result;
}

// Files the CRC of every file of a folder that matches a pattern and is not empty.
// MATCH-ONLY: the cast names the push_back the original calls (0x00402d77), claimed on a
// placeholder class.
// FUNCTION: STARFLEETOP 0x005d0bac
void tVerification::fn_005d0bac( const std::string& param_1, const std::string& param_2 )
{
	std::vector<std::string> files;
	std::stringstream pattern;
	WIN32_FIND_DATAA found;

	fn_00404e8a( fn_00404e8a( pattern, param_1 ) << "\\", param_2 );
	HANDLE find = FindFirstFileA( pattern.str().c_str(), &found );
	bool more = true;

	do
	{
		if( find != INVALID_HANDLE_VALUE && found.nFileSizeLow > 0 )
		{
			std::stringstream name;

			fn_00404e8a( name, param_1 ) << "\\" << found.cFileName;
			( (fn_00402d77_Obj*)&files )->fn_00402d77( name.str() );
		}
		if( !FindNextFileA( find, &found ) )
		{
			if( GetLastError() == ERROR_NO_MORE_FILES || find == INVALID_HANDLE_VALUE )
			{
				more = false;
			}
		}
	}
	while( more && find != INVALID_HANDLE_VALUE );
	FindClose( find );
	fn_005d09fb( files );
}

// FUNCTION: STARFLEETOP 0x005d0d65
int& fn_005d0d65_map::fn_005d0d65(const std::string& key)
{
	fn_005d0d65_result r = fn_005d0ed5(fn_005d0d65_pair(key, 0));
	return r.first.m_0x00->m_0x0c.second;
}









// HYPOTHESIS: the unique-key tree's _Insert of 0x004d2ebe, for a string key; the value is copied
// by 0x0055fde5.
struct fn_005d0fb7_key
{
	int m_0x00;
	int fn_0040651e(const fn_005d0fb7_key& other) const;
};

struct fn_005d0fb7_node
{
	fn_005d0fb7_node* m_0x00;
	fn_005d0fb7_node* m_0x04;
	fn_005d0fb7_node* m_0x08;
	fn_005d0fb7_key m_0x0c;
	char m_0x10[0x10];
	bool m_0x20;
	bool m_0x21;
};

struct fn_005d0fb7_iterator
{
	fn_005d0fb7_iterator() {}
	fn_005d0fb7_iterator(fn_005d0fb7_node* p) : m_0x00(p) {}
	void fn_0042dcfb();
	fn_005d0fb7_node* m_0x00;
};

class fn_005d0fb7_map
{
public:
	fn_005d0fb7_iterator fn_005d0fb7(fn_005d0fb7_node* x, fn_005d0fb7_node* y, fn_005d0fb7_key* value);
	char m_0x00[4];
	fn_005d0fb7_node* m_0x04;
	fn_005d0fb7_node* m_0x08;
	bool m_0x0c;
	int m_0x10;
	void fn_00556fd0(fn_005d0fb7_node* x);
	void fn_00558526(fn_005d0fb7_node* x);
};

// The tree and its destructor (0x005d0dd4) are in unsorted/fn_005d0e0c_tree.h; empty lines keep the line numbers.






































// MATCH-ONLY: never called; it makes the compiler emit the destructor above out of line.
void fn_005d0dd4_use(fn_0055dd78_tree* tree)
{
	tree->~_Tree();
}

// FUNCTION: STARFLEETOP 0x005d0e0c
fn_005d0e0c_tree::iterator fn_005d0e0c_tree::fn_005d0e0c(iterator first, iterator last)
{
	if (m_size == 0 || first.m_node != m_head->left || last.m_node != m_head)
	{
		while (first != last)
			fn_0055dd78(first++);
		return first;
	}
	else
	{
		fn_005d0f7f(m_head->parent);
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return begin();
	}
}

// HYPOTHESIS: the tree's clear, as the library writes it: the range erase over the whole tree.
// FUNCTION: STARFLEETOP 0x005d0e80
void fn_005d0e0c_tree::fn_005d0e80()
{
	fn_005d0e0c( begin(), iterator( m_head ) );
}

inline fn_005d0d65_iterator::fn_005d0d65_iterator(const fn_005d0fb7_iterator& a)
	: m_0x00((fn_005d0d65_node*)a.m_0x00)
{
}

inline fn_005d0d65_result::fn_005d0d65_result(const fn_005d0fb7_iterator& a, bool b)
	: first(a), second(b)
{
}

// HYPOTHESIS: the library's find, over the tree's _Lbound (0x0042dcc6); a node's key is at +0xc.
// FUNCTION: STARFLEETOP 0x005d0e94
fn_004d2b75_map::fn_iterator fn_004d2b75_map::fn_005d0e94(const fn_004d2238_string& key)
{
	fn_iterator p(fn_0042dcc6(key));
	return p.m_0x00 == m_0x04 || key.compare(*(const fn_004d2238_string*)((char*)p.m_0x00 + 0xc)) < 0
		? fn_iterator(m_0x04) : p;
}

// HYPOTHESIS: the unique-key tree's insert, as 0x004d2c20, for a string key.
// FUNCTION: STARFLEETOP 0x005d0ed5
fn_005d0d65_result fn_005d0d65_map::fn_005d0ed5(const fn_005d0d65_pair& value)
{
	fn_005d0fb7_map* tree = (fn_005d0fb7_map*)this;
	fn_005d0fb7_key* key = (fn_005d0fb7_key*)&value;
	fn_005d0fb7_node* x = tree->m_0x04->m_0x04;
	fn_005d0fb7_node* y = tree->m_0x04;
	bool comp = true;
	while (x != tree->m_0x08)
	{
		y = x;
		comp = key->fn_0040651e(x->m_0x0c) < 0;
		x = comp ? x->m_0x00 : x->m_0x08;
	}
	if (tree->m_0x0c)
		return fn_005d0d65_result(tree->fn_005d0fb7(x, y, key), true);
	fn_005d0fb7_iterator j(y);
	if (!comp)
		;
	else if (j.m_0x00 == tree->m_0x04->m_0x00)
		return fn_005d0d65_result(tree->fn_005d0fb7(x, y, key), true);
	else
		j.fn_0042dcfb();
	if (j.m_0x00->m_0x0c.fn_0040651e(*key) < 0)
		return fn_005d0d65_result(tree->fn_005d0fb7(x, y, key), true);
	return fn_005d0d65_result(j, false);
}

// HYPOTHESIS: the tree's recursive erase; the node's value, at +0xc, is destroyed as a pair of a
// string and an int (0x005f762d).
// MATCH-ONLY: fn_005f762d_object stands for that pair, whose implicit destructor VC6 would
// otherwise expand or call in another form.
// FUNCTION: STARFLEETOP 0x005d0f7f
void fn_005d0e0c_tree::fn_005d0f7f(fn_005d0e0c_node* n)
{
	for (fn_005d0e0c_node* p = n; p != m_nil; n = p)
	{
		fn_005d0f7f(p->right);
		p = p->left;
		((fn_005f762d_object*)(n + 1))->~fn_005f762d_object();
		::operator delete(n);
	}
}

// FUNCTION: STARFLEETOP 0x005d0fb7
fn_005d0fb7_iterator fn_005d0fb7_map::fn_005d0fb7(fn_005d0fb7_node* x, fn_005d0fb7_node* y, fn_005d0fb7_key* value)
{
	fn_005d0fb7_node* z = new fn_005d0fb7_node;
	z->m_0x20 = false;
	z->m_0x21 = false;
	z->m_0x04 = y;
	z->m_0x00 = m_0x08;
	z->m_0x08 = m_0x08;
	fn_0055fde5((fn_0055fe12_value*)&z->m_0x0c, *(const fn_0055fe12_value*)value);
	++m_0x10;
	if (y == m_0x04 || x != m_0x08 || value->fn_0040651e(y->m_0x0c) < 0)
	{
		y->m_0x00 = z;
		if (y == m_0x04)
		{
			m_0x04->m_0x04 = z;
			m_0x04->m_0x08 = z;
		}
		else if (y == m_0x04->m_0x00)
			m_0x04->m_0x00 = z;
	}
	else
	{
		y->m_0x08 = z;
		if (y == m_0x04->m_0x08)
			m_0x04->m_0x08 = z;
	}
	for (x = z; x != m_0x04->m_0x04 && !x->m_0x04->m_0x20; )
	{
		if (x->m_0x04 == x->m_0x04->m_0x04->m_0x00)
		{
			y = x->m_0x04->m_0x04->m_0x08;
			if (!y->m_0x20)
			{
				x->m_0x04->m_0x20 = true;
				y->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				x = x->m_0x04->m_0x04;
			}
			else
			{
				if (x == x->m_0x04->m_0x08)
				{
					x = x->m_0x04;
					fn_00556fd0(x);
				}
				x->m_0x04->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				fn_00558526(x->m_0x04->m_0x04);
			}
		}
		else
		{
			y = x->m_0x04->m_0x04->m_0x00;
			if (!y->m_0x20)
			{
				x->m_0x04->m_0x20 = true;
				y->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				x = x->m_0x04->m_0x04;
			}
			else
			{
				if (x == x->m_0x04->m_0x00)
				{
					x = x->m_0x04;
					fn_00558526(x);
				}
				x->m_0x04->m_0x20 = true;
				x->m_0x04->m_0x04->m_0x20 = false;
				fn_00556fd0(x->m_0x04->m_0x04);
			}
		}
	}
	m_0x04->m_0x04->m_0x20 = true;
	return fn_005d0fb7_iterator(z);
}

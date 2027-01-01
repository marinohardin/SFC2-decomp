//	fn_0043463f_vector.h: the library's vector of pointers, for the units built for speed that call its insert (0x0043463f).
// Evidence:  library (STL)

#ifndef fn_0043463f_vector_h
#define fn_0043463f_vector_h 1

#include <vector>

class fn_00534461_entry;

// MATCH-ONLY: the class as an explicit specialization whose insert is declared only. The game kept one
// copy of it, built for size; the library's class would have these units emit a larger one under the
// same name, even where the member is declared as a specialization.
namespace std
{
template<> class vector< fn_00534461_entry* >
{
public:
	typedef fn_00534461_entry** iterator;
	void push_back( fn_00534461_entry* const& _X )
	{
		insert( _Last, _X );
	}
	iterator insert( iterator _P, fn_00534461_entry* const& _X )
	{
		unsigned int _O = _P - _First;
		insert( _P, 1, _X );
		return _First + _O;
	}
	void insert( iterator _P, unsigned int _M, fn_00534461_entry* const& _X );	// 0x0043463f
private:
	allocator< fn_00534461_entry* > _Al;
	iterator _First, _Last, _End;
};
}

#endif	// fn_0043463f_vector_h

//	fn_0058ce20_vector.h: the library's vector of fighter entries, for the units built for speed that call its insert (0x0058ce20).
// Evidence:  library (STL)

#ifndef fn_0058ce20_vector_h
#define fn_0058ce20_vector_h 1

#include <vector>

class fn_0058cb98_elem;

// MATCH-ONLY: the class as an explicit specialization whose insert is declared only. The game kept one
// copy of it, built for size; the library's class would have these units emit a larger one under the
// same name, even where the member is declared as a specialization.
namespace std
{
template<> class vector< fn_0058cb98_elem* >
{
public:
	typedef fn_0058cb98_elem** iterator;
	void push_back( fn_0058cb98_elem* const& _X );
	iterator insert( iterator _P, fn_0058cb98_elem* const& _X )
	{
		unsigned int _O = _P - _First;
		insert( _P, 1, _X );
		return _First + _O;
	}
	void insert( iterator _P, unsigned int _M, fn_0058cb98_elem* const& _X );	// 0x0058ce20
private:
	allocator< fn_0058cb98_elem* > _Al;
	iterator _First, _Last, _End;
};
}

#endif	// fn_0058ce20_vector_h

//	std_deque.h: the original's std::deque, for the headers that hold one as a member
//	(tThreadPool, nDatabase::tDatabase).

#if !defined( std_deque_h )
#define std_deque_h

#include <memory>

// PORT: the game was built with the SDK's replacement STL headers, whose deque keeps a map
// pointer, its size, an offset and a count after the allocator; the compiler's own <deque> has a
// different layout. Only the members the rebuilt units reach are declared; the out-of-line ones are
// the instantiations the game already holds. A unit that has included the compiler's own <deque>
// cannot use this header: unlike OSVersion.h's auto_ptr, the deque's layout is part of its
// holders', so taking the other one would silently move their fields.
#if defined( _DEQUE_ ) || defined( _LIBCPP_DEQUE ) || defined( _GLIBCXX_DEQUE )
#error std_deque.h declares the game's own std::deque; a unit that includes it must not include <deque>
#endif
namespace std
{
	template<class _Ty, class _A>
	class _Deque_val
	{
	protected:
		_Deque_val( _A _Al = _A() )
			: _Alval( _Al )
		{}

		_A _Alval;
	};

	template<class _Ty, class _A = allocator<_Ty> >
	class deque
		: public _Deque_val<_Ty, _A>
	{
	public:
		typedef _Deque_val<_Ty, _A> _Mybase;
		typedef unsigned int size_type;

		deque()
			: _Mybase(), _Map( 0 ), _Mapsize( 0 ), _Offset( 0 ), _Size( 0 )
		{}
		~deque()
		{
			clear();
		}

		bool empty() const
		{
			return ( _Size == 0 );
		}
		size_type size() const
		{
			return _Size;
		}
		_Ty& front()
		{
			size_type block = _Offset / 512;
			size_type index = _Offset - block * 512;
			if( _Mapsize <= block )
			{
				block -= _Mapsize;
			}
			return _Map[block][index];
		}
		void pop_front()
		{
			if( !empty() )
			{
				if( _Mapsize * 512 <= ++_Offset )
				{
					_Offset = 0;
				}
				if( --_Size == 0 )
				{
					_Offset = 0;
				}
			}
		}
		void push_back( const _Ty& _X );
		void pop_back();
		void clear()
		{
			while( !empty() )
			{
				pop_back();
			}
			_Freemap();
		}

	protected:
		void _Freemap();

		_Ty**		_Map;
		size_type	_Mapsize, _Offset, _Size;
	};
};

#endif

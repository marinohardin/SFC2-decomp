//	std_deque.h: the original's std::deque, for the headers that hold one as a member
//	(tThreadPool, nDatabase::tDatabase).

#if !defined( std_deque_h )
#define std_deque_h

#include <iterator>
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

		// The exe holds copies of its operator* and operator== (0x00706010, 0x00706040).
		// Layout: the index at +0, the deque at +4 (0x00703ea0). HYPOTHESIS: the members' names.
		// The base is what the library's algorithms read the value type from.
		class iterator
			: public std::iterator<random_access_iterator_tag, _Ty, ptrdiff_t>
		{
		public:
			iterator( size_type _I, deque<_Ty, _A>* _C )
				: _Idx( _I ), _Cont( _C )
			{}
			_Ty& operator*() const
			{
				size_type block = _Idx / _Blocksize;
				size_type index = _Idx - block * _Blocksize;
				if( _Cont->_Mapsize <= block )
				{
					block -= _Cont->_Mapsize;
				}
				return _Cont->_Map[block][index];
			}
			_Ty* operator->() const
			{
				return ( &**this );
			}
			iterator& operator++()
			{
				++_Idx;
				return *this;
			}
			iterator operator++( int )
			{
				iterator _Tmp = *this;
				++*this;
				return _Tmp;
			}
			iterator& operator--()
			{
				--_Idx;
				return *this;
			}
			iterator& operator+=( ptrdiff_t _N )
			{
				_Idx += _N;
				return *this;
			}
			iterator& operator-=( ptrdiff_t _N )
			{
				return ( *this += -_N );
			}
			iterator operator+( ptrdiff_t _N ) const
			{
				iterator _Tmp = *this;
				return ( _Tmp += _N );
			}
			iterator operator-( ptrdiff_t _N ) const
			{
				iterator _Tmp = *this;
				return ( _Tmp -= _N );
			}
			ptrdiff_t operator-( const iterator& _X ) const
			{
				return ( _Idx - _X._Idx );
			}
			bool operator==( const iterator& _X ) const
			{
				return ( _Cont == _X._Cont && _Idx == _X._Idx );
			}
			bool operator!=( const iterator& _X ) const
			{
				return ( !( *this == _X ) );
			}
			bool operator<( const iterator& _X ) const
			{
				return ( _Idx < _X._Idx );
			}
			bool operator<=( const iterator& _X ) const
			{
				return ( !( _X < *this ) );
			}

		protected:
			enum { _Blocksize = 4096 / sizeof( _Ty ) };

			size_type			_Idx;
			deque<_Ty, _A>*		_Cont;
		};
		friend class iterator;

		iterator begin()
		{
			return iterator( _Offset, this );
		}
		iterator end()
		{
			return iterator( _Offset + _Size, this );
		}

		// PORT: the compiler's own reverse_iterator takes the value type as well; the standard's
		// takes the iterator alone.
#if defined( _MSC_VER ) && _MSC_VER < 1300
		typedef std::reverse_iterator<iterator, _Ty> reverse_iterator;
#else
		typedef std::reverse_iterator<iterator> reverse_iterator;
#endif
		reverse_iterator rbegin()
		{
			return reverse_iterator( end() );
		}
		reverse_iterator rend()
		{
			return reverse_iterator( begin() );
		}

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
		_Ty& back()
		{
			return ( *( end() - 1 ) );
		}
		void pop_front()
		{
			if( !empty() )
			{
				if( _Mapsize * ( 4096 / sizeof( _Ty ) ) <= ++_Offset )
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

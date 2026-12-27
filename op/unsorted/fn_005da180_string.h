#ifndef fn_005da180_string_h
#define fn_005da180_string_h 1

// HYPOTHESIS: a second copy of the basic_string<char> members, whose traits copy character by
// character and whose _Grow calls its own _Copy (0x005da242). A reduced stand-in of the standard
// class keeps the call to _Tidy (0x005da20a) under its name.
void operator delete(void*) throw();

// HYPOTHESIS: this copy's empty string, one zero character.
extern const char g_007b4be4;

namespace std
{
	void _Xlen();
	void _Xran();
	template <class T> struct char_traits
	{
		static void copy(T* _X, const T* _Y, unsigned int _N)
		{
			for (; 0 < _N; --_N, ++_X, ++_Y)
				*_X = *_Y;
		}
		static T* move(T* _X, const T* _Y, unsigned int _N)
		{
			T* _Ans = _X;
			if (_Y < _X && _X < _Y + _N)
				for (_X += _N, _Y += _N; 0 < _N; --_N)
					*--_X = *--_Y;
			else
				for (; 0 < _N; --_N, ++_X, ++_Y)
					*_X = *_Y;
			return (_Ans);
		}
		static void assign(T& _X, const T& _Y) { _X = _Y; }
		static T* assign(T* _X, unsigned int _N, const T& _C)
		{
			T* _Ans = _X;
			for (; 0 < _N; --_N, ++_X)
				*_X = _C;
			return (_Ans);
		}
	};
	template <class T> class allocator
	{
	public:
		T* allocate(unsigned int _N, const void*)
		{
			int _M = (int)_N;
			if (_M < 0)
				_M = 0;
			return ((T*)operator new((unsigned int)_M * sizeof(T)));
		}
		void deallocate(void* _P, unsigned int) { operator delete(_P); }
	};
	template <class C, class Tr = char_traits<C>, class A = allocator<C> > class basic_string
	{
	public:
		// MATCH-ONLY: the constructor and the destructor as 0x006eead0 expands them; they use
		// _TidyExpanded because the _Tidy below is called out of line.
		basic_string(unsigned int _N, C _C, const A& _Alloc = A())
			: _Al(_Alloc)
		{
			_TidyExpanded();
			fn_006f21b0(_N, _C);
		}
		~basic_string()
		{
			_TidyExpanded(true);
		}
		// MATCH-ONLY: _Tidy with the count byte's address in a local, as 0x006eef80 has it.
		void _TidyExpanded(bool _Built = false)
		{
			if (_Built && _Ptr != 0)
			{
				C* _Block = _Ptr - 1;
				if (_Refcnt(_Ptr) != 0)
					--*_Block;
				else
					_Al.deallocate(_Block, _Res + 2);
			}
			_Ptr = 0, _Len = 0, _Res = 0;
		}
		// HYPOTHESIS: assign( count, character ) of the unsigned char instantiation.
		basic_string& fn_006f21b0(unsigned int _N, C _C);
		basic_string& fn_005da0ed(const C* _S, unsigned int _M);
		basic_string& fn_005da143(const C* _S, unsigned int _N);
		bool fn_005da180(unsigned int _N, bool _Trim);
		basic_string& erase(unsigned int _P0 = 0, unsigned int _M = (unsigned int)-1)
		{
			if (_Len < _P0)
				_Xran();
			if (_Len - _P0 < _M)
				_M = _Len - _P0;
			if (0 < _M)
			{
				_Freeze();
				Tr::move(_Ptr + _P0, _Ptr + _P0 + _M, _Len - _P0 - _M);
				unsigned int _N = _Len - _M;
				if (fn_005da180(_N, false))
					_Eos(_N);
			}
			return (*this);
		}
		basic_string& assign(unsigned int _N, C _C)
		{
			if (_N == (unsigned int)-1)
				_Xlen();
			if (_Grow(_N, true))
			{
				Tr::assign(_Ptr, _N, _C);
				fn_006dbff0(_N);
			}
			return (*this);
		}
		const C* c_str() const { return (_Ptr == 0 ? _Nullstr() : _Ptr); }
		unsigned int size() const { return (_Len); }
		C& operator[](unsigned int _P0)
		{
			if (_Len < _P0 || _Ptr == 0)
				return ((C&)*_Nullstr());
			_Freeze();
			return (_Ptr[_P0]);
		}
		// MATCH-ONLY: operator[] where 0x006ee3d0 calls _Freeze's second copy (0x006dc010) out of line.
		C& fn_006dc010_at(unsigned int _P0)
		{
			if (_Len < _P0 || _Ptr == 0)
				return ((C&)*_Nullstr());
			fn_006dc010();
			return (_Ptr[_P0]);
		}
	private:
		void fn_006dc010();
		static const C* _Nullstr() { return ((const C*)&g_007b4be4); }
		void _Tidy(bool _Built);
		void fn_005da242(unsigned int _N);
		// HYPOTHESIS: _Eos, which 0x006ee2e0 calls out of line.
		void fn_006dbff0(unsigned int _N);
		void _Freeze()
		{
			if (_Ptr != 0 && _Refcnt(_Ptr) != 0)
				fn_005da180(_Len, false);
			if (_Ptr != 0)
				_Refcnt(_Ptr) = 0;
		}
		// MATCH-ONLY: 0x005da180 as 0x006ee2e0 expands it.
		bool _Grow(unsigned int _N, bool _Trim)
		{
			if (max_size() < _N)
				_Xlen();
			if (_Trim)
				_Len = 0;
			else if (_N < _Len)
				_Len = _N;
			if (_Ptr != 0 && _Refcnt(_Ptr) != 0)
				if (_N == 0)
				{
					_Tidy(true);
					return (false);
				}
				else
				{
					fn_005da242(_N);
					return (true);
				}
			if (_N == 0)
			{
				if (_Trim)
					_Tidy(true);
				else if (_Ptr != 0)
					_Eos(0);
				return (false);
			}
			else
			{
				if (_Trim && (0x1f < _Res || _Res < _N))
				{
					_Tidy(true);
					fn_005da242(_N);
				}
				else if (!_Trim && _Res < _N)
					fn_005da242(_N);
				return (true);
			}
		}
		unsigned int max_size() const { return (unsigned int)-3; }
		void _Eos(unsigned int _N) { Tr::assign(_Ptr[_Len = _N], C(0)); }
		unsigned char& _Refcnt(const C* _U) { return (((unsigned char*)_U)[-1]); }

		A _Al;
		C* _Ptr;
		unsigned int _Len;
		unsigned int _Res;
	};
	typedef basic_string<char, char_traits<char>, allocator<char> > string;
}

#endif	// fn_005da180_string_h

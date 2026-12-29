//	fn_005da180_string.h: the reduced std::basic_string of 0x005da0ed to 0x005da242.
// Evidence:  library (STL)

#ifndef fn_005da180_string_h
#define fn_005da180_string_h 1

// HYPOTHESIS: a second copy of the basic_string<char> members, whose traits copy character by
// character and whose _Grow calls its own _Copy (0x005da242). A reduced stand-in of the standard
// class keeps the call to _Tidy (0x005da20a) under its name.
void operator delete(void*) throw();

// MATCH-ONLY: the switch is for a unit that also includes <vector>: char_traits and allocator are
// then the library's own, and _XSTRING_ keeps <stdexcept> from declaring basic_string again.
#ifdef FN_005DA180_STRING_LIBRARY_TRAITS
#define _XSTRING_
#include <xmemory>
#endif

// MATCH-ONLY: the switch is for unsorted/fn_006F2000.cpp, which also includes <set>: the allocator is
// then the library's own, but char_traits stays the one below, as 0x006f21b0 and 0x006f2290 fill with
// its loop and not with memset. The library's is seen under another name, and _STRING_ keeps out
// <string>, whose streams need that one's types.
#ifdef FN_005DA180_STRING_LIBRARY_ALLOCATOR
#define _STRING_
#define _XSTRING_
#define char_traits fn_005da180_library_traits
#include <xmemory>
#undef char_traits
#endif

// HYPOTHESIS: this copy's empty string, one zero character.
extern const char g_007b4be4;

// MATCH-ONLY: the switch is for unsorted/fn_006F0000.cpp, which expands the copy constructor and
// calls char_traits' move (0x006dcf50) out of line; unsorted/fn_006F1000.cpp calls it too, and the
// copy (0x006dcf20).
#if defined(FN_005DA180_STRING_FN_006F1000) || defined(FN_005DA180_STRING_FN_006EF000)
char* fn_006dcf20(char* _X, const char* _Y, unsigned int _N);
#endif
#if defined(FN_005DA180_STRING_FN_006F0000) || defined(FN_005DA180_STRING_FN_006F1000)
char* fn_006dcf50(char* _X, const char* _Y, unsigned int _N);
#endif
#if defined(FN_005DA180_STRING_FN_006F0000) || defined(FN_005DA180_STRING_FN_006EF000)
unsigned char* fn_006f2360(unsigned char* to, unsigned int count, const unsigned char& value);
#endif

namespace std
{
	void _Xlen();
	void _Xran();
#ifndef FN_005DA180_STRING_LIBRARY_TRAITS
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
#endif
#if !defined(FN_005DA180_STRING_LIBRARY_TRAITS) && !defined(FN_005DA180_STRING_LIBRARY_ALLOCATOR)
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
#endif
	template <class C, class Tr = char_traits<C>, class A = allocator<C> > class basic_string
	{
	public:
		// MATCH-ONLY: the constructor and the destructor as 0x006eead0 expands them; they use
		// _TidyExpanded because the _Tidy below is called out of line.
		basic_string(unsigned int _N, C _C, const A& _Alloc = A())
			: _Al(_Alloc)
		{
#ifdef FN_005DA180_STRING_FN_006EF000	// MATCH-ONLY: 0x006ef120 has _Tidy called here
			_Tidy(false);
#else
			_TidyExpanded();
#endif
			// The cast is to the class that 0x006f21b0 is claimed with.
			((basic_string<char>*)this)->fn_006f21b0(_N, (char)_C);
		}
#ifdef FN_005DA180_STRING_FN_006F0000
		// MATCH-ONLY: the two constructors as 0x006f0910 expands them, with _Tidy called; the first
		// parameter only tells them from the others.
		enum _TidyCalled { _tidyCalled };
		basic_string(_TidyCalled, unsigned int _N, C _C, const A& _Alloc = A())
			: _Al(_Alloc)
		{
			_Tidy(false);
			unsigned char _Fill = _C;
			if (fn_005da180(_N, true))
			{
				fn_006f2360((unsigned char*)_Ptr, _N, _Fill);
				_Eos(_N);
			}
		}
		basic_string(_TidyCalled, const basic_string& _X)
			: _Al(_X._Al)
		{
			_Tidy(false);
			fn_006dbde0(_X, 0, (unsigned int)-1);
		}
		// MATCH-ONLY: append( pointer, count ) as 0x006f0bf0 expands it, with _Grow called.
		basic_string& _AppendCalls(const C* _S, unsigned int _M)
		{
			if ((unsigned int)-1 - _Len <= _M)
				_Xlen();
			unsigned int _N;
			if (0 < _M && fn_005da180(_N = _Len + _M, false))
			{
				_CopyExpanded(_Ptr + _Len, _S, _M);
				_Eos(_N);
			}
			return (*this);
		}
#endif
#if defined(FN_005DA180_STRING_FN_006F0000) || defined(FN_005DA180_STRING_COPY_CONSTRUCTOR)
		// The casts are to the class that 0x006dbde0 is called with.
		basic_string(const basic_string& _X)
			: _Al(_X._Al)
		{
			_TidyExpanded();
			((basic_string<char>*)this)->fn_006dbde0((const basic_string<char>&)_X, 0, (unsigned int)-1);
		}
#endif
#if defined(FN_005DA180_STRING_FN_006F0000) || defined(FN_005DA180_STRING_FN_006F1000) || defined(FN_005DA180_STRING_COPY_CONSTRUCTOR)
		// HYPOTHESIS: assign( string, position, count ).
		basic_string& fn_006dbde0(const basic_string& _X, unsigned int _P, unsigned int _M);
#endif
#if defined(FN_005DA180_STRING_LIBRARY_TRAITS) || defined(FN_005DA180_STRING_LIBRARY_ALLOCATOR)
		basic_string(const C* _S);	// <vector> names it in the exceptions it throws
#endif
#ifdef FN_005DA180_STRING_FN_006ED000
		// MATCH-ONLY: assign( pointer, count ) as 0x006ed560 expands it: _Grow, trimming, with _Tidy
		// expanded where the string becomes empty and called where it grows.
		basic_string& _AssignGrow(const C* _S, unsigned int _N)
		{
			if (_GrowAssign(_N))
			{
				_CopyExpanded(_Ptr, _S, _N);
				_Eos(_N);
			}
			return (*this);
		}
		bool _GrowAssign(unsigned int _N)
		{
			if (_MaxSizeExpanded() < _N)
				_Xlen();
			_Len = 0;
			if (_Ptr != 0 && _Refcnt(_Ptr) != 0)
				if (_N == 0)
				{
					_TidyExpanded(true);
					return (false);
				}
				else
				{
					fn_005da242(_N);
					return (true);
				}
			if (_N == 0)
			{
				_TidyExpanded(true);
				return (false);
			}
			else
			{
				if (0x1f < _Res || _Res < _N)
				{
					_Tidy(true);
					fn_005da242(_N);
				}
				return (true);
			}
		}
#endif
#ifdef FN_005DA180_STRING_DEFAULT_CONSTRUCTOR
		// MATCH-ONLY: the default constructor as 0x006f0760 and 0x006f1ae0 expand it.
		explicit basic_string(const A& _Alloc = A())
			: _Al(_Alloc)
		{
#ifdef FN_005DA180_STRING_FN_006EF000
			_Tidy(false);
#else
			_TidyExpanded();
#endif
		}
#endif
		// MATCH-ONLY: the constructor from a buffer as 0x006f0280 expands it.
		basic_string(const C* _S, unsigned int _N, const A& _Alloc = A())
			: _Al(_Alloc)
		{
			_TidyExpanded();
			if (_Grow(_N, true))
			{
				_CopyExpanded(_Ptr, _S, _N);
				_Eos(_N);
			}
		}
		~basic_string()
		{
#ifdef FN_005DA180_STRING_FN_006EF000	// MATCH-ONLY: 0x006ef120 has _Tidy expanded or called here
			_Tidy(true);
#else
			_TidyExpanded(true);
#endif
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
		// HYPOTHESIS: assign( count, character ).
		basic_string& fn_006f21b0(unsigned int _N, C _C);
#ifdef FN_005DA180_STRING_FN_006F2000
		// HYPOTHESIS: append( count, character ).
		basic_string& fn_006f2290(unsigned int _M, C _C);
#endif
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
#ifdef FN_005DA180_STRING_FN_006F0000
				fn_006dcf50(_Ptr + _P0, _Ptr + _P0 + _M, _Len - _P0 - _M);
#else
				Tr::move(_Ptr + _P0, _Ptr + _P0 + _M, _Len - _P0 - _M);
#endif
				unsigned int _N = _Len - _M;
				if (fn_005da180(_N, false))
					_Eos(_N);
			}
			return (*this);
		}
#ifdef FN_005DA180_STRING_FN_006F1000
		// MATCH-ONLY: erase as 0x006f1980 expands it, with _Grow in it.
		basic_string& _EraseExpanded(unsigned int _P0 = 0, unsigned int _M = (unsigned int)-1)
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
				if (_Grow(_N, false))
					_Eos(_N);
			}
			return (*this);
		}
		// HYPOTHESIS: erase( position, count ).
		basic_string& fn_006db9e0(unsigned int _P0, unsigned int _M);
		// MATCH-ONLY: erase as 0x006f1ba0 expands it, with every call in it out of line.
		basic_string& _EraseCalls(unsigned int _P0 = 0, unsigned int _M = (unsigned int)-1)
		{
			if (_Len < _P0)
				_Xran();
			if (_Len - _P0 < _M)
				_M = _Len - _P0;
			if (0 < _M)
			{
				fn_006dc010();
				fn_006dcf50(_Ptr + _P0, _Ptr + _P0 + _M, _Len - _P0 - _M);
				unsigned int _N = _Len - _M;
				if (fn_005da180(_N, false))
					fn_006dbff0(_N);
			}
			return (*this);
		}
		// MATCH-ONLY: assign as 0x006f1ba0 expands it.
		basic_string& _AssignExpanded(const basic_string& _X, unsigned int _P = 0, unsigned int _M = (unsigned int)-1)
		{
			if (_X.size() < _P)
				_Xran();
			unsigned int _N = _X.size() - _P;
			if (_M < _N)
				_N = _M;
			if (this == &_X)
				_EraseCalls(_P + _N), fn_006db9e0(0, _P);
			else if (0 < _N && _N == _X.size() && _Refcnt(_X.c_str()) < -1)
			{
				_Tidy(true);
				_Ptr = (C*)_X.c_str();
				_Len = _X.size();
				_Res = _X._Res;
				++_Refcnt(_Ptr);
			}
			else if (fn_005da180(_N, true))
			{
				fn_006dcf20(_Ptr, &_X.c_str()[_P], _N);
				fn_006dbff0(_N);
			}
			return (*this);
		}
		// MATCH-ONLY: operator[] where 0x006f1d30 expands _Freeze and _Grow and calls the rest.
		C& _AtCalls(unsigned int _P0)
		{
			if (_Len < _P0 || _Ptr == 0)
				return ((C&)*_Nullstr());
			if (_Ptr != 0 && _Refcnt(_Ptr) != 0)
				_GrowCalls(_Len);
			if (_Ptr != 0)
				_Refcnt(_Ptr) = 0;
			return (_Ptr[_P0]);
		}
		unsigned int max_size() const;
		// MATCH-ONLY: assign( pointer, count ) as 0x006f1f50 expands it, with _Grow called.
		basic_string& _AssignCalls(const C* _S, unsigned int _N)
		{
			if (((basic_string<char>*)this)->fn_005da180(_N, true))
			{
				Tr::copy(_Ptr, _S, _N);
				_Eos(_N);
			}
			return (*this);
		}
#endif
#ifdef FN_005DA180_STRING_FN_006EF000
		// MATCH-ONLY: assign( pointer, count ) as 0x006ef570 expands it, with _Grow and the copy called.
		basic_string& _AssignCalls(const C* _S, unsigned int _N)
		{
			if (fn_005da180(_N, true))
			{
				fn_006dcf20(_Ptr, _S, _N);
				_Eos(_N);
			}
			return (*this);
		}
		// MATCH-ONLY: the constructor as 0x006efb00 expands it, with assign( count, character ) in it;
		// the first parameter only tells it from the other.
		enum _AssignInside { _assignInside };
		basic_string(_AssignInside, unsigned int _N, C _C, const A& _Alloc = A())
			: _Al(_Alloc)
		{
			_Tidy(false);
			unsigned char _Fill = _C;
			if (_N == (unsigned int)-1)
				_Xlen();
			if (fn_005da180(_N, true))
			{
				fn_006f2360((unsigned char*)_Ptr, _N, _Fill);
				fn_006dbff0(_N);
			}
		}
		// TEMP
		struct _T1 {}; struct _T2 {}; struct _T3 {}; struct _T4 {};
		basic_string(_T1*, unsigned int _N, C _C, const A& _Alloc = A())
			: _Al(_Alloc)
		{
			_Tidy(false);
			if (_N == (unsigned int)-1)
				_Xlen();
			if (fn_005da180(_N, true))
			{
				fn_006f2360((unsigned char*)_Ptr, _N, (const unsigned char&)_C);
				fn_006dbff0(_N);
			}
		}
		basic_string(_T2*, unsigned int _N, C _C, const A& _Alloc = A())
			: _Al(_Alloc)
		{
			_Tidy(false);
			union { unsigned char c; int i; } _Fill;
			_Fill.c = _C;
			if (_N == (unsigned int)-1)
				_Xlen();
			if (fn_005da180(_N, true))
			{
				fn_006f2360((unsigned char*)_Ptr, _N, _Fill.c);
				fn_006dbff0(_N);
			}
		}
		__forceinline basic_string& _Assign3(unsigned int _N, unsigned char _C)
		{
			if (_N == (unsigned int)-1)
				_Xlen();
			if (fn_005da180(_N, true))
			{
				fn_006f2360((unsigned char*)_Ptr, _N, _C);
				fn_006dbff0(_N);
			}
			return (*this);
		}
		basic_string(_T3*, unsigned int _N, C _C, const A& _Alloc = A())
			: _Al(_Alloc)
		{
			_Tidy(false);
			_Assign3(_N, _C);
		}
		union _U { unsigned char c; int i; };
#define TV(T, NAME) \
		struct T {}; \
		basic_string(T*, unsigned int _N, C _C, const A& _Alloc = A()) \
			: _Al(_Alloc) \
		{ \
			_Tidy(false); \
			_U NAME; \
			NAME.c = _C; \
			if (_N == (unsigned int)-1) \
				_Xlen(); \
			if (fn_005da180(_N, true)) \
			{ \
				fn_006f2360((unsigned char*)_Ptr, _N, NAME.c); \
				fn_006dbff0(_N); \
			} \
		}
		TV(_V1, c)
		TV(_V2, value)
		TV(_V3, _Value)
		TV(_V4, _Ch)
		TV(_V5, fill)
		TV(_V6, x)
		TV(_V7, _F)
		TV(_V8, zero)
		struct _UC { unsigned char c; char pad[3]; _UC(C ch) { c = ch; } };
		struct _UD { union { unsigned char c; int i; }; _UD(C ch) { c = ch; } };
#define TW(T, F, P) \
		struct T {}; \
		__forceinline basic_string& F(unsigned int _N, P _C) \
		{ \
			if (_N == (unsigned int)-1) \
				_Xlen(); \
			if (fn_005da180(_N, true)) \
			{ \
				fn_006f2360((unsigned char*)_Ptr, _N, _C.c); \
				fn_006dbff0(_N); \
			} \
			return (*this); \
		} \
		basic_string(T*, unsigned int _N, C _C, const A& _Alloc = A()) \
			: _Al(_Alloc) \
		{ \
			_Tidy(false); \
			F(_N, _C); \
		}
		TW(_W1, _As1, _UC)
		TW(_W2, _As2, const _UC&)
		TW(_W3, _As3, _UD)
		TW(_W4, _As4, const _UD&)
		struct _V9 {};
		__forceinline void _Assign9(unsigned int _N, _U _C)
		{
			if (_N == (unsigned int)-1)
				_Xlen();
			if (fn_005da180(_N, true))
			{
				fn_006f2360((unsigned char*)_Ptr, _N, _C.c);
				fn_006dbff0(_N);
			}
		}
		static _U _MakeU(C _C) { _U u; u.c = _C; return u; }
		basic_string(_V9*, unsigned int _N, C _C, const A& _Alloc = A())
			: _Al(_Alloc)
		{
			_Tidy(false);
			_Assign9(_N, _MakeU(_C));
		}
		// MATCH-ONLY: assign( pointer, count ) as 0x006efb00 expands it, with the copy in it and _Eos
		// called the first time.
		basic_string& _AssignCopy(const C* _S, unsigned int _N)
		{
			if (fn_005da180(_N, true))
			{
				Tr::copy(_Ptr, _S, _N);
				fn_006dbff0(_N);
			}
			return (*this);
		}
		basic_string& _AssignCopyEos(const C* _S, unsigned int _N)
		{
			if (fn_005da180(_N, true))
			{
				Tr::copy(_Ptr, _S, _N);
				_Eos(_N);
			}
			return (*this);
		}
#endif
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
		// MATCH-ONLY: operator[] where 0x006f0370 expands _Freeze and all it calls but _Copy.
		// HYPOTHESIS: the bound test is <=, not <: the original tests the index once, in the caller.
		C& _AtExpanded(unsigned int _P0)
		{
			if (_Len <= _P0 || _Ptr == 0)
				return ((C&)*_Nullstr());
			if (_Ptr != 0 && _Refcnt(_Ptr) != 0)
				_GrowExpanded(_Len);
			if (_Ptr != 0)
				_Refcnt(_Ptr) = 0;
			return (_Ptr[_P0]);
		}
		void fn_006dc010();
#ifdef FN_005DA180_STRING_FN_006EF000	// MATCH-ONLY: public, as 0x006dbff0 is claimed
		void fn_006dbff0(unsigned int _N);
#endif
	private:
		static const C* _Nullstr() { return ((const C*)&g_007b4be4); }
		void _Tidy(bool _Built);
		void fn_005da242(unsigned int _N);
		// HYPOTHESIS: _Eos, which 0x006ee2e0 calls out of line.
#ifndef FN_005DA180_STRING_FN_006EF000
		void fn_006dbff0(unsigned int _N);
#endif
		void _Freeze()
		{
			if (_Ptr != 0 && _Refcnt(_Ptr) != 0)
				fn_005da180(_Len, false);
			if (_Ptr != 0)
				_Refcnt(_Ptr) = 0;
		}
#ifdef FN_005DA180_STRING_FN_006F1000
		// MATCH-ONLY: _Grow as 0x006f1d30 expands it, with max_size and _Eos called out of line.
		bool _GrowCalls(unsigned int _N, bool _Trim = false)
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
					fn_006dbff0(0);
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
#endif
#ifdef FN_005DA180_STRING_FN_006F2000
		// MATCH-ONLY: _Grow without trimming as 0x006f2290 expands it, with _Tidy in it and _Eos called.
		bool _GrowAppend(unsigned int _N)
		{
			if (_MaxSizeExpanded() < _N)
				_Xlen();
			if (_N < _Len)
				_Len = _N;
			if (_Ptr != 0 && _Refcnt(_Ptr) != 0)
				if (_N == 0)
				{
					_TidyExpanded(true);
					return (false);
				}
				else
				{
					fn_005da242(_N);
					return (true);
				}
			if (_N == 0)
			{
				if (_Ptr != 0)
					fn_006dbff0(0);
				return (false);
			}
			else
			{
				if (_Res < _N)
					fn_005da242(_N);
				return (true);
			}
		}
#endif
		// MATCH-ONLY: 0x005da180 as 0x006ee2e0 expands it.
		bool _Grow(unsigned int _N, bool _Trim)
		{
			if (_MaxSizeExpanded() < _N)
				_Xlen();
			if (_Trim)
				_Len = 0;
			else if (_N < _Len)
				_Len = _N;
			if (_Ptr != 0 && _Refcnt(_Ptr) != 0)
				if (_N == 0)
				{
#ifdef FN_005DA180_STRING_FN_006F2000
					_TidyExpanded(true);	// MATCH-ONLY: 0x006f21b0 expands this one _Tidy
#else
					_Tidy(true);
#endif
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
		// MATCH-ONLY: _Grow without trimming, _Tidy expanded in it.
		bool _GrowExpanded(unsigned int _N)
		{
			if (_MaxSizeExpanded() < _N)
				_Xlen();
			if (_N < _Len)
				_Len = _N;
			if (_Ptr != 0 && _Refcnt(_Ptr) != 0)
				if (_N == 0)
				{
					_TidyExpanded(true);
					return (false);
				}
				else
				{
					fn_005da242(_N);
					return (true);
				}
			if (_N == 0)
			{
				if (_Ptr != 0)
					_Eos(0);
				return (false);
			}
			else
			{
				if (_Res < _N)
					fn_005da242(_N);
				return (true);
			}
		}
		// MATCH-ONLY: this header's char_traits::copy, for the units that see the library's own.
		static void _CopyExpanded(C* _X, const C* _Y, unsigned int _N)
		{
			for (; 0 < _N; --_N, ++_X, ++_Y)
				*_X = *_Y;
		}
		static unsigned int _MaxSizeExpanded() { return (unsigned int)-3; }
#ifndef FN_005DA180_STRING_FN_006F1000
		unsigned int max_size() const { return (unsigned int)-3; }
#endif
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

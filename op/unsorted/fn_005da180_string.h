//	fn_005da180_string.h: the reduced std::basic_string of 0x005da0ed to 0x005da242.
// Evidence:  library (STL)

#ifndef fn_005da180_string_h
#define fn_005da180_string_h 1

void operator delete(void*);

namespace std
{
	void _Xlen();
	template <class T> struct char_traits
	{
		static void copy(T* _X, const T* _Y, unsigned int _N)
		{
			for (; 0 < _N; --_N, ++_X, ++_Y)
				*_X = *_Y;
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
	template <class C, class Tr, class A> class basic_string
	{
	public:
		basic_string& fn_005da0ed(const C* _S, unsigned int _M);
		basic_string& fn_005da143(const C* _S, unsigned int _N);
		bool fn_005da180(unsigned int _N, bool _Trim);
	private:
		void _Tidy(bool _Built);
		void fn_005da242(unsigned int _N);
		unsigned int max_size() const { return (unsigned int)-3; }
		void _Eos(unsigned int _N) { _Ptr[_Len = _N] = 0; }
		unsigned char& _Refcnt(const C* _U) { return (((unsigned char*)_U)[-1]); }

		A _Al;
		C* _Ptr;
		unsigned int _Len;
		unsigned int _Res;
	};
}

#endif // fn_005da180_string_h

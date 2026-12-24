// Unit:      unsorted/fn_005DA000.cpp
// Functions: 0x005da0ed to 0x005da2a0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: a second copy of basic_string<char>::_Grow, calling its own _Copy (0x005da242). A
// reduced stand-in of the standard class keeps the call to _Tidy (0x005da20a) under its name.
namespace std
{
	void _Xlen();
	template <class T> struct char_traits;
	template <class T> class allocator;
	template <class C, class Tr, class A> class basic_string
	{
	public:
		bool fn_005da180(unsigned int _N, bool _Trim);
	private:
		void fn_005da242(unsigned int _N);
		void _Tidy(bool _Built);
		unsigned int max_size() const { return (unsigned int)-3; }
		void _Eos(unsigned int _N) { _Ptr[_Len = _N] = 0; }

		char _Al;
		char* _Ptr;
		unsigned int _Len;
		unsigned int _Res;
	};
}

// FUNCTION: STARFLEETOP 0x005da180
bool std::basic_string<char, std::char_traits<char>, std::allocator<char> >::fn_005da180(unsigned int _N, bool _Trim)
{
	if (max_size() < _N)
		_Xlen();
	if (_Trim)
		_Len = 0;
	else if (_N < _Len)
		_Len = _N;
	if (_Ptr == 0 || ((unsigned char*)_Ptr)[-1] == 0)
	{
		if (_N == 0)
		{
			if (_Trim)
			{
				_Tidy(true);
				return (false);
			}
			if (_Ptr == 0)
				return (false);
			_Len = 0;
			_Eos(0);
			return (false);
		}
		if (_Trim)
		{
			if (_Res <= 0x1f && _Res >= _N)
				return (true);
			_Tidy(true);
		}
		else if (_Res >= _N)
			return (true);
	}
	else if (_N == 0)
	{
		_Tidy(true);
		return (false);
	}
	return (fn_005da242(_N), true);
}

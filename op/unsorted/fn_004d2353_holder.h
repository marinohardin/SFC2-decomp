//	fn_004d2353_holder.h: the holder whose destructor is 0x004d2353.
// Evidence:  fn_004D2000.cpp's functions (original name and file unknown)

#ifndef fn_004d2353_holder_h
#define fn_004d2353_holder_h 1

// The includer provides std::basic_string first: <string>, or fn_004D2000.cpp's reduced one, which
// clashes with <string>.
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > fn_004d2238_string;

// HYPOTHESIS: a sibling of fn_004d2265_holder: a destructor body (0x004d23db) followed by the
// inlined destruction of a string member at +8.
class fn_004d2353_holder
{
public:
	~fn_004d2353_holder();
	void fn_004d23db();
	void fn_004d2388(int a, const char* text, int b);
	int m_a;
	int m_b;
	fn_004d2238_string m_str;
};

#endif // fn_004d2353_holder_h

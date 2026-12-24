//	fn_004d2420_holder.h: the holder whose destructor is 0x004d2420.
// Evidence:  fn_004D2000.cpp's functions (original name and file unknown)

#ifndef fn_004d2420_holder_h
#define fn_004d2420_holder_h 1

// The includer declares fn_004d2238_string (std::string) first: fn_004D2000.cpp has a reduced
// basic_string of its own, which clashes with <string>.

// HYPOTHESIS: a sibling of fn_004d2265_holder: a destructor body (0x004d24dc) followed by the
// inlined destruction of a string member at +0.
class fn_004d2420_holder
{
public:
	fn_004d2420_holder(); // HYPOTHESIS: out of line at 0x004d2238, as for fn_004d2265_holder
	~fn_004d2420_holder();
	void fn_004d24dc();
	void fn_004d2451(const char* text);
	void fn_004d2521(const char* text);
	void fn_004d2573(fn_004d2238_string s);
	void fn_004d25af(int value);
	fn_004d2238_string m_str;
};

#endif // fn_004d2420_holder_h

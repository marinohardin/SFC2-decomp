//	fn_004d2319_holder.h: the holder whose constructor is 0x004d2319.
// Evidence:  fn_004D2000.cpp's functions (original name and file unknown)

#ifndef fn_004d2319_holder_h
#define fn_004d2319_holder_h 1

// HYPOTHESIS: a string-like holder whose constructor zeroes its two words, then does what
// basic_string's constructor does; the callees are the same _Tidy and assign.
// HYPOTHESIS: the string member's constructor was inlined here (m_al, _Tidy, assign); the
// member is kept as raw storage so the out-of-line constructor is not called.
class fn_004d2319_holder
{
public:
	fn_004d2319_holder();
	int m_a;
	int m_b;
	char m_str[16];
};

#endif // fn_004d2319_holder_h

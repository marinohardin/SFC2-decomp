#pragma once

// HYPOTHESIS: a string class laid out as the library's basic_string (pointer at +4, length at +8),
// with its own empty string; its compare(const string&), which calls the four-argument compare.
extern const char g_007b1d14;

class fn_005d6fea_String
{
public:
	const char* c_str() const { return m_ptr == 0 ? &g_007b1d14 : m_ptr; }
	unsigned int size() const { return m_len; }
	int fn_005d700c(unsigned int pos, unsigned int n, const char* s, unsigned int count) const;
	int fn_005d6fea(const fn_005d6fea_String& other) const;
	char m_00[4];
	const char* m_ptr;
	unsigned int m_len;
};

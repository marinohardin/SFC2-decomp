//	fn_004d26fb_map.h: the map 0x004d26fb adds a value object to.
// Evidence:  fn_004D2000.cpp's functions (original name and file unknown)

#ifndef fn_004d26fb_map_h
#define fn_004d26fb_map_h 1

// The includer declares fn_004d2238_string (std::string) first: fn_004D2000.cpp has a reduced
// basic_string of its own, which clashes with <string>.
class fn_004d2265_holder;

// HYPOTHESIS: a map from string to fn_004d2265_holder* (operator[] is 0x004d2add); name unknown.
struct fn_004d26fb_pair
{
	inline fn_004d26fb_pair(const fn_004d2238_string& a, fn_004d2265_holder* b);
	fn_004d2238_string first;
	fn_004d2265_holder* second;
};

// MATCH-ONLY: the original inlined the pair constructor into its callers.
inline fn_004d26fb_pair::fn_004d26fb_pair(const fn_004d2238_string& a, fn_004d2265_holder* b) : first(a), second(b)
{
}

struct fn_004d26fb_node
{
	char m_0x00[0xc];
	fn_004d26fb_pair m_0x0c;
};

struct fn_004d26fb_iterator
{
	fn_004d26fb_pair& operator*() const;
	fn_004d26fb_node* m_0x00;
};

inline fn_004d26fb_pair& fn_004d26fb_iterator::operator*() const
{
	return m_0x00->m_0x0c;
}

struct fn_004d26fb_insert_result
{
	fn_004d26fb_iterator first;
	bool second;};

class fn_004d26fb_map
{
public:
	void fn_004d26fb(int a, const char* text);
	fn_004d26fb_insert_result fn_004d2c20(const fn_004d26fb_pair& value);
	fn_004d2265_holder*& fn_004d2add(const fn_004d2238_string& key);
};

#endif // fn_004d26fb_map_h

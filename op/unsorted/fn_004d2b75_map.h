//	fn_004d2b75_map.h: the map whose operator[] is 0x004d2b75.
// Evidence:  fn_004D2000.cpp's functions (original name and file unknown)

#ifndef fn_004d2b75_map_h
#define fn_004d2b75_map_h 1

// The includer provides std::basic_string first: <string>, or fn_004D2000.cpp's reduced one, which
// clashes with <string>.
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > fn_004d2238_string;
class fn_004d2420_holder;

// HYPOTHESIS: a map from string to fn_004d2420_holder* (operator[] is 0x004d2b75) at +0x28; name unknown.
struct fn_004d2b75_pair
{
	inline fn_004d2b75_pair(const fn_004d2238_string& a, fn_004d2420_holder* b);
	fn_004d2238_string first;
	fn_004d2420_holder* second;
};

// MATCH-ONLY: the original inlined the pair constructor into its callers.
inline fn_004d2b75_pair::fn_004d2b75_pair(const fn_004d2238_string& a, fn_004d2420_holder* b) : first(a), second(b)
{
}

struct fn_004d2b75_node
{
	char m_0x00[0xc];
	fn_004d2b75_pair m_0x0c;
};

struct fn_004d2b75_iterator
{
	fn_004d2b75_node* m_0x00;
};

struct fn_004d2b75_insert_result
{
	fn_004d2b75_iterator first;
	bool second;
};

class fn_004d2b75_map
{
public:
	fn_004d2420_holder*& fn_004d2b75(const fn_004d2238_string& key);
	fn_004d2b75_insert_result fn_004d2cca(const fn_004d2b75_pair& value);
	// HYPOTHESIS: the lookup is the map's find (0x005d0e94, called at 0x004d28d8); a node holds its value at +0x1c.
	struct fn_node
	{
		char m_0x00[0x1c];
		fn_004d2420_holder* m_0x1c;
	};
	struct fn_iterator
	{
		fn_iterator() {}
		fn_iterator(fn_node* p) : m_0x00(p) {}
		fn_node* m_0x00;
	};
	fn_iterator fn_005d0e94(const fn_004d2238_string& key);
	fn_node* fn_0042dcc6(const fn_004d2238_string& key);
	char m_0x00[4];
	fn_node* m_0x04; // end node
};

#endif // fn_004d2b75_map_h

//	fn_004cb62a_map.h: the map whose operator[] is 0x004cb62a.
// Evidence:  its own functions (original class unknown)

#ifndef fn_004cb62a_map_h
#define fn_004cb62a_map_h 1

// HYPOTHESIS: a map's operator[] for two 4-byte types, as 0x004d2b4c; the owner and the value's
// type are not known.
struct fn_004cb62a_pair
{
	unsigned long first;
	long second;
};

struct fn_004cb62a_node
{
	fn_004cb62a_node* left;
	fn_004cb62a_node* parent;
	fn_004cb62a_node* right;
	fn_004cb62a_pair value;
	bool color;
	bool isnil;
};

struct fn_004cb62a_iterator
{
	fn_004cb62a_iterator() {}
	fn_004cb62a_iterator( fn_004cb62a_node* p ) : mPtr( p ) {}
	fn_004cb62a_node* mPtr;
};

struct fn_004cb62a_result
{
	fn_004cb62a_result( const fn_004cb62a_iterator& f, const bool& s ) : first( f ), second( s ) {}
	fn_004cb62a_iterator first;
	bool second;
};

class fn_004cb62a_map
{
public:
	long& fn_004cb62a( const unsigned long& key );
	fn_004cb62a_result fn_004cba2a( const fn_004cb62a_pair& value );
	fn_004cb62a_iterator fn_004cbba3( fn_004cb62a_node* x, fn_004cb62a_node* y, const fn_004cb62a_pair& v );
	void fn_00556fd0( fn_004cb62a_node* x );
	void fn_00558526( fn_004cb62a_node* x );

	// HYPOTHESIS: the library tree's members, with its nil node held in the object.
	char pad_00[4];
	fn_004cb62a_node* mHead;
	fn_004cb62a_node* mNil;
	bool mMulti;
	unsigned int mSize;
};

#endif	// fn_004cb62a_map_h

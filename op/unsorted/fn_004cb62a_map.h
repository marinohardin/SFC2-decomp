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
	char pad_00[0xc];
	fn_004cb62a_pair value;
};

struct fn_004cb62a_iterator
{
	fn_004cb62a_node* mPtr;
};

struct fn_004cb62a_result
{
	fn_004cb62a_iterator first;
	bool second;
};

class fn_004cb62a_map
{
public:
	long& fn_004cb62a( const unsigned long& key );
	fn_004cb62a_result fn_004cba2a( const fn_004cb62a_pair& value );
};

#endif	// fn_004cb62a_map_h

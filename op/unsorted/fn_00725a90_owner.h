//	fn_00725a90_owner.h: the vector of 0x30-byte virtual objects whose destructor is 0x00725a90.
// Evidence:  its own code and its call in 0x00724bb0 (original class unknown)

#ifndef fn_00725a90_owner_h
#define fn_00725a90_owner_h 1

class fn_00725a90_elem;

// HYPOTHESIS: the owner is unknown; its shape is the only evidence.
class fn_00725a90_owner
{
public:
	void fn_00725a90();
	fn_00725a90_owner* fn_00725a30(unsigned char flags);

	char pad00[4];
	fn_00725a90_elem* first;
	fn_00725a90_elem* last;
	fn_00725a90_elem* end;
};

#endif // fn_00725a90_owner_h

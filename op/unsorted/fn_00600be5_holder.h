//	fn_00600be5_holder.h: the owning-pointer holder of 0x00600be5.

#ifndef fn_00600be5_holder_h
#define fn_00600be5_holder_h 1

// HYPOTHESIS: an owning-pointer holder (auto_ptr style); class and names are not known.
class fn_00600be5_target
{
public:
	virtual void vfunction0();
	virtual ~fn_00600be5_target();
};

// MATCH-ONLY: throw() keeps callers from numbering an unwind state across these two calls.
struct fn_00600be5_holder
{
	fn_00600be5_holder() {}
	// Inlined into 0x00600ab8.
	explicit fn_00600be5_holder(fn_00600be5_target* ptr) : m_owns(ptr != 0), m_ptr(ptr) {}
	~fn_00600be5_holder();
	fn_00600be5_holder& fn_00600be5(fn_00600be5_holder& other) throw();
	bool m_owns;
	fn_00600be5_target* m_ptr;
};

#endif	// fn_00600be5_holder_h

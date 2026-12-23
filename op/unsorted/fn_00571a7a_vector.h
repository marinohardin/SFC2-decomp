//	fn_00571a7a_vector.h: the vector 0x00571a7a destroys and the type index 0x005719df looks it up in.
// Evidence:  the LockingQueryDB copies (0x0056ef05, 0x0056f05f, 0x0057013d) use them alike

#ifndef fn_00571a7a_vector_h
#define fn_00571a7a_vector_h 1

// HYPOTHESIS: the member destroyed by 0x00571a7a is a VC6 vector of 32-bit values, the same
// destructor tPanelMgr.cpp gives its vectors (declared only there, as fn_00571a69_vector).
struct fn_00571a7a_allocator {};
struct fn_00571a7a_vector {
	fn_00571a7a_vector(const fn_00571a7a_allocator &al = fn_00571a7a_allocator()) : m_allocator(al), m_first(0), m_last(0), m_end(0) {}
	~fn_00571a7a_vector();
	void fn_00571a69(void *const &value);
	void **begin() { return m_first; }
	void **end() { return m_last; }
	unsigned int size() const { return m_first == 0 ? 0 : m_last - m_first; }
	fn_00571a7a_allocator m_allocator;
	void **m_first;
	void **m_last;
	void **m_end;
};

// HYPOTHESIS: std::map<iAllocatorID, std::vector<tDatabaseObject*> >; its operator[] is out of
// line at 0x005719df.
struct fn_005719df_map {
	fn_00571a7a_vector &fn_005719df(const long &key);
};

#endif // fn_00571a7a_vector_h

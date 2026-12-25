//	fn_0067c740_vector.h: the vector whose range copy is STARFLEETOP 0x0067c740.

#ifndef fn_0067c740_vector_h
#define fn_0067c740_vector_h 1

// HYPOTHESIS: 0x14-byte elements of a container that is not identified; this is the copy of a
// range into raw storage.
struct fn_0067c740_vector
{
	struct entry
	{
		char	m_pad[0x14];
	};

	entry* fn_0067c740( entry* first, entry* last, entry* dest );
};

#endif	// fn_0067c740_vector_h

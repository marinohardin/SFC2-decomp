//	fn_00612be0_vector.h: the vector helper 0x00612be0, which 0x00610250 calls.

#ifndef fn_00612be0_vector_h
#define fn_00612be0_vector_h

// HYPOTHESIS: the same helper for a 0xc-byte element copied by 0x00613e50; its type is unknown.
struct fn_00612be0_vector
{
	struct entry
	{
		char	m_pad[0xc];
	};

	entry* fn_00612be0( entry* first, entry* last, entry* dest );
};

#endif // fn_00612be0_vector_h

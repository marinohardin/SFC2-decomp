//	fn_00612b50_vector.h: the vector helper at 0x00612b50.

#ifndef fn_00612b50_vector_h
#define fn_00612b50_vector_h 1

// HYPOTHESIS: the same helper as fn_00612b10_vector's, for a 0x10-byte element copied by
// 0x00613d90; its type is unknown.
struct fn_00612b50_vector
{
	struct entry
	{
		char	m_pad[0x10];
	};

	entry* fn_00612b50( entry* first, entry* last, entry* dest );
};

#endif	// fn_00612b50_vector_h

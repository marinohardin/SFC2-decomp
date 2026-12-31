//	fn_006e87b0_block.h: the handle of a block of bytes.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e87b0_block_h
#define fn_006e87b0_block_h 1

// HYPOTHESIS: the handle of a block of bytes, which may be empty; only the data pointer and the size
// of the block are known.
class fn_006e87b0_block
{
public:
	struct data
	{
		char m_00[0x8];
		void* m_08;
		unsigned long m_0c;
	};

	static const void* bytes( const data* block ) { return block ? block->m_08 : 0; }
	static unsigned long size( const data* block ) { return block ? block->m_0c : 0; }

	const void* bytes() const { return bytes( m_00 ); }
	unsigned long size() const { return size( m_00 ); }

	data* m_00;
};

#endif	// fn_006e87b0_block_h

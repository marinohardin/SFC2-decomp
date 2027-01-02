//	tpart.h: classes for managing individual system "parts" or components.

#pragma once

#include "Tiger/tbasic.h"

#ifndef	tpart_h
#define	tpart_h	1

// The original includes tpartdefs.h here, which has no unit either; its defaults:
#define	kPartCountMax			100
#define	kPartCachedPtrCountMax	(kPartCountMax*10)

typedef enum
{
	kPartUnregistered = 0,

	kPartRegistered,

	kPartValidInactive,
	kPartValidActive,

	kPartStateLim
}	ePartState;

class	tPart
{
	public:
#ifdef TPART_FN_00434D89
		// MATCH-ONLY: only unsorted/tPart.cpp declares it.
					iTruth	fn_00434d89	( tPart* otherPart );
#endif
									tPart			( void );
							virtual	~tPart			( void );

					void	mRegisterSelf	( void );
		static		void	mValidateParts	( void );
		static		void	mActivateParts	( void );
		static		void	mDeactivateParts( void );

		static		void	mResetPartCachePtrList		( void );
		static		void	mAddToPartCachePtrList		( tPart ** addrOfCachePtr );
		static		void	mInvalidatePartCachePtrs	( void );

		static		iCount	mCountCommonParts			( tPart *partPtr );
		static		tPart*	mGetIndexedCommonPart		( tPart *partPtr, iIndex commonPartIndex );
		static		void	mSubstituteCommonPart		( tPart* oldPart, tPart* newPart );

		virtual		iTruth	mIsValid	( void ) = 0;
		virtual		iTruth	mIsReady	( void ) = 0;

		virtual		iTruth	mIsCommon	( tPart* otherPart );
			// Its body, ( otherPart==this ), is in unsorted/fn_00673940.cpp.

		virtual		void	mActivate	( void ) = 0;
		virtual		void	mDeactivate	( void ) = 0;

		ePartState		fPartState;

		int32s			fPartGroupIdent;

		class	tPartStartupException	{};
		class	tPartBindingException	{};

	protected:
		static		int32u	fStaticInitCheck;

		static		iCount	fStaticPartRegCount;
		static		tPart	*fStaticPartRegList[ kPartCountMax ];

		static		iCount	fStaticPartValidCount;
		static		tPart	*fStaticPartValidList[ kPartCountMax ];

		static		iCount	fStaticPartActivateCount;
		static		tPart	*fStaticPartActivateList[ kPartCountMax ];

		static		iCount	fStaticPartCachedPtrCount;
		static		tPart	**fStaticPartCachedPtrList[ kPartCachedPtrCountMax ];
};

// HYPOTHESIS: a part between tPart and tCoopThreadPart (RTTI names tThreadPart; its destructor
// is 0x0043519c). tCoopThreadPart's constructor (0x004351f8) stores its vtable (0x00798908)
// right after tPart's constructor and calls nothing of its own, so its constructor is inline.
// Its virtuals are not declared yet.
class	tThreadPart : public tPart
{
	public:
		tThreadPart( void ) {}
		virtual ~tThreadPart( void );
};

// MATCH-ONLY: ~tCoopThreadPart (0x00435137) expands the destructor; only its unit sets this.
// unsorted/tThreadPart.cpp holds the claimed definition (0x0043519c).
#ifdef TTHREADPART_INLINE_DESTRUCTOR
inline tThreadPart::~tThreadPart( void )
{
}
#endif

#define	GenAbstractBinding(classx)								\
		static classx *Search_##classx ( void )					\
		{														\
			static	classx	*partCachePtr = (classx*) NULL;		\
			if (partCachePtr)	return	partCachePtr;			\
			else												\
			{													\
				for( int idx = 0; idx<tPart::fStaticPartActivateCount; idx++)			\
				{																		\
					classx	*bindResult = dynamic_cast< classx *>(tPart::fStaticPartActivateList[idx] );	\
					if (bindResult)														\
					{																	\
						tPart::mAddToPartCachePtrList( (tPart**)&partCachePtr );		\
						partCachePtr = bindResult;										\
						return bindResult;												\
					}												\
				}													\
				throw	tPartBindingException();					\
				return (kFalse);									\
			}														\
		};															\
		static iTruth Test_##classx( void )							\
		{															\
			try	{ classx *test = classx::Search_##classx();	}		\
			catch (tPartBindingException)	{ return	kFalse;	}	\
			return kTrue;											\
		}

#define	BindPart(classx)	( classx::Search_##classx() )
#define	TestPart(classx)	( classx::Test_##classx() )
#define	IsCastableAs(classptr,classx)	(dynamic_cast< classx* >(classptr) != NULL)

#endif	// end tpart_h block

#ifndef EXAR_ALLOC_TRAITS_HPP
#define EXAR_ALLOC_TRAITS_HPP

#include "Exar/Internal/Memory.hpp"

namespace Exar::Allocator {
	
	template <typename AllocationType>
	struct AllocTraits
	{
		static Result alloc(Exar::Memory::PoolArea& pRegion, const V2::AllocationInfo& pInfo, EXAR_HANDLE* pPtr)
		{
			static_assert("Type not supported");
		}
	};

	struct AllocTraits<Exar::Memory::PoolArea>
	{
		static Result alloc(Exar::Memory::PoolArea& pRegion, const V2::AllocationInfo& pInfo, EXAR_HANDLE* pPtr)
		{
			if (!pPtr) return Result::NULL_POINTER;

			if (pRegion.cursor >= pRegion.slotCount && !pRegion.freeHead) return Result::ERROR_OUT_OF_MEMORY;

			if (pRegion.freeHead) {
				*pPtr = pRegion.freeHead;
				pRegion.freeHead = *reinterpret_cast<EXAR_HANDLE*>(pRegion.freeHead); // insert data into pointer
				return Result::SUCCESS;
			}

			u8* lBase = reinterpret_cast<u8*>(pRegion.ram);
			*pPtr = lBase + (pRegion.cursor * pRegion.stride);
			pRegion.cursor++;
			return Result::SUCCESS;
		}
	};

	struct AllocTraits<Exar::Memory::LinearArea>
	{
		static Result alloc(Exar::Memory::LinearArea& pRegion, const V2::AllocationInfo& pInfo, EXAR_HANDLE* pPtr)
		{
			if (!pPtr) return Result::NULL_POINTER;

			u8* lBase = reinterpret_cast<u8*>(pRegion.ram);

			size_t lAlignOffset = MemoryOperation::alignUp(pRegion.offset, pInfo.align);
			size_t lPaddingWidthSize = (lAlignOffset - pRegion.offset) + pInfo.size;

			if (lPaddingWidthSize + pRegion.offset > pRegion.size) return Result::ERROR_OUT_OF_MEMORY;

			*pPtr = lBase + lAlignOffset;
			pRegion.offset += lPaddingWidthSize;
			return Result::SUCCESS;
		}
	};
}

#endif // !EXAR_ALLOC_TRAITS_HPP

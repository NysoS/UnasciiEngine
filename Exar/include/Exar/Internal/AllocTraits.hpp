#ifndef EXAR_ALLOC_TRAITS_HPP
#define EXAR_ALLOC_TRAITS_HPP

#include "Exar/Internal/Memory.hpp"

namespace Exar::Memory {
	
	template <typename AllocationType>
	struct AllocTraits
	{
		[[nodiscard]] static Result alloc(AllocationType& pRegion, const V2::AllocationInfo& pInfo, EXAR_HANDLE* pPtr = EXAR_NULL_HANDLE) noexcept
		{
			return Result::TYPE_NOT_SUPPORTED;
		}

		[[nodiscard]] static Result free(AllocationType& pRegion, const V2::FreeInfo& pInfo, EXAR_HANDLE* pPtr = EXAR_NULL_HANDLE) noexcept
		{
			return Result::TYPE_NOT_SUPPORTED;
		}

		[[nodiscard]] static Result freeAll(AllocationType& pRegion) noexcept
		{
			return Result::TYPE_NOT_SUPPORTED;
		}
	};

	struct AllocTraits<PoolArea>
	{
		[[nodiscard]] static Result alloc(PoolArea& pRegion, const V2::AllocationInfo& pInfo, EXAR_HANDLE* pPtr = EXAR_NULL_HANDLE) noexcept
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

		[[nodiscard]] static Result free(PoolArea& pRegion, const V2::FreeInfo& pInfo, EXAR_HANDLE* pPtr = EXAR_NULL_HANDLE) noexcept
		{
			if (!pPtr || !*pPtr) return Result::NULL_POINTER;
			if (pInfo.size > pRegion.stride) return Result::ERROR_INVALID_SIZE;
			
			EXAR_HANDLE lOldFreeHead = pRegion.freeHead;
			pRegion.freeHead = *pPtr;
			*reinterpret_cast<EXAR_HANDLE*>(pRegion.freeHead) = lOldFreeHead;
			*pPtr = EXAR_NULL_HANDLE;

			return Result::SUCCESS;
		}

		[[nodiscard]] static Result freeAll(PoolArea& pRegion) noexcept
		{
			if (!pRegion.ram) return Result::ERROR_MEMORY_NULL_HANDLE;

			pRegion.freeHead = EXAR_NULL_HANDLE;
			pRegion.cursor = 0;

			return Result::SUCCESS;
		}
	};

	struct AllocTraits<LinearArea>
	{
		[[nodiscard]] static Result alloc(LinearArea& pRegion, const V2::AllocationInfo& pInfo, EXAR_HANDLE* pPtr = EXAR_NULL_HANDLE) noexcept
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

		[[nodiscard]] static Result free(LinearArea& pRegion, const V2::FreeInfo& pInfo, EXAR_HANDLE* pPtr = EXAR_NULL_HANDLE) noexcept
		{
			return Result::TYPE_NOT_SUPPORTED;
		}

		// reset all region, use only when destroy all region at one time
		[[nodiscard]] static Result freeAll(LinearArea& pRegion) noexcept
		{
			if (!pRegion.ram) return Result::ERROR_MEMORY_NULL_HANDLE;

			pRegion.offset = 0;

			return Result::SUCCESS;
		}
	};
}

#endif // !EXAR_ALLOC_TRAITS_HPP

#include "Exar/Internal/Memory.hpp"

Exar::Result Exar::Memory::Heap::createArea(const V2::AreaMemoryCreateInfo& pCreateInfo)
{
	size_t lSize = mAllocatorType == AllocatorType::POOL_ALLOCATOR ? pCreateInfo.slotCount * pCreateInfo.stride : pCreateInfo.size;

	if (lSize == 0) return Result::ERROR_INVALID_SIZE;
	
	// align heap offset to 8
	size_t lAllignOffset = MemoryOperation::alignUp(mOffset, AlignMemory::ALIGN_8);
	// calcul padding
	size_t lSizeWithPadding = (lAllignOffset - mOffset) + lSize;
	
	if (mOffset + lSizeWithPadding > mSize) return Result::ERROR_OUT_OF_MEMORY;

	u8* lHeapBase = reinterpret_cast<u8*>(mHeap);
		
	AnyArea lArea;

	EXAR_HANDLE lVramAdd = VirtualAlloc(lHeapBase + lAllignOffset, lSize, MEM_COMMIT, PAGE_READWRITE);
	if (!lVramAdd) return Result::ERROR_ALLOCATOR_NULL_POINTER;

	if (mAllocatorType == AllocatorType::POOL_ALLOCATOR)
	{
		lArea = PoolArea{
			.region = reinterpret_cast<VRam>(lVramAdd),
			.size = lSize,
			.slotCount = pCreateInfo.slotCount,
			.stride = pCreateInfo.stride,
			.areaType = pCreateInfo.areaType
		};
	}
	else if (mAllocatorType == AllocatorType::LINEAR_ALLOCATOR)
	{
		lArea = LinearArea{
			.region = reinterpret_cast<VRam>(lVramAdd),
			.size = lSize,
			.areaType = pCreateInfo.areaType
		};
	}
	mAreas.push_back(lArea);

	return Result::SUCCESS;
}

Exar::Result Exar::Memory::Heap::clearAreas()
{
	for (auto& lArea : mAreas)
	{
		std::visit([](auto&& lArg) {
			using Type = std::decay_t<decltype(lArg)>;
			
			if constexpr (std::is_same_v<Type, PoolArea>) 
			{
				lArg.region = EXAR_NULL_HANDLE;
				lArg.cursor = 0;
				lArg.freeHead = EXAR_NULL_HANDLE;
			}
			else if constexpr (std::is_same_v<Type, LinearArea>) 
			{
				lArg.region = EXAR_NULL_HANDLE;
				lArg.offset = 0;
			}
			else 
			{
				static_assert(false, "Area Type not defined");
			}

		}, lArea);
	}

	return Result::SUCCESS;
}

Exar::Result Exar::Memory::Heap::findArea(AreaMemoryType lAreaType, VRam* pVram)
{
	if (!pVram) return Result::NULL_POINTER;

	for (auto& lArea : mAreas)
	{
		auto lShouldReturn = std::visit([&](auto&& lArg) -> bool {
			if (lArg.areaType == lAreaType)
			{
				*pVram = lArg.region;
				return true;
			}

			return false;
		}, lArea);

		if (lShouldReturn) return Result::SUCCESS;
	}

	return Result::ERROR_RESSOURCE_TYPE;
}

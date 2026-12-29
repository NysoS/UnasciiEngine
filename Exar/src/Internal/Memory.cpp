#include "Exar/Internal/Memory.hpp"

Exar::Result Exar::Memory::Heap::createRegion(const V2::RegionMemoryCreateInfo& pCreateInfo)
{
	size_t lStrideAlign = mAllocatorType == AllocatorType::POOL_ALLOCATOR ? MemoryOperation::sizeOfAlign(pCreateInfo.stride) : 0;
	size_t lSize = mAllocatorType == AllocatorType::POOL_ALLOCATOR ? pCreateInfo.slotCount * lStrideAlign : pCreateInfo.size;

	if (lSize == 0) return Result::ERROR_INVALID_SIZE;
	
	// align heap offset to 4096 kio (4ko)
	size_t lAllignOffset = MemoryOperation::alignUp(mOffset, AlignMemory::ALIGN_PAGE);
	// calcul padding
	size_t lSizeWithPadding = (lAllignOffset - mOffset) + lSize;
	
	if (mOffset + lSizeWithPadding > mSize) return Result::ERROR_OUT_OF_MEMORY;

	u8* lHeapBase = reinterpret_cast<u8*>(mHeap);
		
	AnyRegion lRegion;

	EXAR_HANDLE lVramAdd = VirtualAlloc(lHeapBase + lAllignOffset, lSize, MEM_COMMIT, PAGE_READWRITE);
	if (!lVramAdd) return Result::ERROR_ALLOCATOR_NULL_POINTER;

	if (mAllocatorType == AllocatorType::POOL_ALLOCATOR)
	{
		lRegion = PoolArea{
			.ram = reinterpret_cast<VRam>(lVramAdd),
			.size = lSize,
			.slotCount = pCreateInfo.slotCount,
			.stride = lStrideAlign,
			.regionType = pCreateInfo.regionType
		};
	}
	else if (mAllocatorType == AllocatorType::LINEAR_ALLOCATOR)
	{
		lRegion = LinearArea{
			.ram = reinterpret_cast<VRam>(lVramAdd),
			.size = lSize,
			.regionType = pCreateInfo.regionType
		};
	}
	mRegions.push_back(lRegion);
	mOffset += lSizeWithPadding;

	return Result::SUCCESS;
}

Exar::Result Exar::Memory::Heap::clearAreas()
{
	for (auto& lArea : mRegions)
	{
		std::visit([](auto&& lArg) {
			using Type = std::decay_t<decltype(lArg)>;
			
			if constexpr (std::is_same_v<Type, PoolArea>) 
			{
				lArg.ram = EXAR_NULL_HANDLE;
				lArg.cursor = 0;
				lArg.freeHead = EXAR_NULL_HANDLE;
			}
			else if constexpr (std::is_same_v<Type, LinearArea>) 
			{
				lArg.ram = EXAR_NULL_HANDLE;
				lArg.offset = 0;
			}
			else 
			{
				static_assert(false, "Region Type not defined");
			}

		}, lArea);
	}

	return Result::SUCCESS;
}

Exar::Result Exar::Memory::Heap::findRegion(RegionMemoryType pRegionType, RegionPtr* pRegion)
{
	if (!pRegion) return Result::ERROR_INVALID_ARG;

	for (auto& lRegion : mRegions)
	{
		auto lShouldReturn = std::visit([&](auto&& lArg) -> bool {
			if (lArg.regionType == pRegionType)
			{
				*pRegion = &lRegion;
				return true;
			}

			return false;
			}, lRegion);

		if (lShouldReturn) return Result::SUCCESS;
	}

	return Result::ERROR_RESSOURCE_TYPE;
}

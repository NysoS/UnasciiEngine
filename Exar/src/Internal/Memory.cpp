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
		};
	}
	mArea.push_back(lArea);

	return Result::SUCCESS;
}

Exar::Result Exar::Memory::Heap::clearArea()
{
	return Result::SUCCESS;
}

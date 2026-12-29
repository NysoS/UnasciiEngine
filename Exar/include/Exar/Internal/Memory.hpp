#ifndef EXAR_MEMORY_HPP
#define EXAR_MEMORY_HPP

#include "Exar/MinimalCore.hpp"
#include "Exar/Descriptor.hpp"

namespace Exar::Memory
{
	struct PoolArea
	{
		VRam ram;
		size_t size = 0;
		size_t slotCount = 0;
		size_t cursor = 0;
		size_t stride = 0;
		EXAR_HANDLE freeHead = EXAR_NULL_HANDLE;
		RegionMemoryType regionType;
	};

	struct LinearArea
	{
		VRam ram;
		size_t size = 0;
		size_t offset = 0;
		RegionMemoryType regionType;
	};

	using AnyRegion = std::variant<PoolArea, LinearArea>;
	using RegionPtr = AnyRegion*;

	class Heap
	{
		friend class DeviceMemory;
	public:
		Heap() = default;

		Result createRegion(const V2::RegionMemoryCreateInfo& pCreateInfo);
		Result clearAreas();

		Result findRegion(RegionMemoryType lRegionType, RegionPtr* pRegion);
	private:

		VRam mHeap = EXAR_NULL_HANDLE;
		size_t mSize = 0;
		size_t mMaxSize = 0;
		size_t mOffset = 0;
		std::vector<AnyRegion> mRegions{};
		AllocatorType mAllocatorType;
		HeapMemoryType mType;
	};
}

namespace Exar::MemoryOperation {
	inline size_t alignUp(size_t pOffset, AlignMemory pAlign) noexcept {
		size_t lAlignValue = (size_t)pAlign;
		return (pOffset + (lAlignValue - 1)) & ~(lAlignValue - 1);
	}

	inline size_t alignDown(size_t pOffset, AlignMemory pAlign) noexcept {
		size_t lAlignValue = (size_t)pAlign;
		return pOffset & ~(lAlignValue - 1);
	}

	inline size_t sizeOfAlign(size_t pOffset) noexcept {
		return alignUp(pOffset, AlignMemory::ALIGN_8);
	}
}

#endif // !EXAR_MEMORY_HPP

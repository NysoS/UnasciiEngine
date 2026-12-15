#ifndef EXAR_MEMORY_HPP
#define EXAR_MEMORY_HPP

#include "Exar/MinimalCore.hpp"
#include "Exar/Descriptor.hpp"

namespace Exar::Memory
{
	struct PoolArea
	{
		VRam region;
		size_t size = 0;
		size_t slotCount = 0;
		size_t cursor = 0;
		size_t stride = 0;
		EXAR_HANDLE freeHead = EXAR_NULL_HANDLE;
		AreaMemoryType areaType;
	};

	struct LinearArea
	{
		VRam region;
		size_t size = 0;
		size_t offset = 0;
		AreaMemoryType areaType;
	};

	using AnyArea = std::variant<PoolArea, LinearArea>;

	class Heap
	{
		friend class DeviceMemory;
	public:
		Heap() = default;

		Result createArea(const V2::AreaMemoryCreateInfo& pCreateInfo);
		Result clearAreas();
		Result findArea(AreaMemoryType lAreaType, VRam* pVram);
	private:

		VRam mHeap = EXAR_NULL_HANDLE;
		size_t mSize = 0;
		size_t mMaxSize = 0;
		size_t mOffset = 0;
		std::vector<AnyArea> mAreas{};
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
}

#endif // !EXAR_MEMORY_HPP

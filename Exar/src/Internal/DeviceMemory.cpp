#include "Exar/Internal/DeviceMemory.hpp"
#include "Exar/Internal/Memory.hpp"
#include "Exar/Internal/AreaMemory.hpp"

#include <stdexcept>
#include <iostream>

Exar::DeviceMemory::DeviceMemory(size_t pSize)
{
}

Exar::DeviceMemory::~DeviceMemory()
{
}

[[nodiscard]] Exar::Result Exar::DeviceMemory::createMemory(const V2::DeviceMemoryCreateInfo& pDeviceMemoryCreateInfo)
{
	if (pDeviceMemoryCreateInfo.areaMemoryInfo == EXAR_NULL_HANDLE) return Result::ERROR_MEMORY_ALLOCATION;
	if (pDeviceMemoryCreateInfo.size == 0) return Result::ERROR_INVALID_SIZE;

	EXAR_HANDLE lVram = VirtualAlloc(NULL, pDeviceMemoryCreateInfo.size, MEM_RESERVE, PAGE_READWRITE);
	if (!lVram) return Result::ERROR_MEMORY_CREATION;

	mMemoryInfo.vram = static_cast<VRam>(lVram);
	mMemoryInfo.size = pDeviceMemoryCreateInfo.size;

	return Result::SUCCESS;
}

Exar::Result Exar::DeviceMemory::clearMemory()
{
	if (mMemoryInfo.vram == EXAR_NULL_HANDLE) return Result::ERROR_MEMORY_CLEANUP;

	auto lSuccess = VirtualFree(static_cast<void*>(mMemoryInfo.vram), 0, MEM_RELEASE);
	if (!lSuccess) return Result::ERROR_MEMORY_CLEANUP;

	mMemoryInfo.vram = EXAR_NULL_HANDLE;
	return Result::SUCCESS;
}

Exar::Result Exar::DeviceMemory::createAreaMemory(const AreaMemoryCreateInfo& pAreaCreateInfo, VRam lVram)
{
	std::cout << "createAreaMemory" << std::endl;
	if (!pAreaCreateInfo.pageMemory) return Result::ERROR_INVALID_ARG;

	switch (pAreaCreateInfo.areaType)
	{
	case AreaMemoryType::SWAPCHAIN:
		std::cout << "Type SWAPCHAIN" << std::endl;
		mSwapchainArea = std::make_unique<AreaMemory>();
		return mSwapchainArea->createMemory(pAreaCreateInfo, lVram);
	case AreaMemoryType::COMMAND_POOL:
		std::cout << "Type COMMAND POOL" << std::endl;
		mCommandPoolArea = std::make_unique<AreaMemory>();
		return mCommandPoolArea->createMemory(pAreaCreateInfo, lVram);
	case AreaMemoryType::FENCE:
		std::cout << "Type FENCE" << std::endl;
		mFenceArea = std::make_unique<AreaMemory>();
		return mFenceArea->createMemory(pAreaCreateInfo, lVram);
	case AreaMemoryType::SEMAPHORE:
		std::cout << "Type SEMAPHORE" << std::endl;
		mSemaphoreArea = std::make_unique<AreaMemory>();
		return mSemaphoreArea->createMemory(pAreaCreateInfo, lVram);
	case AreaMemoryType::IMAGE:
		std::cout << "Type IMAGE" << std::endl;
		mImageArea = std::make_unique<AreaMemory>();
		return mImageArea->createMemory(pAreaCreateInfo, lVram);
	case AreaMemoryType::IMAGEVIEW:
		std::cout << "Type IMAGE VIEW" << std::endl;
		mImageViewArea = std::make_unique<AreaMemory>();
		return mImageViewArea->createMemory(pAreaCreateInfo, lVram);
	case AreaMemoryType::QUEUE:
		std::cout << "Type QUEUE" << std::endl;
		mQueueArea = std::make_unique<AreaMemory>();
		return mQueueArea->createMemory(pAreaCreateInfo, lVram);
	default:
		break;
	}
}

Exar::AreaMemory* Exar::DeviceMemory::getAreaMemory(const RegionMemoryType& pAreaType) const
{
	switch (pAreaType)
	{
	case AreaMemoryType::SWAPCHAIN:
		return mSwapchainArea.get();
	case AreaMemoryType::COMMAND_POOL:
		return mCommandPoolArea.get();
	case AreaMemoryType::FENCE:
		return mFenceArea.get();
	case AreaMemoryType::SEMAPHORE:
		return mSemaphoreArea.get();
	case AreaMemoryType::IMAGE:
		return mImageArea.get();
	case AreaMemoryType::IMAGEVIEW:
		return mImageViewArea.get();
	case AreaMemoryType::QUEUE:
		return mQueueArea.get();
	default:
		break;
	}

	return nullptr;
}

Exar::Result Exar::DeviceMemory::findRegion(const V2::FindRegionAddressInfo& pFindRegionInfo, Memory::RegionPtr* pRegion)
{
	if (!pRegion) return Result::NULL_POINTER;

	u32 lHeapMemoryType = static_cast<u32>(pFindRegionInfo.heapType);
	Memory::Heap lHeap = mMemoryInfo.heaps[lHeapMemoryType];

	return lHeap.findRegion(pFindRegionInfo.regionType, pRegion);
}

Exar::Result Exar::DeviceMemory::createHeap(const V2::HeapCreateInfo& pCreateInfo)
{
	if (pCreateInfo.size == 0) return Result::ERROR_INVALID_SIZE;

	u32 lHeapMemoryType = static_cast<u32>(pCreateInfo.type);
	
	u8* lVram = reinterpret_cast<u8*>(mMemoryInfo.vram);

	size_t lAlignOffset = MemoryOperation::alignUp(mMemoryInfo.offset, AlignMemory::ALIGN_8);
	size_t lSizeWithPadding = (lAlignOffset - mMemoryInfo.offset) + pCreateInfo.size;

	if (lSizeWithPadding + mMemoryInfo.offset > mMemoryInfo.size) return Result::ERROR_OUT_OF_MEMORY;

	Memory::Heap lHeap{};
	lHeap.mType = pCreateInfo.type;
	lHeap.mAllocatorType = pCreateInfo.allocatorType;
	lHeap.mMaxSize = pCreateInfo.size;
	lHeap.mHeap = reinterpret_cast<VRam>(lVram + lAlignOffset);
	lHeap.mRegions.reserve(pCreateInfo.regionCount);

	for (u32 i = 0; i < pCreateInfo.regionCount; ++i)
	{
		Result lResultAreaCreated = lHeap.createRegion(pCreateInfo.pRegions[i]);
		if (lResultAreaCreated != Result::SUCCESS) return lResultAreaCreated;
	}

	mMemoryInfo.heaps[lHeapMemoryType] = std::move(lHeap);

	mMemoryInfo.offset += lSizeWithPadding;

	return Result::SUCCESS;
}

Exar::Result Exar::DeviceMemory::clearHeaps()
{
	for (Memory::Heap& lHeap : mMemoryInfo.heaps)
	{
		Result lResultAreasClear = lHeap.clearAreas();
		if (lResultAreasClear != Result::SUCCESS) return lResultAreasClear;
		lHeap.mRegions.clear();
		lHeap.mOffset = 0;
		lHeap.mHeap = EXAR_NULL_HANDLE;
	}

	return Result::SUCCESS;
}

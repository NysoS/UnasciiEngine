#ifndef EXAR_DESCRIPTOR_HPP
#define EXAR_DESCRIPTOR_HPP

#include "Exar/Exar.hpp"
#include "Exar/MinimalCore.hpp"

namespace Exar {
	struct PageMemoryCreateInfo
	{
		size_t size;
		MemoryModeFlags mode = MemoryModeFlagBits::READ | MemoryModeFlagBits::WRITE;
	};

	namespace V2 {
		struct AllocationInfo {
			size_t size;
			AlignMemory align = AlignMemory::ALIGN_8;
			HeapMemoryType heapType;
			RegionMemoryType regionType;
		};

		struct FreeInfo {
			size_t size;
			HeapMemoryType heapType;
			RegionMemoryType regionType;
		};

		struct FindRegionAddressInfo {
			HeapMemoryType heapType;
			RegionMemoryType regionType;
		};

		struct EXA_API HeapCreateInfo {
			// a voir pour le user mode
			HeapMemoryType type;
			AllocatorType allocatorType;
			size_t size = 0;
			u32 regionCount = 0;
			const RegionMemoryCreateInfo* pRegions;
		};

		struct EXA_API RegionMemoryCreateInfo {
			RegionMemoryType regionType;
			size_t size = 0;
			size_t slotCount = 0; // only for pool allocators
			size_t stride = 0; // only for pool allocator
		};

		struct EXA_API DeviceMemoryCreateInfo {
			size_t size = 0;
			u32 heapCount = 0;
			const HeapCreateInfo* pHeaps;
		};
	}

	struct AreaMemoryCreateInfo
	{
		MemoryModeFlags mode;
		RegionMemoryType areaType;
		u32 pageCount = 1;
		size_t size;
		const PageMemoryCreateInfo* pageMemory;
	};

	struct DeviceMemoryCreateInfo
	{
		MemoryType memoryType;
		u32 areaCount;
		const AreaMemoryCreateInfo* areaMemory;
	};

	struct EXA_API AllocatorCreateInfo
	{
		size_t totalSize = 0;
		AlignMemory align = AlignMemory::ALIGN_32;
		RegionMemoryType areaType = RegionMemoryType::NONE;
		u32	pageIndex = 0;
		AllocationMode mode = AllocationMode::ALLOC_HEAP;
	};

	struct EXA_API AttachmentDesc
	{
		PixelFormat imageFormat;
		u8 samples = 0x01;
		AttachmentLoadOp loadOp = AttachmentLoadOp::LOAD_OP_NONE;
		AttachmentStoreOp storeOp = AttachmentStoreOp::STORE_OP_NONE;
		AttachmentLoadOp stencilLoadOp = AttachmentLoadOp::LOAD_OP_NONE;
		AttachmentStoreOp stencilStoreOp = AttachmentStoreOp::STORE_OP_NONE;
		ImageLayout initialLayout = ImageLayout::UNDEFINED;
		ImageLayout finalLayout = ImageLayout::UNDEFINED;
	};

	struct EXA_API ImageCreateInfo
	{
		u32 width = 0;
		u32 height = 0;
		AlignMemory align = AlignMemory::ALIGN_32;
		AllocationMode allocLocation = AllocationMode::ALLOC_HEAP;
	};

	struct EXA_API ImageSubresource
	{
		ImageAspectMask aspectMask;
		u32 baseMipLevel = 0;
		u32 levelCount = 1;
	};

	struct EXA_API ImageViewCreateInfo
	{
		Image image;
		ImageViewType viewType = ImageViewType::VIEW_2D;
		PixelFormat format;
		ImageSubresource subresource;
	};

	struct MemoryRequirement
	{
		size_t sizeInBytes;
		AlignMemory align;
	};

	struct EXA_API AttachmentReference
	{
		u32 attachment;
		ImageLayout layout;
	};

	struct EXA_API SubpassDescription
	{
		PipelineBindPoint pipelineBindPoint;
		u32 colorAttachmentCount;
		AttachmentReference* colorAttachments;
	};

	struct EXA_API RenderPassInfo
	{
		const u32 attachmentCount;
		const AttachmentDesc* attachments;
		const u32 subpassCount;
		const SubpassDescription* subpasses;
	};

	struct EXA_API SwapchainCreateInfo
	{
		Surface surface;
		u32 minImageCount;

		PixelFormat imageFormat;
		ColorSpace imageColor;
		PresentationMode presentMode;

		struct Extent2D<u32> extent;

		ImageUsageFlags imageUsage;
		SharingMode imageSharingMode;
		u8 useVSync = 0;
		u8 clipped = 0;
	};

	struct EXA_API FramebufferCreateInfo
	{
		void* renderPass;
		ImageView* attachments;
		u32 attachmentCount;
		u32 width, height;
		u32 layer;
	};

	struct EXA_API QueueCreateInfo
	{
		QueueFamily family;
		std::function<void(std::stop_token, Queue)> proc;
	};

	struct EXA_API CommandPoolCreateInfo
	{
		RegionMemoryType type;
		QueueFamily family;
		CommandPoolFlags flags;
	};

	struct EXA_API CommandBufferAllocateInfo
	{
		CommandPool commandPool;
		// todo make level command buffer
		uint32_t commandBufferCount;
	};

	struct EXA_API SubmitInfo
	{
		u32 commandBufferCount;
		CommandBuffer* pCommandBuffers;
		u32 waitSemaphoreCount;
		Semaphore* pWaitSemaphores;
		u32 signalSemaphoreCount;
		Semaphore* pSignalSemaphores;
	};

	struct EXA_API CommandBufferBeginInfo
	{
		// TODO : add fields
		CommandBufferUsageFlags flags;
	};

	struct EXA_API FenceCreateInfo
	{
		FenceCreateFlags flags = FenceCreateFlags::UNSIGNALED_BIT;
	};

	// no used because only flags is used on vulkan and is always 0, and i dont't need type variable
	/*struct EXA_API SemaphoreCreateInfo 
	{
	};*/

	struct EXA_API PresentInfo
	{
		u32 waitSemaphoreCount;
		Semaphore* pWaitSemaphores;
		u32 swapchainCount;
		Swapchain* pSwapchains;
		u32* pImageIndices;
		// temp
		Semaphore pPresentDoneSemaphore;
	};

	struct FindRessourceInfo // to remove
	{
		RessourceType ressourceType;
		SearchPageFlag searchPageFlag;
		RegionMemoryType areaMemoryType;
		QueueFamily family;
		uint32_t pageCount;
		uint32_t pageStartIndex;
	};
}

#endif // !EXAR_DESCRIPTOR_HPP

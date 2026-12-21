#ifndef EXAR_DEVICE_MEMORY_HPP
#define EXAR_DEVICE_MEMORY_HPP

#include "Exar/MinimalCore.hpp"
#include "Exar/Internal/Memory.hpp"

namespace Exar
{
	struct AreaMemoryCreateInfo;

	class DeviceMemory final
	{
	public:
		explicit DeviceMemory(size_t pSize);
		~DeviceMemory();

		[[nodiscard]] Result createMemory(const V2::DeviceMemoryCreateInfo& pDeviceMemoryCreateInfo);
		[[nodiscard]] Result clearMemory();

		Result createAreaMemory(const AreaMemoryCreateInfo& pAreaCreateInfo, VRam lVram);

		DeviceMemory(const DeviceMemory&) = delete;
		DeviceMemory& operator=(const DeviceMemory&) = delete;

		AreaMemory* getAreaMemory(const RegionMemoryType& pAreaType) const;

		inline std::vector<const AreaMemory*> getAreaFamilies() noexcept {
			return {
				mSwapchainArea.get(),
				mCommandPoolArea.get(),
				mFenceArea.get(),
				mSemaphoreArea.get(),
				mImageArea.get(),
				mImageViewArea.get(),
				mQueueArea.get()
			};
		}

		[[nodiscard]] Result findRegion(const V2::FindRegionAddressInfo& pFindRegionInfo, Memory::RegionPtr* pRegion);
	private:
		Result createHeap(const V2::HeapCreateInfo& pCreateInfo);
		Result clearHeaps();

		std::unique_ptr<AreaMemory> mSwapchainArea;
		std::unique_ptr<AreaMemory> mCommandPoolArea;
		std::unique_ptr<AreaMemory> mFenceArea;
		std::unique_ptr<AreaMemory> mSemaphoreArea;
		std::unique_ptr<AreaMemory> mImageArea;
		std::unique_ptr<AreaMemory> mImageViewArea;
		std::unique_ptr<AreaMemory> mQueueArea;

		struct MemoryInfo {
			VRam vram = EXAR_NULL_HANDLE;
			size_t offset = 0;
			size_t size = 0;
			std::array<Memory::Heap, static_cast<size_t>(HeapMemoryType::COUNT)> heaps{}; // static_cas<std::to_underlying<E>>(e) en cpp23
		} mMemoryInfo;
	};
}

#endif // !EXAR_DEVICE_MEMORY_HPP

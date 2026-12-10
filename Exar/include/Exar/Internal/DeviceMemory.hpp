#ifndef EXAR_DEVICE_MEMORY_HPP
#define EXAR_DEVICE_MEMORY_HPP

#include "Exar/MinimalCore.hpp"

namespace Exar
{
	class AreaMemory;
	struct AreaMemoryCreateInfo;

	class DeviceMemory final
	{
	public:
		explicit DeviceMemory(size_t pSize);
		~DeviceMemory();

		[[nodiscard]] Result createMemory(const V2::DeviceMemoryCreateInfo& pDeviceMemoryCreateInfo);
		[[nodiscard]] Result clearMemory();

		Result createAreaMemory(const AreaMemoryCreateInfo& pAreaCreateInfo, Memory lVram);
		Memory clearAreaMemory();

		DeviceMemory(const DeviceMemory&) = delete;
		DeviceMemory& operator=(const DeviceMemory&) = delete;

		AreaMemory* getAreaMemory(const AreaMemoryType& pAreaType) const;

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

	private:
		std::unique_ptr<AreaMemory> mSwapchainArea;
		std::unique_ptr<AreaMemory> mCommandPoolArea;
		std::unique_ptr<AreaMemory> mFenceArea;
		std::unique_ptr<AreaMemory> mSemaphoreArea;
		std::unique_ptr<AreaMemory> mImageArea;
		std::unique_ptr<AreaMemory> mImageViewArea;
		std::unique_ptr<AreaMemory> mQueueArea;

		struct MemoryInfo {
			Memory vram = EXAR_NULL_HANDLE;
			std::array<V2::AreaMemory, static_cast<size_t>(V2::AreaMemoryType::COUNT)> areas; // static_cas<std::to_underlying<E>>(e) en cpp23
		} mMemoryInfo;
	};
}

#endif // !EXAR_DEVICE_MEMORY_HPP

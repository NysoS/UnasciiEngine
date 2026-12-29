#ifndef EXAR_ALLOCATOR_HPP
#define EXAR_ALLOCATOR_HPP

#include "Exar/MinimalCore.hpp"
#include "Exar/Descriptor.hpp"

#ifdef _DEBUG
#include <iostream>
#define LOG_ALLOC(type, value) \
	std::cout << type << " [ " << value << " ] " << std::endl
#else 
#define LOG_ALLOC(type, value)
#endif

namespace Exar
{
	class DeviceMemory;
	class IRessource;
	class AreaMemory;

	class Allocator // make a handle pointer
	{
	public:
		explicit Allocator();
		~Allocator();

		Allocator(const Allocator&) = delete;
		Allocator& operator=(const Allocator&) = delete;

		Result createDeviceMemory(const DeviceMemoryCreateInfo& pDeviceMemoryCreateInfo);

		EXAR_HANDLE alloc(const AllocatorCreateInfo& pDesc, const MemoryRequirement& pRequirement) noexcept;
		bool dealloc(EXAR_HANDLE pRessource, const AllocatorCreateInfo& pDesc) noexcept;

		size_t getMemoryAreaSizeRemaining(const RegionMemoryType mAreaType) const noexcept;
		EXAR_HANDLE findRessource(const FindRessourceInfo& pFindInfo) const noexcept;

		[[discard]] Result alloc(DeviceMemory* pDeviceMemory, const V2::AllocationInfo& pInfo, EXAR_HANDLE* pPtr) noexcept;
		[[discard]] Result free(DeviceMemory* pDeviceMemory, const V2::FreeInfo& pInfo, EXAR_HANDLE* pPtr) noexcept;

	private:
		std::unique_ptr<DeviceMemory> mVram; // Move on device
		size_t mOffset;
		size_t mMemorySizeRemaining;
	};
}

#endif // !EXAR_ALLOCATOR_HPP

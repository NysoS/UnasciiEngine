#include "Exar/Internal/Memory.hpp"

Exar::Result Exar::Memory::Heap::createArea(const V2::AreaMemoryCreateInfo& pCreateInfo)
{
	if (pCreateInfo.size == 0) return Result::ERROR_INVALID_SIZE;

	return Result::SUCCESS;
}

Exar::Result Exar::Memory::Heap::clearArea()
{
	return Result::SUCCESS;
}

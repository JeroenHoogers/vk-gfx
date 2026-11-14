// Copyright(c) 2026, Jeroen Hoogers
// Distributed under the MIT License (http://opensource.org/licenses/MIT)

#pragma once

#include <vulkan/vulkan.h>
#include <vector>
#include "types.h" // needed for CommandBuffer
#include "detail/vma.h"

namespace gfx {
	struct Device;

	struct Buffer {
		VkBuffer handle = VK_NULL_HANDLE;
		VmaAllocation allocation = VK_NULL_HANDLE;
		VkDeviceSize size = 0;
	};

	struct MappedBuffer {
		Buffer buffer;
		void* mapped = nullptr;
	};

	typedef std::vector<Buffer> MultiBuffer;

	struct MappedMultiBuffer {
		MultiBuffer buffers;
		std::vector<void*> mapped = {};
	};

	struct BufferDesc{
		VkBufferUsageFlags usage;
		VkMemoryPropertyFlags requiredProperties;
		VkMemoryPropertyFlags preferredProperties = 0;
		VkSharingMode sharingMode = VK_SHARING_MODE_EXCLUSIVE;
		VmaAllocatorCreateFlags allocFlags = 0;
	};

	namespace detail {
		Buffer create_buffer_impl(Device* device, const BufferDesc& params, VkDeviceSize size, VmaAllocationInfo* allocationInfo);
	}

	[[nodiscard]] Buffer create_buffer(Device* device, const BufferDesc& params, uint64_t size);
	[[nodiscard]] Buffer create_and_upload_buffer(Device* device, const void* data, const BufferDesc& params, uint64_t size);

	void resize_buffer(Device* device, Buffer& buffer, const BufferDesc& params, uint64_t size);
	void resize_buffer(Device* device, MappedBuffer& buffer, const BufferDesc& params, uint64_t size);

	[[nodiscard]] MappedBuffer create_mapped_buffer(Device* device, const BufferDesc& params, uint64_t size);
	[[nodiscard]] MappedMultiBuffer create_mapped_buffers(Device* device, const BufferDesc& params, uint64_t size, uint32_t count);

	[[nodiscard]] MultiBuffer create_buffers(Device* device, const BufferDesc& params, uint64_t size, uint32_t count);
	[[nodiscard]] MultiBuffer create_and_upload_buffers(Device* device, const void* data, const BufferDesc& params, uint64_t size, uint32_t count);

	void copy_buffer(CommandBuffer commands, const Buffer& src, const Buffer& dst);

	void destroy_buffer(Device* device, Buffer& buffer);
	void destroy_buffer(Device* device, MappedBuffer& buffer);
	void destroy_buffers(Device* device, MultiBuffer& buffer);
}

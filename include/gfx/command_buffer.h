// Copyright(c) 2026, Jeroen Hoogers
// Distributed under the MIT License (http://opensource.org/licenses/MIT)

#pragma once

#include <cstdint>
#include <vector>
#include <vulkan/vulkan.h>
#include "buffer.h" // needed for Buffer
#include "types.h"  // needed for CommandBuffer / Semaphore / Fence
#include "device.h" // needed for Queue

namespace gfx
{
	struct Device;
	struct Window;
	struct Mesh;

	namespace detail {
		[[nodiscard]] VkCommandBuffer create_command_buffer(Device* device, VkCommandPool pool);
		std::vector<VkCommandBuffer> create_command_buffers(Device* device, VkCommandPool pool, uint32_t count = 1);
		void begin_commands(VkCommandBuffer commands, VkCommandBufferUsageFlags flags = 0);

		VkCommandBuffer begin_one_time_commands(Device* device);
		void end_one_time_commands(Device* device, VkCommandBuffer commandBuffer);
	}

	struct SubmitParams { // TODO: avoid vector allocs?
		Queue queue;
		std::vector<Semaphore> waitSemaphores = {};
		std::vector<VkPipelineStageFlags> waitStages = {};
		std::vector<Semaphore> signalSemaphores = {};
		Fence completedFence = nullptr;
	};

	[[nodiscard]] CommandBuffer create_command_buffer(Device* device);
	[[nodiscard]] std::vector<CommandBuffer> create_command_buffers(Device* device, uint32_t count);
	[[nodiscard]] CommandBuffer begin_commands(Window* window);
	CommandBuffer begin_commands(CommandBuffer commandBuffer);

	void end_commands(CommandBuffer commands);

	// dynamic states — core since Vulkan 1.0 (no extension required)
	void set_viewport(CommandBuffer commands, VkViewport viewport, uint32_t index = 0, uint32_t count = 1);
	void set_viewport(CommandBuffer commands, std::span<VkViewport> viewports);
	void set_scissor(CommandBuffer commands, VkRect2D scissor, uint32_t index = 0, uint32_t count = 1);
	void set_scissor(CommandBuffer commands, std::span<VkRect2D> scissors);
	void set_line_width(CommandBuffer commands, float lineWidth);
	void set_depth_bias(CommandBuffer commands, float depthBiasConstantFactor, float depthBiasClamp, float depthBiasSlopeFactor);
	void set_depth_bounds(CommandBuffer commands, float minDepthBounds, float maxDepthBounds);
	void set_blend_constants(CommandBuffer commands, const float blendConstants[4]);
	void set_stencil_compare_mask(CommandBuffer commands, VkStencilFaceFlags faceMask, uint32_t compareMask);
	void set_stencil_write_mask(CommandBuffer commands, VkStencilFaceFlags faceMask, uint32_t writeMask);
	void set_stencil_reference(CommandBuffer commands, VkStencilFaceFlags faceMask, uint32_t reference);

	// dynamic states — VK_EXT_extended_dynamic_state; promoted to core in Vulkan 1.3
	void set_front_face(CommandBuffer commands, VkFrontFace frontFace);
	void set_primitive_topology(CommandBuffer commands, VkPrimitiveTopology primitiveTopology);
	void set_cull_mode(CommandBuffer commands, VkCullModeFlags cullMode);
	void set_depth_test_enable(CommandBuffer commands, bool depthTestEnable);
	void set_depth_write_enable(CommandBuffer commands, bool depthWriteEnable);
	void set_depth_compare_op(CommandBuffer commands, VkCompareOp depthCompareOp);

	void dispatch(CommandBuffer commands, uint32_t groupCountX, uint32_t groupCountY = 1, uint32_t groupCountZ = 1);
	void dispatch_indirect(CommandBuffer commands, const Buffer& indirectBuffer, uint32_t offset = 0);

	void draw(CommandBuffer commands, const Mesh* mesh, uint32_t vertexCount, uint32_t instanceCount = 1, uint32_t firstVertex = 0, uint32_t firstInstance = 0);

	void draw_indexed(CommandBuffer commands, const Mesh* mesh, uint32_t indexCount, uint32_t instanceCount = 1, uint32_t firstIndex = 0, int32_t vertexOffset = 0, uint32_t firstInstance = 0);

	void draw_indirect(CommandBuffer commands, const Mesh* mesh, const Buffer& indirectBuffer, uint32_t drawCount, uint32_t offset = 0);
	void draw_indexed_indirect(CommandBuffer commands, const Mesh* mesh, const Buffer& indirectBuffer, uint32_t drawCount, uint32_t offset = 0);

	void submit(const CommandBuffer commands, const SubmitParams& params);

	// TODO: allow for multiple command buffers
	void submit_and_present(Device* device, const SwapchainFrame& frame, const CommandBuffer commands);
	void submit_and_present(Device* device, const SwapchainFrame& frame, const CommandBuffer commands, const SubmitParams& params);

} // namespace gfx

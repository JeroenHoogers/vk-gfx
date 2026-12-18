// Copyright(c) 2026, Jeroen Hoogers
// Distributed under the MIT License (http://opensource.org/licenses/MIT)

#pragma once

#include "types.h"
#include <variant>
#include <vector>
#include <vulkan/vulkan.h>
#include "resource.h"
#include "swapchain.h"

namespace gfx
{
	struct Device;
	struct RenderPass;
	struct VertexLayout;

	struct DepthStencilDesc
	{
		VkBool32 depthTestEnable = VK_FALSE;
		VkBool32 depthWriteEnable = VK_FALSE;
		VkCompareOp depthCompareOp = VK_COMPARE_OP_LESS;
		VkBool32 depthBoundsTestEnable = VK_FALSE;
		VkBool32 stencilTestEnable = VK_FALSE;
		VkStencilOpState front = {};
		VkStencilOpState back = {};
		const void* pNext = nullptr;
	};

	struct RasterizerDesc
	{
		VkBool32 enableDepthClamp = VK_FALSE;
		VkBool32 enableRasterizerDiscard = VK_FALSE;
		VkPolygonMode polygonMode = VK_POLYGON_MODE_FILL;
		VkCullModeFlags cullMode = VK_CULL_MODE_BACK_BIT;
		VkFrontFace frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
		float lineWidth = 1.0f;
		const void* pNext = nullptr;
	};

	struct MultisamplingDesc
	{
		VkBool32 enableSampleShading = VK_FALSE;
		float minSampleShading = 1.0f;
		VkBool32 enableAlphaToCoverage = VK_FALSE;
		VkBool32 enableAlphaToOne = VK_FALSE;
		const void* pNext = nullptr;
	};

	struct InputAssemblyDesc
	{
		VkPrimitiveTopology topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
		VkBool32 restart_enable = VK_FALSE;
		const void* pNext = nullptr;
	};

	struct ViewportStateDesc
	{
		VkExtent2D extent;
		const void* pNext = nullptr;
	};

	struct BlendParams
	{
		VkBool32 enableBlend = VK_FALSE;
		const void* pNext = nullptr;
	};

	typedef std::vector<uint32_t> SpirvCode;

	struct PipelineLayoutDesc
	{
		std::vector<ResourceSetLayout> resourceSetLayouts = {};
		std::vector<PushConstantRange> pushConstants = {};
	};

	struct PipelineLayout
	{
		VkPipelineLayout handle = VK_NULL_HANDLE;
		std::vector<PushConstantRange> pushConstants = {};
	};

	using PipelineLayoutSrc = std::variant<PipelineLayout, PipelineLayoutDesc>;

	struct GraphicsPipelineParams
	{
		ShaderModule vertexModule = VK_NULL_HANDLE;
		ShaderModule fragmentModule = VK_NULL_HANDLE;
		ShaderModule geometryModule = VK_NULL_HANDLE;
		SpirvCode vertexSpirv = {};
		SpirvCode fragmentSpirv = {};
		SpirvCode geometrySpirv = {};
		RenderPass* renderPass = nullptr; // if nullptr -> use default device render pass
		PipelineLayoutSrc layout = PipelineLayoutDesc{};
		VertexLayout* vertexLayout = nullptr;
		InputAssemblyDesc inputAssembly = {};
		ViewportStateDesc viewport = {};
		RasterizerDesc rasterizer = {};
		MultisamplingDesc multisampling = {};
		DepthStencilDesc depthStencil = {};
		BlendParams blending = {};
		std::vector<VkDynamicState> dynamicStates = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR };
		const void* pNext = nullptr;
		// TODO: add color & depth formats?
		// TODO: allow more customization
	};

	struct ComputePipelineParams
	{
		ShaderModule computeModule = VK_NULL_HANDLE;
		SpirvCode computeSpirv = {};
		PipelineLayoutSrc layout = PipelineLayoutDesc{};
		const void* pNext = nullptr;
	};

	struct Pipeline
	{
		VkPipeline handle;
		PipelineLayout layout;
		// Set automatically at creation, if the user supplies the layout as an argument the user is repsponsible for destroying it.
		// If the layout is created internally in `create_xxxxx_pipeline`, its lifetime will be tied to the pipeline
		const bool ownsLayout = false;
		// std::vector<PushConstantRange> pushConstantRanges;
		VkPipelineBindPoint bindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
		std::vector<VkDynamicState> dynamicStates;

		bool dynamicViewport = false;
		bool dynamicScissor = false;
	};

	namespace detail {
		bool pipeline_has_dynamic_state(const Pipeline& pipeline);
	};

	[[nodiscard]] ShaderModule create_shader_module(Device* device, const SpirvCode& shader);
	void destroy_shader_module(Device* device, ShaderModule shader_module);

	[[nodiscard]] PipelineCache create_pipeline_cache(Device* device, const void* intitialData = nullptr, size_t initialDataSize = 0);
	std::vector<char> get_pipeline_cache_data(Device* device, PipelineCache pipelineCache);
	void destroy_pipeline_cache(Device* device, PipelineCache pipelineCache);

	[[nodiscard]] PipelineLayout create_pipeline_layout(Device* device, const PipelineLayoutDesc& params);
	void destroy_pipeline_layout(Device* device, const PipelineLayout& layout);

	[[nodiscard]] Pipeline* create_graphics_pipeline(Device* device, const GraphicsPipelineParams& params);
	[[nodiscard]] Pipeline* create_compute_pipeline(Device* device, const ComputePipelineParams& params);

	// TODO: allow dynamic state changes outside of the bind pipeline call
	void bind_pipeline(Pipeline* pipeline, CommandBuffer commands, const SwapchainFrame& frame);
	void bind_pipeline(Pipeline* pipeline, CommandBuffer commands);

	void push_constants(CommandBuffer commands, Pipeline* pipeline, uint32_t rangeIndex, void* data);

	void destroy_pipeline(Device* device, Pipeline* pipeline);
} // namespace gfx

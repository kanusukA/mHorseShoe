#pragma once

#include <monster/VulkanStats.h>

class MonsterBufferManager {
private:
	VulkanStatus* vkMonsterStats;

public:
	VulkanMemAlloc vkMemAlloc = VulkanMemAlloc();

	void InitMonsterBufferManager(VulkanStatus* vkMonsterStats_p) {
		vkMonsterStats = vkMonsterStats_p;
	}

	void createVertexBuffer();
	uint32_t createVertexBuffer(std::vector<vulkanUtils::Vertex> vertices);
	std::pair<vk::raii::Buffer, VmaAllocationInfo> createGetVertexBuffer(std::vector<vulkanUtils::Vertex> vertices);
	std::pair<vk::raii::Buffer, VmaAllocationInfo> createGetVertexBuffer(const vk::DeviceSize& bufSize, void* data);
	std::pair<vk::raii::Buffer, vk::raii::Buffer> createGetVertexBuffer(const vk::DeviceSize& bufSize, void* data, VmaAllocationInfo* info_out);
	void createIndexBuffer();
	uint32_t createIndexBuffer(std::vector<uint16_t> indices);
	std::pair<vk::raii::Buffer, VmaAllocationInfo> createGetIndexBuffer(std::vector<uint16_t> indices);
	std::pair<vk::raii::Buffer, vk::raii::Buffer> createGetIndexBuffer(std::vector<uint16_t> indices, VmaAllocationInfo* info_out);
	void createUniformBuffers();
	uint32_t createUniformBuffers(const AllocatingBufferInfo& bufferInfo);
	void createMonsterBuffer(const AllocatingBufferInfo& bufferInfo, MonsterBuffer* buffer);


	vk::BufferView createBufferView(vk::Buffer buffer, vk::Format format, vk::DeviceSize bufSize);

	void copyBuffer(
		vk::Buffer srcBuffer,
		vk::Buffer dstBuffer,
		vk::DeviceSize bufferSize
	);

	std::pair<vk::Buffer, VmaAllocation> createBuffer(
		vk::DeviceSize size,
		vk::BufferUsageFlags usage,
		VmaAllocationCreateFlags allocFlags,
		VmaMemoryUsage allocUsage,
		VmaAllocationInfo* allocationInfo = nullptr
	);

	void deleteVMABuffer(vk::Buffer& buffer, VmaAllocation& allocation);

	vk::raii::CommandBuffer begineSingleTimeCommands();
	void endSingleTimeCommands(vk::raii::CommandBuffer&& commandBuffer);

};
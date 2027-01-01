#pragma once
#ifndef VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
	#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#endif // !VULKAN_HPP_NO_STRUCT_CONSTRUCTORS

#include <algorithm> // for GCC

#include <Gui/GuiComponents/ToastComponent.h>

#include <vulkan/vulkan.hpp>
#include "vulkan/vulkan_core.h"

#include <vulkan/vulkan_raii.hpp>

#include <vk_mem_alloc.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <filesystem>

#ifndef VULKAN_UTILS
#define VULKAN_UTILS

constexpr int MAX_FRAMES_IN_FLIGHT = 2;

struct UniformBufferObject {
	/*glm::vec2 foo;
	alignas(16)*/ // YOU CAN ALSO USE GLM_FORCE_DEFAULT_ALIGNED_GENTYPES for consistent alignment but it does not work in nested struct
	glm::mat4 model;
	glm::mat4 view;
	glm::mat4 proj;
};

struct ColorBufferObject {
	glm::vec3 color;
};


struct SkyTexBufferObject {
	float offset;
	float smoothness;
	alignas(16)
	glm::vec3 fogColq;
	alignas(16)
	glm::vec3 fogCol2;
};

struct PushConstObject {
	float time;
};

struct SkyBufferObject {


	/*float time;
	alignas(16)
	float windSpeed;
	alignas(16)*/
	float highlightOffset = 0.421f;
	/*alignas(16)*/
	float highlightSmoothness = 0.236f;
	//alignas(16)
	float middleOffset = 0.584f;
	//alignas(16)
	float middleSmoothness = 0.067f;
	//alignas(16)
	float coreOffset = 0.638f;
	//alignas(16)
	float coreSmoothness = 0.231f;
	//alignas(16)
	float bumpOffset;
	//alignas(16)
	float bumprange;
	//alignas(16)
	float bumpHeight;

	float starOffset;

	float farFogOffset;

	float farFogSmoothness;

	float windSpeed;

	alignas(16)
	glm::vec4 baseColor = glm::vec4(0.247f,0.0f,0.205f,1.0f);
	glm::vec4 highlightColor = glm::vec4(0.07f,0.063f,0.182f,1.0f);
	glm::vec4 middleColor = glm::vec4(0.039f,0.003f,0.237f,1.0f);
	glm::vec4 coreColor = glm::vec4(0.0f,0.0f,0.055f,1.0f);
	glm::vec4 farFogColor = glm::vec4(0.0f);


};

struct AllocatingBufferInfo {
	vk::DeviceSize bufferSize;
	vk::BufferUsageFlagBits bufferUsage = vk::BufferUsageFlagBits::eUniformBuffer;
	VmaAllocationCreateFlags memCreateFlags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT;
	VmaMemoryUsage memUsage = VMA_MEMORY_USAGE_AUTO;

	uint32_t binding;
	vk::DescriptorType descriptorType = vk::DescriptorType::eUniformBuffer;

	AllocatingBufferInfo(vk::DeviceSize size, uint32_t p_binding) {
		bufferSize = size;
		binding = p_binding;
	}
};

struct Buffer {
	vk::Buffer buffer;
	VmaAllocation alloc;
	VmaAllocationInfo allocInfo;
	void* bufferMapped;
	vk::BufferView bufferView = nullptr; // if using bufferView
	vk::DeviceSize bufferSize;
	vk::DescriptorType descriptorType; 
	uint32_t binding = 0;
	//MonsterBuffer& operator =(const MonsterBuffer&) = delete;
};

class MonsterBuffer {
	std::unique_ptr<Buffer> buffer = nullptr;
	bool bufferInSwitch = false;

	Buffer* explicitGetBuffer() {
		return buffer.get();
	}

public:
	Buffer* getBuffer() {
		if (bufferInSwitch)
		{
			ToastComponent::GetInstance()->addMessage("Buffer was being access while switching");
			/*return nullptr;*/
		}
		return buffer.get();
	}
	// Not advised to be used outside createMonsterBuffer();
	// The passed buffer pointer will be no longer valid!
	void setBuffer(std::unique_ptr<Buffer> buff) {
		if (!buffer || buffer->buffer != VK_NULL_HANDLE)
		{
			ToastComponent::GetInstance()->addMessage("MEMORY LEAK! : Buffer was set without being destoryed!");
		}
		buffer = std::move(buff);
	}
	std::unique_ptr<Buffer> releaseBuffer() {
		if (!bufferInSwitch)
		{
			throw std::runtime_error("Buffer was released without being in switch state! Make sure that the wrapper class is aware of the switch!");
		}
		return std::move(buffer);
	}

	void bufferInUse(bool val) {
		bufferInSwitch = val;
	}

	friend class Shader;
};

struct MonsterTexture {
	vk::raii::Image textureImage = nullptr;
	vk::raii::ImageView textureImageView = nullptr;
	vk::raii::Sampler textureSampler = nullptr;
	VmaAllocation textureAlloc;

	vk::DescriptorType descriptorType = vk::DescriptorType::eCombinedImageSampler;
	vk::ImageLayout imgLayout = vk::ImageLayout::eShaderReadOnlyOptimal;

};

struct MonsterPipe {
	vk::raii::Pipeline graphicsPipeline = nullptr;
	vk::raii::PipelineLayout descriptorPipeLayout = nullptr;
	vk::raii::DescriptorSetLayout descriptorSetLayout = nullptr;
};

namespace vulkanUtils {

	class Vertex {
	public:
		glm::vec3 pos;
		glm::vec3 color;
		glm::vec2 texCoord;

		Vertex() {};
		Vertex(glm::vec3 pos_p, glm::vec3 color_p, glm::vec2 texCoord_p) {
			pos = pos_p;
			color = color_p;
			texCoord = texCoord_p;
		}



		virtual vk::VertexInputBindingDescription const getBindingDescription() {
			return { .binding = 0, .stride = sizeof(Vertex), .inputRate = vk::VertexInputRate::eVertex };
		}

		virtual std::vector<vk::VertexInputAttributeDescription> const getAttributeDescriptions() {
			return { {
				{.location = 0, .binding = 0, .format = vk::Format::eR32G32B32Sfloat, .offset = offsetof(Vertex, pos)},
				{.location = 1, .binding = 0, .format = vk::Format::eR32G32B32Sfloat, .offset = offsetof(Vertex,color)},
				{.location = 2, .binding = 0, .format = vk::Format::eR32G32Sfloat, .offset = offsetof(Vertex,texCoord)},
				} };
		}
	};

	class SlugVertex: public Vertex {
	public:
		glm::vec4 pos;
		glm::vec4 tex; // bandTexX, bandTexY | bandMaxX, bandMax,y
		glm::vec4 emCoord;
		glm::vec4 band; // bandScaleX, bandScaleY | bandOffsetX, bandOffsetY
		glm::vec4 color;


		const vk::VertexInputBindingDescription  getBindingDescription() override {
			return { .binding = 0, .stride = sizeof(SlugVertex), .inputRate = vk::VertexInputRate::eVertex };
		}

		const std::vector<vk::VertexInputAttributeDescription>  getAttributeDescriptions() override {
			return { {
				{.location = 0, .binding = 0, .format = vk::Format::eR32G32B32A32Sfloat, .offset = offsetof(SlugVertex, pos)},
				{.location = 1, .binding = 0, .format = vk::Format::eR32G32B32A32Sfloat, .offset = offsetof(SlugVertex, tex)},
				{.location = 2, .binding = 0, .format = vk::Format::eR32G32B32A32Sfloat, .offset = offsetof(SlugVertex, emCoord)},
				{.location = 3, .binding = 0, .format = vk::Format::eR32G32B32A32Sfloat, .offset = offsetof(SlugVertex, band)},
				{.location = 4, .binding = 0, .format = vk::Format::eR32G32B32A32Sfloat, .offset = offsetof(SlugVertex,color)},
				//{.location = 6, .binding = 0, .format = vk::Format::eR32G32Sfloat, .offset = offsetof(SlugVertex,texCoord)},
				} };
		}
	};

	class Shader
	{
	public:

		virtual void _updateDescriptorWrites(
			vk::raii::Device* device,
			std::vector<MonsterBuffer>& buffer,
			const vk::raii::DescriptorSets& sets,
			std::vector<MonsterBuffer>& fragBuf,
			vk::DeviceSize fragBufSize
		) {

			for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
			{
				std::vector<vk::WriteDescriptorSet> descriptorWrites{};

				vk::DescriptorBufferInfo bufferInfo{
					.buffer = buffer.at(i).getBuffer()->buffer,
					.offset = vk::DeviceSize(0),
					.range = sizeof(UniformBufferObject)
				};

				vk::DescriptorBufferInfo buffer2Info{
					.buffer = fragBuf.at(i).getBuffer()->buffer,
					.offset = vk::DeviceSize(0),
					.range = fragBufSize
				};


				descriptorWrites.push_back({
					.dstSet = sets[i],
					.dstBinding = 0,
					.dstArrayElement = 0,
					.descriptorCount = 1,
					.descriptorType = vk::DescriptorType::eUniformBuffer,
					.pBufferInfo = &bufferInfo
					});

				descriptorWrites.push_back(
					{
					.dstSet = sets[i],
					.dstBinding = 1,
					.dstArrayElement = 0,
					.descriptorCount = 1,
					.descriptorType = vk::DescriptorType::eUniformBuffer,
					.pBufferInfo = &buffer2Info
					}
				);



				std::vector<vk::DescriptorImageInfo> images{};

				for (size_t i = 0; i < textures.size(); i++)
				{
					vk::DescriptorImageInfo imageInfo{
					.sampler = textures.at(i).textureSampler,
					.imageView = textures.at(i).textureImageView,
					.imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal
					};

					images.push_back(imageInfo);

				}

				uint32_t texIndex = 2;

				for (size_t img = 0; img < images.size(); img++)
				{
					descriptorWrites.push_back(
						{
						.dstSet = sets[i],
						.dstBinding = texIndex,
						.dstArrayElement = 0,
						.descriptorCount = 1,
						.descriptorType = textures.front().descriptorType,
						.pImageInfo = &images.at(img)
						}
					);

					texIndex += 1;
				}

				device->updateDescriptorSets(descriptorWrites, {});

			}

		}

		bool shaderLoaded = false;

		bool colorBlending = false;

		vk::PolygonMode mode = vk::PolygonMode::eFill;

		std::filesystem::path* vertShaderFilePath = nullptr;
		std::filesystem::path* fragShaderFilePath = nullptr;

		vk::raii::ShaderModule vertexShader = nullptr;
		vk::raii::ShaderModule fragmentShader = nullptr;

		std::string vertShaderName;
		std::string fragShaderName;

		MonsterPipe monsterPipe = MonsterPipe();

		std::vector<MonsterTexture> textures{};

		//MonsterTexture monsterTexture = MonsterTexture();

		virtual std::vector<vk::DescriptorSetLayoutBinding> getBindings() {
			std::vector<vk::DescriptorSetLayoutBinding> binds{};
			binds.push_back(vk::DescriptorSetLayoutBinding{
					.binding = 0,
					.descriptorType = vk::DescriptorType::eUniformBuffer,
					.descriptorCount = 1,
					.stageFlags = vk::ShaderStageFlagBits::eVertex
				});
			binds.push_back(
				vk::DescriptorSetLayoutBinding{
					.binding = 1,
					.descriptorType = vk::DescriptorType::eUniformBuffer,
					.descriptorCount = 1,
					.stageFlags = vk::ShaderStageFlagBits::eFragment
				}
			);

			for (uint32_t i = 0; i < textures.size(); i++)
			{
				binds.push_back(
					vk::DescriptorSetLayoutBinding{
					.binding = 2 + i,
					.descriptorType = vk::DescriptorType::eCombinedImageSampler,
					.descriptorCount = 1,
					.stageFlags = vk::ShaderStageFlagBits::eFragment
					}
				);
			}

			return binds;

		}


	};

	// skyBoxshader
	class SkyBoxShader : public Shader {
	public:

		/*std::vector<vk::DescriptorSetLayoutBinding> getBindings() override{

			return
			{
				vk::DescriptorSetLayoutBinding{
					.binding = 0,
					.descriptorType = vk::DescriptorType::eUniformBuffer,
					.descriptorCount = 1,
					.stageFlags = vk::ShaderStageFlagBits::eVertex
				},
				vk::DescriptorSetLayoutBinding{
					.binding = 1,
					.descriptorType = vk::DescriptorType::eCombinedImageSampler,
					.descriptorCount = 1,
					.stageFlags = vk::ShaderStageFlagBits::eFragment
				},
				vk::DescriptorSetLayoutBinding{
					.binding = 2,
					.descriptorType = vk::DescriptorType::eUniformBuffer,
					.descriptorCount = 1,
					.stageFlags = vk::ShaderStageFlagBits::eFragment
				}
			};

		}*/

	};


}

#endif

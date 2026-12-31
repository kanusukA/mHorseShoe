#pragma once

#include <Stuffs/ShaderObject.h>


class SlugShader : public Shader {
private:
	bool frameUpdateQueued = false;
	std::uint32_t framesProcessed = 0;

	// Buffer<frame<>>
	std::vector<std::vector<MonsterBuffer>>* frameCurBufQueue = {};
	std::vector<std::vector<MonsterBuffer>>* frameNewBufQueue = {};
	std::vector<vk::raii::DescriptorSets>* frameSetsQueue = {};

	void _transferBuffers() {
		for (size_t i = 0; i < frameCurBufQueue->size(); i++)
		{
			for (size_t j = 0; j < frameCurBufQueue->at(i).size(); j++)
			{
				frameCurBufQueue->at(i).at(j).setBuffer(frameNewBufQueue->at(i).at(j).releaseBuffer());
			}
		}
	}


public:

	SlugShader(GDBuilderContext* GDBuilderCxt_p, std::string name_p, ShaderType shaderType, std::filesystem::path vertPath, std::filesystem::path fragPath) :
		Shader(GDBuilderCxt_p, name_p, shaderType, vertPath, fragPath) 
	{
		vertex = new vulkanUtils::SlugVertex();
		fragBuffersCount = 2; // band and shape buffers
		vertBuffersCount = 3;
		enableFrag = true;
	}

	std::pair<std::vector<vk::DescriptorSetLayoutBinding>, std::vector<vk::DescriptorBindingFlags>> getBindings() override {
		std::vector<vk::DescriptorSetLayoutBinding> binds{};
		std::vector<vk::DescriptorBindingFlags> flags{};

		uint32_t binding = 0;

		// transform bindings - Vertex
		binds.push_back(vk::DescriptorSetLayoutBinding{
				.binding = binding,
				.descriptorType = vk::DescriptorType::eUniformBuffer,
				.descriptorCount = 1,
				.stageFlags = vk::ShaderStageFlagBits::eVertex
			});
		binding += 1;
		flags.push_back({});
		// fragment shader binding
		if (enableFrag)
		{
			for (size_t i = 0; i < fragBuffersCount; i++)
			{
				binds.push_back(
					vk::DescriptorSetLayoutBinding{
						.binding = binding,
						.descriptorType = vk::DescriptorType::eUniformTexelBuffer,
						
						.descriptorCount = 1,
						.stageFlags = vk::ShaderStageFlagBits::eFragment
					}
				);
				binding += 1;
				flags.push_back(vk::DescriptorBindingFlagBits::eUpdateAfterBind);
			}
		}
		// Uniform Buffer - vertex
		if (enableVert)
		{
			
			binds.push_back(
				vk::DescriptorSetLayoutBinding{
					.binding = binding,
					.descriptorType = vk::DescriptorType::eUniformBuffer,
					.descriptorCount = 1,
					.stageFlags = vk::ShaderStageFlagBits::eVertex
				}
			);
			binding += 1;
			flags.push_back({});
			
			for (size_t i = 0; i < vertBuffersCount - 1; i++)
			{
				binds.push_back(
					vk::DescriptorSetLayoutBinding{
						.binding = binding,
						.descriptorType = vk::DescriptorType::eStorageBuffer,
						.descriptorCount = 1,
						.stageFlags = vk::ShaderStageFlagBits::eVertex,
					}
				);
				binding += 1;
				flags.push_back({});
			}
		}

		for (uint32_t i = 0; i < textures.size(); i++)
		{
			binds.push_back(
				vk::DescriptorSetLayoutBinding{
				.binding = binding,
				.descriptorType = textures[i].descriptorType,
				.descriptorCount = 1,
				.stageFlags = vk::ShaderStageFlagBits::eFragment
				}
			);
			binding += 1;
			flags.push_back({});
		}

		return { binds , flags};
	}

	

	//void frameUpdate(uint32_t frameIndex) override {
	//	if (frameUpdateQueued) // for quick check
	//	{
	//		if (framesProcessed >= MAX_FRAMES_IN_FLIGHT)
	//		{
	//			_transferBuffers();
	//			frameUpdateQueued = false;
	//			frameSetsQueue = {};
	//			frameCurBufQueue = nullptr;
	//			frameNewBufQueue = nullptr;
	//			return;
	//		}

	//		std::vector<vk::WriteDescriptorSet> descriptorWrites{};

	//		descriptorWrites.push_back({
	//			.dstSet = frameSetsQueue->front().at(frameIndex),
	//			.dstBinding = 1,
	//			.descriptorCount = 1,
	//			.descriptorType = vk::DescriptorType::eUniformTexelBuffer,
	//			.pTexelBufferView = &frameNewBufQueue->at(frameIndex).at(0).getBuffer()->bufferView
	//		});

	//		descriptorWrites.push_back({
	//			.dstSet = frameSetsQueue->front().at(frameIndex),
	//			.dstBinding = 2,
	//			.descriptorCount = 1,
	//			.descriptorType = vk::DescriptorType::eUniformTexelBuffer,
	//			.pTexelBufferView = &frameNewBufQueue->at(frameIndex).at(1).getBuffer()->bufferView
	//		});

	//		GDBuilderCxt->monster->vkMonsterStats.device.updateDescriptorSets(descriptorWrites, {});

	//		framesProcessed += 1;
	//	}
	//}

	// Do note that buffer Info is cruve and band but sets are complete, including transform, vertex etc.
	void updateTexelData(std::vector<std::vector<MonsterBuffer>> *currentBuffers, std::vector<std::vector< MonsterBuffer >>* newBuffers, std::vector<vk::raii::DescriptorSets>* sets) {
		
		// lock buffers for no other operation are performed on them
		for (size_t i = 0; i < currentBuffers->size(); i++)
		{
			for (size_t j = 0; j < currentBuffers->at(i).size(); j++)
			{
				currentBuffers->at(i).at(j).bufferInUse(true);
			}
		}
		for (size_t i = 0; i < newBuffers->size(); i++)
		{
			for (size_t j = 0; j < newBuffers->at(i).size(); j++)
			{
				newBuffers->at(i).at(j).bufferInUse(true);
			}
		}

		// set for update
		frameCurBufQueue = currentBuffers;
		frameNewBufQueue = newBuffers;
		frameSetsQueue = sets;
		frameUpdateQueued = true;



		/*for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
		{
			std::vector<vk::WriteDescriptorSet> descriptorWrites{};

			descriptorWrites.push_back({
			.dstSet = sets.front().at(i),
			.dstBinding = 1,
			.descriptorCount = 1,
			.descriptorType = vk::DescriptorType::eUniformTexelBuffer,
			.pTexelBufferView = &bufferInfo.at(0).bufferView
			});

			descriptorWrites.push_back({
			.dstSet = sets.front().at(i),
			.dstBinding = 2,
			.descriptorCount = 1,
			.descriptorType = vk::DescriptorType::eUniformTexelBuffer,
			.pTexelBufferView = &bufferInfo.at(1).bufferView
			});

			GDBuilderCxt->monster->vkMonsterStats.device.updateDescriptorSets(descriptorWrites,{});
		}*/
		
		
	}

	void initSlugShader(
		uint32_t bandDataW, 
		uint32_t bandDataH,
		vk::DeviceSize bandSize,
		void* bandData,
		uint32_t curveDataW, 
		uint32_t curveDataH, 
		vk::DeviceSize curveSize,
		void* curveData,
		vk::Format formatTex,
		vk::Format formatCurve
	) {
		// TEXTURE DATA COMPLETE
		/*MonsterTexture bandTexture = MonsterTexture();
		MonsterTexture curveTexture = MonsterTexture();
		GDBuilderCxt->monster->_createTextureImage(
			bandDataW,
			bandDataH,
			formatTex,
			vk::ImageLayout::eShaderReadOnlyOptimal,
			vk::ImageUsageFlagBits::eSampled,
			bandSize,
			bandData,
			&bandTexture.textureImage
		);
		GDBuilderCxt->monster->_createTextureImage(
			curveDataW,
			curveDataH,
			formatCurve,
			vk::ImageLayout::eShaderReadOnlyOptimal,
			vk::ImageUsageFlagBits::eSampled,
			curveSize,
			curveData,
			&curveTexture.textureImage
		);*/
		/*bandTexture.textureImageView = GDBuilderCxt->monster->createImageView(*bandTexture.textureImage, formatTex, vk::ImageAspectFlagBits::eColor);
		curveTexture.textureImageView = GDBuilderCxt->monster->createImageView(*curveTexture.textureImage, formatCurve, vk::ImageAspectFlagBits::eColor);

		bandTexture.descriptorType = vk::DescriptorType::eSampledImage;
		curveTexture.descriptorType = vk::DescriptorType::eSampledImage;
		bandTexture.imgLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
		curveTexture.imgLayout = vk::ImageLayout::eShaderReadOnlyOptimal;*/
		/*textures.push_back(std::move(curveTexture));
		textures.push_back(std::move(bandTexture));*/

		
	}



};



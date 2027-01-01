#pragma once

#include <Stuffs/ShaderObject.h>


class SlugShader : public Shader {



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



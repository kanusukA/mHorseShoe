#pragma once

#include <Stuffs/ShaderObject.h>


class SlugShader : public Shader {
public:

	SlugShader(GDBuilderContext* GDBuilderCxt_p, std::string name_p, ShaderType shaderType, std::filesystem::path vertPath, std::filesystem::path fragPath) :
		Shader(GDBuilderCxt_p, name_p, shaderType, vertPath, fragPath) 
	{
		vertex = new vulkanUtils::SlugVertex();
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
		MonsterTexture bandTexture = MonsterTexture();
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
		);
		bandTexture.textureImageView = GDBuilderCxt->monster->createImageView(*bandTexture.textureImage, formatTex, vk::ImageAspectFlagBits::eColor);
		curveTexture.textureImageView = GDBuilderCxt->monster->createImageView(*curveTexture.textureImage, formatCurve, vk::ImageAspectFlagBits::eColor);

		bandTexture.descriptorType = vk::DescriptorType::eSampledImage;
		curveTexture.descriptorType = vk::DescriptorType::eSampledImage;
		bandTexture.imgLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
		curveTexture.imgLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
		textures.push_back(std::move(curveTexture));
		textures.push_back(std::move(bandTexture));
	}



};



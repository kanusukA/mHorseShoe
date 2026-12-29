#include <Stuffs/Custom/SlugMesh.h>



#define SLUGHORN_FREETYPE_IMPLEMENTATION
#include <slughorn/freetype.hpp>

void SlugMesh::addFontAtlas(const std::filesystem::path& fontPath)
{
	FontData fontData = FontData();
	fontData.fontName = fontPath.filename().string();
	if (!std::filesystem::exists(fontPath))
	{
		throw std::runtime_error("INVALID FONTPATH");
	}
	bool result = slughorn::freetype::loadAsciiFont(fontPath, fontData.fontAtlas);
	if (result)
	{
		fontData.fontAtlas.build();
		if (fontData.fontAtlas.isBuilt())
		{
			slughorn::Atlas::TextureData bandTexData = fontData.fontAtlas.getBandTextureData();
			slughorn::Atlas::TextureData curveTexData = fontData.fontAtlas.getCurveTextureData();
		/*	vk::DeviceSize bandSize = bandTexData.bytes.size() * sizeof(uint8_t);
			vk::DeviceSize curveSize = curveTexData.bytes.size() * sizeof(uint8_t);*/

			vk::DeviceSize bandBytePerTexSize = size_t(bandTexData.width) * bandTexData.height * bandTexData.bytesPerTexel(bandTexData.format);
			vk::DeviceSize curveBytePerTexSize = size_t(curveTexData.width) * curveTexData.height * curveTexData.bytesPerTexel(curveTexData.format);
			/*allocatingBufferSizes = {};
			allocatingBufferSizes.emplace_back(sizeof(UniformBufferObject));*/ // Allocating Buffers are create when vertex and index buffers are being loaded!
			/*AllocatingBufferInfo curveBufferInfo = AllocatingBufferInfo(curveBytePerTexSize);
			curveBufferInfo.bufferUsage = vk::BufferUsageFlagBits::eUniformTexelBuffer;
			AllocatingBufferInfo bandBufferInfo = AllocatingBufferInfo(bandBytePerTexSize);
			bandBufferInfo.bufferUsage = vk::BufferUsageFlagBits::eUniformTexelBuffer;*/
			/*allocatingBufferSizes.push_back(std::move(curveBufferInfo));
			allocatingBufferSizes.push_back(std::move(bandBufferInfo));

			allocatingBufferSizes.emplace_back(sizeof(SlugVertexUBO));*/

			fontData.curveFormat = slugToVkFormat(curveTexData.format);
			fontData.bandFormat = slugToVkFormat(bandTexData.format);

			fontData.bandTexData = bandTexData;
			fontData.curveTexData = curveTexData;
			fontData.curveTexSize = curveBytePerTexSize;
			fontData.bandTexSize = bandBytePerTexSize;

			fontsData.push_back(std::move(fontData));

			calSlugChars(&fontsData.back());

			//slugShader->initSlugShader(
			//	bandTexData.width,
			//	bandTexData.height,
			//	bandBytePerTexSize,
			//	bandTexData.bytes.data(),
			//	curveTexData.width,
			//	curveTexData.height,
			//	curveBytePerTexSize,
			//	curveTexData.bytes.data(),
			//	slugToVkFormat(bandTexData.format), //convert 
			//	slugToVkFormat(curveTexData.format)
			//);

			return;
		}
	}

	throw std::runtime_error("UNABLE TO LOAD FONT ATLAS");
}

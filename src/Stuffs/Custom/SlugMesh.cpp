#include <Stuffs/Custom/SlugMesh.h>



#define SLUGHORN_FREETYPE_IMPLEMENTATION
#include <slughorn/freetype.hpp>

void SlugMesh::initFontAtlas(const std::filesystem::path& fontPath)
{
	if (!std::filesystem::exists(fontPath))
	{
		throw std::runtime_error("INVALID FONTPATH");
	}
	bool result = slughorn::freetype::loadAsciiFont(fontPath, fontAtlas);
	if (result)
	{
		fontAtlas.build();
		if (fontAtlas.isBuilt())
		{
			slughorn::Atlas::TextureData bandTexData = fontAtlas.getBandTextureData();
			slughorn::Atlas::TextureData curveTexData = fontAtlas.getCurveTextureData();
			vk::DeviceSize bandSize = bandTexData.bytes.size() * sizeof(uint8_t);
			vk::DeviceSize curveSize = curveTexData.bytes.size() * sizeof(uint8_t);

			vk::DeviceSize bandBytePerTexSize = size_t(bandTexData.width) * bandTexData.height * bandTexData.bytesPerTexel(bandTexData.format);
			vk::DeviceSize curveBytePerTexSize = size_t(curveTexData.width) * curveTexData.height * curveTexData.bytesPerTexel(curveTexData.format);
			

			slugShader->initSlugShader(
				bandTexData.width,
				bandTexData.height,
				bandBytePerTexSize,
				bandTexData.bytes.data(),
				curveTexData.width,
				curveTexData.height,
				curveBytePerTexSize,
				curveTexData.bytes.data(),
				slugToVkFormat(bandTexData.format), //convert 
				slugToVkFormat(curveTexData.format)
			);

			return;
		}
	}

	throw std::runtime_error("UNABLE TO LOAD FONT ATLAS");
}

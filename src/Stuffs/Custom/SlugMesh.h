#pragma once

#include <Stuffs/RenderMesh.h>
#include <Stuffs/Custom/SlugShader.h>


#include <slughorn/slughorn.hpp>
#include <slughorn/render.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>


const static std::vector<glm::vec2> QuadFormat = { {0,1}, {1,1}, {1,0}, {0,0} };

const static std::vector<char> mATLAS = {
	// Special symbols
	' ', '!', '"', '#', '$', '%', '&', // 7
	'(', ')', '*', '+', ',', '-', '.', '/', //8

	// Digits (48–57)
	'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', // 10

	// Symbols
	':', ';', '<', '=', '>', '?', '@', // 7

	// Uppercase letters (65–90)
	'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', // 10
	'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', // 10
	'U', 'V', 'W', 'X', 'Y', 'Z', // 6

	// More symbols
	'[', ']', '^', '_', '`', // 5

	// Lowercase letters (97–122)
	'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', // 10
	'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', // 10
	'u', 'v', 'w', 'x', 'y', 'z', // 6

	// Remaining symbols
	'{', '|', '}', '~' // 4
};

constexpr static float fontSize = 40.0f;
static constexpr slughorn::slug_t EXPAND = 0.01;

struct SlugVertexUBO {
	glm::vec4 viewport;
	/*glm::vec4 pos;
	glm::vec4 tex;
	glm::vec4 jac;
	glm::vec4 ban;
	glm::vec4 col;*/
};
// Format { RGBA32F, RGBA16F, RGBA16UI, RG16UI, RGBA8, RGB32F, R32F };
typedef slughorn::Atlas::TextureData::Format SlugFormat;



static vk::Format slugToVkFormat(const SlugFormat& format) {
	switch (format) {
	case SlugFormat::RGBA32F:
		return vk::Format::eR32G32B32A32Sfloat;
		break;
	case SlugFormat::RGBA16F:
		return vk::Format::eR16G16B16A16Sfloat;
		break;
	case SlugFormat::RGBA16UI:
		return vk::Format::eR16G16B16A16Uint;
		break;
	case SlugFormat::RG16UI:
		return vk::Format::eR16G16Uint;
		//return vk::Format::eR32G32B32A32Uint; // MODIFICATION
		break;
	case SlugFormat::RGBA8:
		return vk::Format::eR8G8B8A8Unorm;
		break;
	case SlugFormat::RGB32F:
		return vk::Format::eR32G32B32Sfloat;
		break;
	case SlugFormat::R32F:
		return vk::Format::eR32Sfloat;
		break;
	default:
		throw std::runtime_error("UNKNOW FORMAT FOUND!");
	}
}

struct SlugData {
	//glm::vec4 pos;
	glm::vec4 tex; // bandTexX, bandTexY | bandMaxX, bandMax,y
	glm::vec4 emCoord;
	glm::vec4 band; // bandScaleX, bandScaleY | bandOffsetX, bandOffsetY
	glm::vec4 color;
};


struct FontData {
	std::string fontName = "";
	slughorn::Atlas fontAtlas;
	SlugVertexUBO slugVertUbo = SlugVertexUBO();

	vk::Format curveFormat;
	vk::Format bandFormat;

	slughorn::Atlas::TextureData curveTexData;
	uint32_t curveTexSize = 0;
	slughorn::Atlas::TextureData bandTexData;
	uint32_t bandTexSize = 0;

	std::vector<slughorn::Quad> quads = {};
	std::vector<float> advances = {};
	std::vector<SlugData> Slugs = {};
	
};
// A singular class for managing text fonts and stuff for now
class SlugMesh : public RenderMesh {
public:
	std::vector<FontData> fontsData = {};

	uint32_t currentFont = 0;

	std::vector<std::pair<uint16_t, slughorn::Atlas::Shape>> shapes{};

	std::shared_ptr<SlugShader> slugShader;

	std::vector<std::filesystem::path>* fontFiles = nullptr;

	std::vector<vulkanUtils::SlugVertex> slugVertices{};

	std::vector<glm::mat4x4> positionalData;
	std::vector<SlugData> atlasData;

	int numberOfAltas = 1;
	int maxCharLimit = 2000;
	
	SlugMesh(GDBuilderContext* builderCxt_p, std::string name_p, std::shared_ptr<SlugShader> slugShader_p) :
		RenderMesh(builderCxt_p, name_p, "", slugShader_p) {
		slugShader = slugShader_p;

		mesh.push_back(MeshData());

		//allocatingBufferSizes = { sizeof(UniformBufferObject), sizeof(SlugVertexUBO) }; // check in initFontAtlas

		rotation.x = 90.0f;
		position.z = -15.0f;

		fontFiles = builderCxt_p->resourceHandler->fetchResourceGroupVecByIndex(ResourceGroup::FONT);
	
	}

	void addFontAtlas(const std::filesystem::path& fontPath);

	void writeString(std::string str) {
		mesh.clear();
		positionalData.clear();
		float advance = 0;
		auto& font = fontsData.at(currentFont);
		for (size_t i = 0; i < str.size(); i++)
		{
			uint16_t uc = static_cast<uint16_t>(str.at(i));

			if (uc < 35 || uc > 126) {
				ToastComponent::GetInstance()->addMessage("CHAR NOT IN ATLAS : " + uc);
				uc = 34;
			}
			
			uc = (uc - 34);
			auto& quad = font.quads.at(uc);
			
			positionalData.push_back(glm::mat4x4({
				{ quad.x0, quad.y0,advance, uc * 4 },
				{ quad.x1, quad.y0,advance, uc * 4 },
				{ quad.x1, quad.y1,advance, uc * 4 },
				{ quad.x0, quad.y1,advance, uc * 4 },
			}));
			
			advance += font.advances.at(uc);

			
			/*mesh.front().indices.push_back(static_cast<uint16_t>(uc));
			mesh.front().indices.push_back(static_cast<uint16_t>(uc + 1));
			mesh.front().indices.push_back(static_cast<uint16_t>(uc + 2));
			mesh.front().indices.push_back(static_cast<uint16_t>(uc));
			mesh.front().indices.push_back(static_cast<uint16_t>(uc + 2));
			mesh.front().indices.push_back(static_cast<uint16_t>(uc + 3));*/

		}

		instances = str.size();

		syncStringBuffer();

		
	}

	void syncAtlasBuffer() {
		if (isMeshVkLoaded)
		{
			for (auto& buffer : vertexUboBuffer.at(1))
			{
				memcpy(buffer.getBuffer()->allocInfo.pMappedData, atlasData.data(), sizeof(SlugData) * atlasData.size());
			}
		}
	}
	void syncStringBuffer() {
		if (isMeshVkLoaded)
		{
			for (auto& buffer : vertexUboBuffer.at(2))
			{
				memcpy(buffer.getBuffer()->allocInfo.pMappedData, positionalData.data(), sizeof(glm::mat4x4) * positionalData.size());
			}
		}
	}

	void syncMeshData() override {


		/*if (isMeshVkLoaded)
		{
			memcpy(vertexAllocation.pMappedData, slugVertices.data(), sizeof(vulkanUtils::SlugVertex) * slugVertices.size());
			builderCxt->monster->copyBuffer(vertexStagingBuffer, vertexBuffer, sizeof(vulkanUtils::SlugVertex) * slugVertices.size());
		}
		else {
			ToastComponent::GetInstance()->addMessage("Slug Mesh is not loaded!!");
		}*/
		
		// index buffer is not touched here.

	}
	void syncIndexData() {
		mesh.front().indices.clear();
		mesh.front().indices.push_back(static_cast<uint16_t>(0));
		mesh.front().indices.push_back(static_cast<uint16_t>(1));
		mesh.front().indices.push_back(static_cast<uint16_t>(2));
		mesh.front().indices.push_back(static_cast<uint16_t>(0));
		mesh.front().indices.push_back(static_cast<uint16_t>(2));
		mesh.front().indices.push_back(static_cast<uint16_t>(3));

		memcpy(indexAllocation.pMappedData, mesh.front().indices.data(), mesh.front().indices.size() * sizeof(uint16_t));
		builderCxt->monster->copyBuffer(indexStagingBuffer, indexBuffer, mesh.front().indices.size() * sizeof(uint16_t));
		ToastComponent::GetInstance()->addMessage("Slug Mesh is not loaded!!");
		
	}

	void vkLoadFontVertex(FontData* font) { // Vertex Buffer has to loaded at the start and contains all the slugs for that font(time 4).
		//slugVertices = font->Slugs;
		syncMeshData();
	}
	void vkLoadFontVertex() { 
		//slugVertices = fontsData.at(currentFont).Slugs;
		syncMeshData();
	}

	void loadRenderMesh() override {
		if (isMeshLoaded) return;
		// DOES NOT LOAD A NORMAL MESH
		/*setString("KanusukA",&fontsData.at(currentFont));*/
		updateSlugBuf();
		isMeshLoaded = true;

	}

	void loadCurrentAtlas() {
		if (fontsData.empty() || (fontsData.size() - 1) < currentFont)
		{
			throw std::runtime_error("FONT DATA NOT LOADED");
		}
		else {
			atlasData = fontsData[currentFont].Slugs;
			syncAtlasBuffer();
			loadAtlasInFrag();
		}
	}

	void updateObj() override {
		if (fontsData.empty() || (fontsData.size() - 1) > currentFont )
		{
			throw std::runtime_error("UNABLE TO UPDATE FONT DATA INCONSISTENT");
		}
		for (auto& buff : vertexUboBuffer)
		{
			for (auto& vBuf : buff)
			{
				memcpy(vBuf.getBuffer()->allocInfo.pMappedData, &fontsData.at(currentFont).slugVertUbo, sizeof(SlugVertexUBO));
			}
		}
	}

	void loadAtlasInFrag() {
		if (fontsData.empty() || (fontsData.size() - 1) < currentFont)
		{
			throw std::runtime_error("UNABLE TO UPDATE FONT DATA INCONSISTENT");
		}
		fragSwitchBuffer.clear();
		for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
		{
			fragSwitchBuffer.push_back({});

			// curve buffer
			AllocatingBufferInfo curveInfo = AllocatingBufferInfo(fontsData.at(currentFont).curveTexSize,1);
			curveInfo.bufferUsage = vk::BufferUsageFlagBits::eUniformTexelBuffer;
			curveInfo.memCreateFlags = VmaAllocationCreateFlagBits::VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VmaAllocationCreateFlagBits::VMA_ALLOCATION_CREATE_MAPPED_BIT;
			curveInfo.memUsage = VmaMemoryUsage::VMA_MEMORY_USAGE_AUTO;
			curveInfo.descriptorType = vk::DescriptorType::eUniformTexelBuffer;
			
			MonsterBuffer curveBuffer = MonsterBuffer();
			builderCxt->monster->createMonsterBuffer(curveInfo, &curveBuffer);

			curveBuffer.getBuffer()->bufferView = std::move(builderCxt->monster->createBufferView(
				curveBuffer.getBuffer()->buffer, fontsData.at(currentFont).curveFormat, fontsData.at(currentFont).curveTexSize));

			fragSwitchBuffer.at(i).push_back(std::move(curveBuffer));
			memcpy(fragSwitchBuffer.back().back().getBuffer()->allocInfo.pMappedData, fontsData.at(currentFont).curveTexData.bytes.data(), fontsData.at(currentFont).curveTexSize);

			AllocatingBufferInfo bandInfo = AllocatingBufferInfo(fontsData.at(currentFont).bandTexSize,2);
			bandInfo.bufferUsage = vk::BufferUsageFlagBits::eUniformTexelBuffer;
			bandInfo.memCreateFlags = VmaAllocationCreateFlagBits::VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VmaAllocationCreateFlagBits::VMA_ALLOCATION_CREATE_MAPPED_BIT;
			bandInfo.memUsage = VmaMemoryUsage::VMA_MEMORY_USAGE_AUTO;
			bandInfo.descriptorType = vk::DescriptorType::eUniformTexelBuffer;

			MonsterBuffer bandBuffer = MonsterBuffer();
			builderCxt->monster->createMonsterBuffer(bandInfo, &bandBuffer);

			bandBuffer.getBuffer()->bufferView = std::move(builderCxt->monster->createBufferView(
				bandBuffer.getBuffer()->buffer, fontsData.at(currentFont).bandFormat, fontsData.at(currentFont).bandTexSize));

			fragSwitchBuffer.at(i).push_back(std::move(bandBuffer));
			memcpy(fragSwitchBuffer.back().back().getBuffer()->allocInfo.pMappedData, fontsData.at(currentFont).bandTexData.bytes.data(), fontsData.at(currentFont).bandTexSize);

		}
		
		//shtooo
		slugShader->_swapDescriptorWrites(&descritorSets, nullptr, nullptr, &fragBuffers, nullptr, nullptr, &fragSwitchBuffer);
		

	}

	void updateFrag() {
		if (fontsData.empty() || (fontsData.size() - 1) < currentFont)
		{
			throw std::runtime_error("UNABLE TO UPDATE FONT DATA INCONSISTENT");
		}

		for (auto& fBuf : fragBuffers.at(0)) // curve
		{
			memcpy(fBuf.getBuffer()->allocInfo.pMappedData, fontsData.at(currentFont).curveTexData.bytes.data(), fontsData.at(currentFont).curveTexSize);
		}
		for (auto& fBuf : fragBuffers.at(1)) // band
		{
			memcpy(fBuf.getBuffer()->allocInfo.pMappedData, fontsData.at(currentFont).bandTexData.bytes.data(), fontsData.at(currentFont).bandTexSize);
		}

	}

	void _loadAllocatingBuffers() {
		FontData* selectedFont = &fontsData.at(currentFont);
		allocatingBufferSizes = {};
		allocatingBufferSizes.emplace_back(AllocatingBufferInfo(sizeof(UniformBufferObject),0));
		AllocatingBufferInfo curveBufferInfo = AllocatingBufferInfo(selectedFont->curveTexSize,1);
		curveBufferInfo.bufferUsage = vk::BufferUsageFlagBits::eUniformTexelBuffer;
		curveBufferInfo.descriptorType = vk::DescriptorType::eUniformTexelBuffer;
		AllocatingBufferInfo bandBufferInfo = AllocatingBufferInfo(selectedFont->bandTexSize,2);
		bandBufferInfo.bufferUsage = vk::BufferUsageFlagBits::eUniformTexelBuffer;
		bandBufferInfo.descriptorType = vk::DescriptorType::eUniformTexelBuffer;
		allocatingBufferSizes.push_back(std::move(curveBufferInfo));
		allocatingBufferSizes.push_back(std::move(bandBufferInfo));
		allocatingBufferSizes.push_back(AllocatingBufferInfo(sizeof(SlugVertexUBO),3));
		AllocatingBufferInfo atlasBuffer = AllocatingBufferInfo(sizeof(SlugData) * selectedFont->Slugs.size() * numberOfAltas,4);
		atlasBuffer.bufferUsage = vk::BufferUsageFlagBits::eStorageBuffer;
		atlasBuffer.descriptorType = vk::DescriptorType::eStorageBuffer;
		AllocatingBufferInfo posBuffer = AllocatingBufferInfo(sizeof(glm::mat4x4) * maxCharLimit * numberOfAltas,5);
		posBuffer.bufferUsage = vk::BufferUsageFlagBits::eStorageBuffer;
		posBuffer.descriptorType = vk::DescriptorType::eStorageBuffer;
		allocatingBufferSizes.push_back(std::move(atlasBuffer)); // ATLAS BUFFER
		allocatingBufferSizes.push_back(std::move(posBuffer)); // POSITIONAL BUFFER
	}

	void _loadVertexIndexBuffers() override {
		_loadAllocatingBuffers();
		//vertexBuffer = builderCxt->monster->createGetVertexBuffer(sizeof(slugVertices.front()) * slugVertices.size(), slugVertices.data()).first;
		std::tie(vertexBuffer, vertexStagingBuffer) = builderCxt->monster->createGetVertexBuffer(sizeof(vulkanUtils::Vertex) * 4, nullptr, &vertexAllocation);
		std::tie(indexBuffer,indexStagingBuffer) = builderCxt->monster->createGetIndexBuffer(std::vector<uint16_t>(4000), &indexAllocation); // 4 index for a single char, so 1000 char limit
		syncIndexData();
		
	}

	void updateDescriptorWrite(vk::raii::Device* device) override {
		shader->_updateDescriptorWrites(&descritorSets, &transformBuffers, &vertexUboBuffer, &fragBuffers); // vertex UBO is empty by default!
	}

	virtual void allocateBufferInfo(std::vector<std::vector<MonsterBuffer>>* buffers) {
		RenderMesh::allocateBufferInfo(buffers);
		// buffers get cleared above, must not be used ahead!
		// create BufferView
		for (size_t i = 0; i < fragBuffers.size(); i++) {
			for (auto& frame : fragBuffers.at(i))
			{
				// TODO CREATE A AUTOMATED SYSTEM FOR BUFFER VIEW
				if (i == 0)
				{
					frame.getBuffer()->bufferView = std::move(builderCxt->monster->createBufferView(frame.getBuffer()->buffer, vk::Format::eR32G32B32A32Sfloat, frame.getBuffer()->bufferSize));
				}
				else {
					frame.getBuffer()->bufferView = std::move(builderCxt->monster->createBufferView(frame.getBuffer()->buffer, vk::Format::eR16G16Uint, frame.getBuffer()->bufferSize));
				}
				
			}
		}
		
		updateObj();
		updateFrag();
	}

	void updateSlugBuf() {
		for (auto& font : fontsData)
		{
			font.slugVertUbo.viewport.x = builderCxt->monster->vkMonsterStats.swapChainExtent.width;
			font.slugVertUbo.viewport.y = builderCxt->monster->vkMonsterStats.swapChainExtent.height;
		}

	}

	void calSlugChars(FontData* font) {
		float m_advance = 0;
		int index = 0;

		//mesh.push_back(MeshData());

		auto bandTextureData = font->fontAtlas.getBandTextureData().bytes;
		font->quads.clear();

		for (size_t i = 0; i < mATLAS.size(); i++)
		{
			char mChar = mATLAS[i];
			auto shape = font->fontAtlas.getShape(slughorn::Key(mChar));

			if (!shape.has_value())
			{
				ToastComponent::GetInstance()->addMessage("No Key for Char : " + mATLAS[i]);
				continue;
			}

			/*auto quad = shape->computeQuad(slughorn::Transform());

			glm::mat4x4 positions = {
				{quad.x0 + m_advance, 0, quad.y0,  1},
				{quad.x1 + m_advance, 0, quad.y0,  1},
				{quad.x1 + m_advance, 0,quad.y1,  1},
				{quad.x0 + m_advance, 0,quad.y1,  1},
			};*/
			


			auto emX0 = (float)shape->bearingX - EXPAND;
			auto emY0 = (float)(shape->bearingY - shape->height) - EXPAND;
			auto emX1 = (float)(shape->bearingX - shape->width) + EXPAND;
			auto emY1 = (float)shape->bearingY + EXPAND;


			glm::mat4x4 emCoords = {
				{emX0, emY0 , 0 , 0},
				{emX1, emY0 , 1 , 0},
				{emX1, emY1 , 1 , 1},
				{emX0, emY1 , 0 , 1}
			};

			font->advances.push_back(shape->advance);
			
			font->quads.push_back(shape->computeQuad(slughorn::Transform()));

			for (size_t vert = 0; vert < 4; vert++)
			{
				// SLUGHORN METHOD
				SlugData slugVert = SlugData();

				slugVert.band = {
					shape->bandScaleX, shape->bandScaleY,
					shape->bandOffsetX, shape->bandOffsetY
				};

				slugVert.tex = {
					shape->bandTexX, shape->bandTexY,
					shape->bandMaxX, shape->bandMaxY
				};

				// position
				//slugVert.pos = positions[vert];

				slugVert.color = { 0.5f, 0.1f, 0.1f, 1.0f };

				slugVert.emCoord = emCoords[vert];

				font->Slugs.push_back(std::move(slugVert));

			}

			/*mesh.front().indices.push_back(static_cast<uint16_t>(slugVertices.size() - 4));
			mesh.front().indices.push_back(static_cast<uint16_t>(slugVertices.size() - 3));
			mesh.front().indices.push_back(static_cast<uint16_t>(slugVertices.size() - 2));
			mesh.front().indices.push_back(static_cast<uint16_t>(slugVertices.size() - 4));
			mesh.front().indices.push_back(static_cast<uint16_t>(slugVertices.size() - 2));
			mesh.front().indices.push_back(static_cast<uint16_t>(slugVertices.size() - 1));*/

			m_advance += shape->advance;
		}
	}

	// runs and sets vertex buffer for this string
	void setString(const std::string& str, FontData* font) {

		float m_advance = 0;

		int index = 0;

		mesh.push_back(MeshData());

		auto bandTextureData = font->fontAtlas.getBandTextureData().bytes;
		
		for (size_t i = 0; i < str.size(); i++)
		{
			auto shape = font->fontAtlas.getShape(slughorn::Key(str[i]));

			auto quad = shape->computeQuad(slughorn::Transform());

			glm::mat4x4 positions = {
				{quad.x0 + m_advance, 0, quad.y0,  1},
				{quad.x1 + m_advance, 0, quad.y0,  1},
				{quad.x1 + m_advance, 0,quad.y1,  1},
				{quad.x0 + m_advance, 0,quad.y1,  1},
			};

			
			auto emX0 = (float)shape->bearingX - EXPAND;
			auto emY0 = (float)(shape->bearingY - shape->height) - EXPAND;
			auto emX1 = (float)(shape->bearingX - shape->width) + EXPAND;
			auto emY1 = (float)shape->bearingY + EXPAND;
			

			glm::mat4x4 emCoords = {
				{emX0, emY0 , 0 , 0},
				{emX1, emY0 , 1 , 0},
				{emX1, emY1 , 1 , 1},
				{emX0, emY1 , 0 , 1}
			};


			//auto render =  slughorn::render::decode(fontAtlas, slughorn::Key(str[i]));
			//ResourceHandler::GetInstance()->openSaveFile("Curve Data" + std::to_string(i));
			//for (auto& curve : render.curves)
			//{
			//	ResourceHandler::GetInstance()->writeToSaveFile("(");
			//	ResourceHandler::GetInstance()->writeToSaveFile("(");
			//	ResourceHandler::GetInstance()->writeToSaveFile((std::to_string(curve.x1) + "," + std::to_string(curve.y1)).c_str());
			//	ResourceHandler::GetInstance()->writeToSaveFile("),");
			//	ResourceHandler::GetInstance()->writeToSaveFile("(");
			//	ResourceHandler::GetInstance()->writeToSaveFile(( std::to_string(curve.x2) + "," + std::to_string(curve.y2)).c_str());
			//	ResourceHandler::GetInstance()->writeToSaveFile("),");
			//	ResourceHandler::GetInstance()->writeToSaveFile("(");
			//	ResourceHandler::GetInstance()->writeToSaveFile(( std::to_string(curve.x3) + "," + std::to_string(curve.y3)).c_str());
			//	ResourceHandler::GetInstance()->writeToSaveFile(")");
			//	ResourceHandler::GetInstance()->writeToSaveFile("),");
			//}
			//ResourceHandler::GetInstance()->closeSaveFile();
			/*const float extX = float(shape->bandMaxX + 1) / shape->bandScaleX;
			const float extY = float(shape->bandMaxY + 1) / shape->bandScaleY;

			const float minX = -shape->bandOffsetX / shape->bandScaleX;
			const float minY = -shape->bandOffsetY / shape->bandScaleY;*/
			// per vertex

			//const size_t elems = bandTextureData.size();
			//const size_t bytes = elems * sizeof(bandTextureData[0]);   // adapt if it's not an array type
			//const size_t texels = bytes / 4;                           // RG16UI = 4 bytes per texel
			//printf("band buffer: elems=%zu elemSize=%zu bytes=%zu texels=%zu data=%p\n",
			//	elems, sizeof(bandTextureData[0]), bytes, texels, (const void*)bandTextureData.data());
			//printf("texels %% 4096 = %zu, rows = %zu\n", texels % 4096, texels / 4096);

			//const size_t first = size_t(shape->bandTexY) * 4096 + shape->bandTexX;
			//const uint32_t nH = shape->bandMaxY + 1, nV = shape->bandMaxX + 1;
			//printf("bandTex (%u, %u) -> first texel %zu, needs through %zu\n",
			//	shape->bandTexX, shape->bandTexY, first, first + nH + nV);

			//if (texels == 0 || first + nH + nV > texels) {
			//	printf("header range is outside the buffer, skipping\n");
			//}
			//else {
			//	const uint16_t* t = reinterpret_cast<const uint16_t*>(bandTextureData.data());
			//	for (uint32_t i = 0; i < nH + nV; ++i)
			//		printf("%s%u: x=%u y=%u\n", i < nH ? "H" : "V", i,
			//			t[(first + i) * 2], t[(first + i) * 2 + 1]);
			//}


			
			

			for (size_t vert = 0; vert < 4; vert++)
			{
				// SLUGHORN METHOD
				vulkanUtils::SlugVertex slugVert = vulkanUtils::SlugVertex();

				slugVert.emCoord = emCoords[vert];

				slugVert.band = {
					shape->bandScaleX, shape->bandScaleY,
					shape->bandOffsetX, shape->bandOffsetY
				};

				slugVert.tex = {
					shape->bandTexX, shape->bandTexY,
					shape->bandMaxX, shape->bandMaxY
				};
				
				// position
				slugVert.pos = positions[vert];
				

				//const float sx = QuadFormat[vert].x;   // 0 = min edge, 1 = max edge
				//const float sy = QuadFormat[vert].y;

				///*const float minX = -shape->bandOffsetX / shape->bandScaleX;
				//const float minY = -shape->bandOffsetY / shape->bandScaleY;
				//const float extX = float(shape->bandMaxX + 1) / shape->bandScaleX;
				//const float extY = float(shape->bandMaxY + 1) / shape->bandScaleY;

				//const float emX = minX + sx * extX;
				//const float emY = minY + sy * extY;*/

				//const float emX = (shape->bearingX + shape->width + EXPAND) * QuadFormat[vert].x;
				//const float emY = (shape->bearingY + shape->height + EXPAND) * QuadFormat[vert].y;

				//slugVert.tex.x = emX;
				//slugVert.tex.y = emY;

				//// 1 - fontScale
				///*slugVert.pos.x = m_advance + (emX - shape->originX) * 1;
				//slugVert.pos.y = (emY - shape->originY) * 1;*/
				///*slugVert.pos.x = m_advance + ;
				//slugVert.pos.y = emY * fontSize;*/
				//slugVert.pos.x = m_advance + (shape->width * QuadFormat[vert].x); // model position x
				//slugVert.pos.y = shape->height * QuadFormat[vert].y; // model position y  // TODO minus 8 is for testing only and should be removed 
				////slugVert.pos.z = 1.0f; // model normal x
				////slugVert.pos.w = 0.0f; // model normal y
				//slugVert.pos.z = sx * 2.0f - 1.0f;
				//slugVert.pos.w = sy * 2.0f - 1.0f;

				//// location of band in texture
				//// 31       16       0
				//// | band Y | band X |
				//// 31       16       0
				////slugVert.tex.z = static_cast<uint16_t>(shape->bandTexX) | (static_cast<uint16_t>(shape->bandTexY) << 16);
				//
				//// band index and flags
				////slugVert.tex.w = static_cast<char>(shape->bandMaxX) | (static_cast<char>(shape->bandMaxY) << 16);
				//uint32_t packed_tex_z = static_cast<uint16_t>(shape->bandTexX) | (static_cast<uint16_t>(shape->bandTexY) << 16);
				//uint32_t packed_tex_w = static_cast<uint32_t>(shape->bandMaxX) | (static_cast<uint32_t>(shape->bandMaxY) << 16);

				//slugVert.tex.z = std::bit_cast<float>(packed_tex_z);
				//slugVert.tex.w = std::bit_cast<float>(packed_tex_w);


				//slugVert.jac = {1.0f / fontSize, 0.0f, 0.0f, 1.0f / fontSize};

				//const float bw = float(shape->bandMaxX + 1) / shape->width;
				//const float bh = float(shape->bandMaxY + 1) / shape->height;
				//slugVert.ban = { bw, bh,
				//				 -shape->bearingX * bw,
				//				 -(shape->bearingY - shape->height) * bh };

				//slugVert.ban = { shape->bandScaleX, shape->bandScaleY, shape->bandOffsetX, shape->bandOffsetY };

				slugVert.color = { 0.5f, 0.1f, 0.1f, 1.0f };

				/*float minX = -shape->bandOffsetX / shape->bandScaleX;
				float minY = -shape->bandOffsetY / shape->bandScaleY;
				float extX = float(shape->bandMaxX + 1) / shape->bandScaleX;
				float extY = float(shape->bandMaxY + 1) / shape->bandScaleY;
				printf("band box: x[%f..%f] y[%f..%f]\n", minX, minX + extX, minY, minY + extY);
				printf("quad box: x[%f..%f] y[%f..%f]\n",
					(float)shape->bearingX, (float)(shape->bearingX + shape->width),
					(float)(shape->bearingY - shape->height), (float)shape->bearingY);*/

				slugVertices.push_back(std::move(slugVert));

			}

			mesh.front().indices.push_back(static_cast<uint16_t>(slugVertices.size() - 4));
			mesh.front().indices.push_back(static_cast<uint16_t>(slugVertices.size() - 3));
			mesh.front().indices.push_back(static_cast<uint16_t>(slugVertices.size() - 2));
			mesh.front().indices.push_back(static_cast<uint16_t>(slugVertices.size() - 4));
			mesh.front().indices.push_back(static_cast<uint16_t>(slugVertices.size() - 2));
			mesh.front().indices.push_back(static_cast<uint16_t>(slugVertices.size() - 1));

			m_advance += shape->advance;
		}
		
	}

	ShaderResource* getShader() override { return slugShader.get(); }


};
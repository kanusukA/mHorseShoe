#include "ShaderObject.h"


//void Shader::_initShader(Ogre::MaterialPtr mat_p)
//{
//
//	// SET TECHNIQUE TO 0 IF USING HLSL PROGRAMMING.
//	// SET TECHNIQUE TO 1 IF USING GLSL PROGRAMMING. (I CREATE SECOND TECHNIQUE FOR GLSL PROGRAMS, WITH THE SAME SHADER VARS, BUT WITH GLSL SOURCE FILES INSTEAD OF HLSL) 
//	int technique = mat_p.get()->getTechniques().size() > 1 ? 1 : 0;
//
//	if(mat_p.get()->getTechnique(technique)->getPass(0)->hasVertexProgram()){
//		switch (shaderType)
//		{
//		case Vertex:
//			mat_p.get()->getTechnique(technique)->getPass(0)->getFragmentProgramParameters().get()->getSharedParameters();
//			shaderParams = mat_p.get()->getTechnique(technique)->getPass(0)->getVertexProgramParameters(); // humm
//			shaderProgram = mat_p.get()->getTechnique(technique)->getPass(0)->getVertexProgram();	
//			this->ShaderName = mat_p.get()->getTechnique(technique)->getPass(0)->getVertexProgramName();
//			this->fileName = mat_p.get()->getTechnique(technique)->getPass(0)->getVertexProgram().get()->getSourceFile();
//			
//			break;
//
//		case Fragment:
//			
//			shaderParams = mat_p.get()->getTechnique(technique)->getPass(0)->getFragmentProgramParameters();
//			shaderProgram = mat_p.get()->getTechnique(technique)->getPass(0)->getFragmentProgram();
//			this->ShaderName = mat_p.get()->getTechnique(technique)->getPass(0)->getFragmentProgramName();
//			this->fileName = mat_p.get()->getTechnique(technique)->getPass(0)->getFragmentProgram().get()->getSourceFile();
//
//			break;
//		default:
//			break;
//		}
//
//		this->setName(ShaderName);
//		
//
//	}
//	else {
//		ToastComponent::GetInstance()->addMessage("No Programmable shader!");
//	}
//
//}
//
//
//void Shader::_setShaderVars()
//{
//	std::cout << "LOAD SHADER STARTED!" << this->fileName << std::endl;
//
//	//std::filesystem::path shaderLoc = ResourceHandler::GetInstance()->fetchLocByFileName(this->fileName,ResourceLoaderEnums::Shaders);
//
//	std::filesystem::path* shaderFileLoc = ResourceHandler::GetInstance()->fetchFileInGroup(this->fileName, ResourceGroup::ResourceMasterGroups[ResourceGroup::SHADER]);
//
//	if (!shaderFileLoc)
//	{
//		ToastComponent::GetInstance()->addMessage("Shader file not found in ResourceHandler! : " + this->fileName);
//		return;
//	}
//	ResourceHandler::GetInstance()->readGLSLShaderFile(*shaderFileLoc, this->ShaderParameters);
//	// TODO ADD AUTO SWITCH BETWEEN GLSL AND HLSL READER
//	//Reading Shader File
//	//ResourceHandler::GetInstance()->readShaderFile(shaderLoc, this->ShaderParameters);
//	
//	// Implement a system by which shader value can be integrated at initialization!
//
//
//}
//
//void Shader::loadShaderVar(std::vector<ShaderVar> vars_p)
//{
//	// length check
//	if (vars_p.size() != ShaderParameters->size())
//	{
//		ToastComponent::GetInstance()->addMessage("Shader : loadShaderVar() is inconsistant with shaderParameter. For : " + this->getName());
//		ToastComponent::GetInstance()->addMessage("Shader : Merging Values");
//	}
//
//	bool found = false;
//
//	for (int varsIndex = 0; varsIndex < vars_p.size(); varsIndex++)
//	{
//		found = false;
//		for (int paramsIndex = 0; paramsIndex < ShaderParameters->size(); paramsIndex++)
//		{
//			if (vars_p.at(varsIndex).varType == ShaderParameters->at(paramsIndex).varType)
//			{
//				if (vars_p.at(varsIndex).varName == ShaderParameters->at(paramsIndex).varName)
//				{
//					found = true;
//					switch (vars_p.at(varsIndex).varType)
//					{
//					case ShaderVarType::INTEGER:
//						*ShaderParameters->at(paramsIndex).varInt = *vars_p.at(varsIndex).varInt;
//						break;
//					case ShaderVarType::FLOAT0:
//						*ShaderParameters->at(paramsIndex).varFloat = *vars_p.at(varsIndex).varFloat;
//						break;
//					case ShaderVarType::FLOAT2:
//						ShaderParameters->at(paramsIndex).varFloat2[0] = vars_p.at(varsIndex).varFloat2[0];
//						ShaderParameters->at(paramsIndex).varFloat2[1] = vars_p.at(varsIndex).varFloat2[1];
//						break;
//					case ShaderVarType::FLOAT3:
//						ShaderParameters->at(paramsIndex).varFloat3[0] = vars_p.at(varsIndex).varFloat3[0];
//						ShaderParameters->at(paramsIndex).varFloat3[1] = vars_p.at(varsIndex).varFloat3[1];
//						ShaderParameters->at(paramsIndex).varFloat3[2] = vars_p.at(varsIndex).varFloat3[2];
//						break;
//					case ShaderVarType::FLOAT4:
//						ShaderParameters->at(paramsIndex).varFloat4[0] = vars_p.at(varsIndex).varFloat4[0];
//						ShaderParameters->at(paramsIndex).varFloat4[1] = vars_p.at(varsIndex).varFloat4[1];
//						ShaderParameters->at(paramsIndex).varFloat4[2] = vars_p.at(varsIndex).varFloat4[2];
//						ShaderParameters->at(paramsIndex).varFloat4[3] = vars_p.at(varsIndex).varFloat4[3];
//						break;
//					default:
//						break;
//					}
//				}
//			}
//
//		}
//		if (!found)
//		{
//			ToastComponent::GetInstance()->addMessage("Shader: Var not found : " + vars_p.at(varsIndex).varName);
//		}
//	}
//
//	GDBuilderCxt->monSetShaderVars(vars_p, shaderParams);
//
//}

void Shader::_frameUpdateDescriptor(uint32_t frameIndex, ShaderFrameSwitch& switchJob)
{
	std::vector<vk::WriteDescriptorSet> descriptorWrites{};
	std::vector<vk::DescriptorBufferInfo> descriptorInfo{};

	auto& descripSet = switchJob.frameDescriptorSets->front().at(frameIndex);

	if (switchJob.frameTBuffer)
	{
		descriptorInfo.push_back({
			.buffer = switchJob.frameTBuffer->at(frameIndex).explicitGetBuffer()->buffer,
			.offset = 0,
			.range = switchJob.frameTBuffer->at(frameIndex).explicitGetBuffer()->bufferSize
			});
		descriptorWrites.push_back({
			.dstSet = descripSet,
			.dstBinding = switchJob.frameTBuffer->at(frameIndex).explicitGetBuffer()->binding,
			.descriptorCount = 1,
			.descriptorType = switchJob.frameTBuffer->at(frameIndex).explicitGetBuffer()->descriptorType,
			.pBufferInfo = &descriptorInfo.back(),
			});
	}

	if (switchJob.frameFragBuf)
	{
		for (size_t i = 0; i < switchJob.frameFragBuf->at(frameIndex).size(); i++)
		{
			auto& fragBuf = switchJob.frameFragBuf->at(frameIndex).at(i);
			if (fragBuf.explicitGetBuffer()->bufferView != nullptr)
			{
				descriptorWrites.push_back({
					.dstSet = descripSet,
					.dstBinding = fragBuf.explicitGetBuffer()->binding,
					.descriptorCount = 1,
					.descriptorType = vk::DescriptorType::eUniformTexelBuffer,
					.pTexelBufferView = &fragBuf.explicitGetBuffer()->bufferView
					});
			}
			else {
				descriptorInfo.push_back({
					.buffer = fragBuf.explicitGetBuffer()->buffer,
					.offset = 0,
					.range = fragBuf.explicitGetBuffer()->bufferSize
					});
				descriptorWrites.push_back({
					.dstSet = descripSet,
					.dstBinding = fragBuf.explicitGetBuffer()->binding,
					.descriptorCount = 1,
					.descriptorType = fragBuf.explicitGetBuffer()->descriptorType,
					.pBufferInfo = &descriptorInfo.back(),
					});
			}
		}


	}

	if (switchJob.frameVertBuf)
	{
		for (size_t i = 0; i < switchJob.frameVertBuf->at(frameIndex).size(); i++)
		{
			auto& vertBuf = switchJob.frameVertBuf->at(frameIndex).at(i);
			if (vertBuf.explicitGetBuffer()->bufferView != nullptr)
			{
				descriptorWrites.push_back({
					.dstSet = descripSet,
					.dstBinding = vertBuf.explicitGetBuffer()->binding,
					.descriptorCount = 1,
					.descriptorType = vertBuf.explicitGetBuffer()->descriptorType,
					.pTexelBufferView = &vertBuf.explicitGetBuffer()->bufferView
					});
			}
			else {
				descriptorInfo.push_back({
					.buffer = vertBuf.explicitGetBuffer()->buffer,
					.offset = 0,
					.range = vertBuf.explicitGetBuffer()->bufferSize
					});
				descriptorWrites.push_back({
					.dstSet = descripSet,
					.dstBinding = vertBuf.explicitGetBuffer()->binding,
					.descriptorCount = 1,
					.descriptorType = vertBuf.explicitGetBuffer()->descriptorType,
					.pBufferInfo = &descriptorInfo.back(),
					});
			}
		}
	}

	std::vector<vk::DescriptorImageInfo> images{};

	for (size_t i = 0; i < textures.size(); i++)
	{
		vk::DescriptorImageInfo imageInfo{
		.sampler = textures.at(i).textureSampler,
		.imageView = textures.at(i).textureImageView,
		.imageLayout = textures.at(i).imgLayout
		};

		images.push_back(imageInfo);


	}

	for (size_t img = 0; img < images.size(); img++)
	{
		/*descriptorWrites.push_back(
			{
			.dstSet = descripSet,
			.dstBinding = binding,
			.dstArrayElement = 0,
			.descriptorCount = 1,
			.descriptorType = textures.front().descriptorType,
			.pImageInfo = &images.at(img)
			}
		);
		binding += 1;*/
		// SET BINDINGS FOR TEXTURE OBJECTS
		ToastComponent::GetInstance()->addMessage("IMAGE UPDATE IS NOT YET SUPPORTED");
	}
	
	GDBuilderCxt->monster->vkMonsterStats.device.updateDescriptorSets(descriptorWrites, {});
}

void Shader::_frameUpdateSwapping(uint32_t frameIndex, ShaderFrameSwitch& switchJob)
{
	std::vector<vk::WriteDescriptorSet> descriptorWrites{};
	std::vector<vk::DescriptorBufferInfo> descriptorInfo{};

	auto& descripSet = switchJob.frameDescriptorSets->front().at(frameIndex);

	if (switchJob.frameSwapTBuffer)
	{
		descriptorInfo.push_back({
			.buffer = switchJob.frameSwapTBuffer->at(frameIndex).explicitGetBuffer()->buffer,
			.offset = 0,
			.range = switchJob.frameSwapTBuffer->at(frameIndex).explicitGetBuffer()->bufferSize
			});
		descriptorWrites.push_back({
			.dstSet = descripSet,
			.dstBinding = switchJob.frameSwapTBuffer->at(frameIndex).explicitGetBuffer()->binding,
			.descriptorCount = 1,
			.descriptorType = switchJob.frameSwapTBuffer->at(frameIndex).explicitGetBuffer()->descriptorType,
			.pBufferInfo = &descriptorInfo.back(),
			});
	}

	if (switchJob.frameSwapFragBuf)
	{
		for (size_t i = 0; i < switchJob.frameSwapFragBuf->size(); i++)
		{
			auto& fragBuf = switchJob.frameSwapFragBuf->at(frameIndex).at(i);
			if (fragBuf.explicitGetBuffer()->bufferView != nullptr)
			{
				descriptorWrites.push_back({
					.dstSet = descripSet,
					.dstBinding = fragBuf.explicitGetBuffer()->binding,
					.descriptorCount = 1,
					.descriptorType = vk::DescriptorType::eUniformTexelBuffer,
					.pTexelBufferView = &fragBuf.explicitGetBuffer()->bufferView
					});
			}
			else {
				descriptorInfo.push_back({
					.buffer = fragBuf.explicitGetBuffer()->buffer,
					.offset = 0,
					.range = fragBuf.explicitGetBuffer()->bufferSize
					});
				descriptorWrites.push_back({
					.dstSet = descripSet,
					.dstBinding = fragBuf.explicitGetBuffer()->binding,
					.descriptorCount = 1,
					.descriptorType = fragBuf.explicitGetBuffer()->descriptorType,
					.pBufferInfo = &descriptorInfo.back(),
					});
			}
		}


	}

	if (switchJob.frameSwapVertBuf)
	{
		for (size_t i = 0; i < switchJob.frameSwapVertBuf->size(); i++)
		{
			auto& vertBuf = switchJob.frameSwapVertBuf->at(i).at(frameIndex);
			if (vertBuf.explicitGetBuffer()->bufferView != nullptr)
			{
				descriptorWrites.push_back({
					.dstSet = descripSet,
					.dstBinding = vertBuf.explicitGetBuffer()->binding,
					.descriptorCount = 1,
					.descriptorType = vertBuf.explicitGetBuffer()->descriptorType,
					.pTexelBufferView = &vertBuf.explicitGetBuffer()->bufferView
					});
			}
			else {
				descriptorInfo.push_back({
					.buffer = vertBuf.explicitGetBuffer()->buffer,
					.offset = 0,
					.range = vertBuf.explicitGetBuffer()->bufferSize
					});
				descriptorWrites.push_back({
					.dstSet = descripSet,
					.dstBinding = vertBuf.explicitGetBuffer()->binding,
					.descriptorCount = 1,
					.descriptorType = vertBuf.explicitGetBuffer()->descriptorType,
					.pBufferInfo = &descriptorInfo.back(),
					});
			}
		}
	}

	std::vector<vk::DescriptorImageInfo> images{};

	for (size_t i = 0; i < textures.size(); i++)
	{
		vk::DescriptorImageInfo imageInfo{
		.sampler = textures.at(i).textureSampler,
		.imageView = textures.at(i).textureImageView,
		.imageLayout = textures.at(i).imgLayout
		};

		images.push_back(imageInfo);


	}

	for (size_t img = 0; img < images.size(); img++)
	{
		/*descriptorWrites.push_back(
			{
			.dstSet = descripSet,
			.dstBinding = binding,
			.dstArrayElement = 0,
			.descriptorCount = 1,
			.descriptorType = textures.front().descriptorType,
			.pImageInfo = &images.at(img)
			}
		);
		binding += 1;*/
		// SET BINDINGS FOR TEXTURE OBJECTS
		ToastComponent::GetInstance()->addMessage("IMAGE UPDATE IS NOT YET SUPPORTED");
	}

	GDBuilderCxt->monster->vkMonsterStats.device.updateDescriptorSets(descriptorWrites, {});
}

void Shader::_lockingBuffers(std::vector<MonsterBuffer>* buffers, bool lock)
{
	if (buffers)
	{
		for (auto& buf : *buffers)
		{
			buf.bufferInUse(lock);
		}
	}
	
}

void Shader::_lockingBuffers(std::vector<std::vector<MonsterBuffer>>* buffers, bool lock)
{
	if (buffers)
	{
		for (auto& frame : *buffers)
		{
			for (auto& buf : frame)
			{
				buf.bufferInUse(lock);
			}
		}
	}
}

void Shader::frameUpdate(uint32_t frameIndex)
{
	if (frameUpdating)
	{

		if (frameCount >= MAX_FRAMES_IN_FLIGHT)
		{
			if (frameJobs.front().swapping )
			{
				if (frameJobs.front().frameSwapTBuffer)
				{
					for (size_t i = 0; i < frameJobs.front().frameTBuffer->size(); i++)
					{
						auto& tBuf = frameJobs.front().frameTBuffer->at(i);

						GDBuilderCxt->monster->deleteVMABuffer(
							tBuf.explicitGetBuffer()->buffer,
							tBuf.explicitGetBuffer()->alloc
						);

						tBuf.setBuffer(frameJobs.front().frameSwapTBuffer->at(i).releaseBuffer());

					}
				}
				if (frameJobs.front().frameSwapFragBuf)
				{
					for (size_t i = 0; i < frameJobs.front().frameSwapFragBuf->size(); i++)
					{
						for (size_t j = 0; j < frameJobs.front().frameSwapFragBuf->at(i).size(); j++)
						{
							auto& fBuf = frameJobs.front().frameSwapFragBuf->at(i).at(j);

							GDBuilderCxt->monster->deleteVMABuffer(
								fBuf.explicitGetBuffer()->buffer,
								fBuf.explicitGetBuffer()->alloc
							);

							fBuf.setBuffer(frameJobs.front().frameSwapFragBuf->at(i).at(j).releaseBuffer());
						}

					}
				}
				if (frameJobs.front().frameSwapVertBuf)
				{
					for (size_t i = 0; i < frameJobs.front().frameSwapVertBuf->size(); i++)
					{
						for (size_t j = 0; j < frameJobs.front().frameSwapVertBuf->at(i).size(); j++)
						{
							auto& vBuf = frameJobs.front().frameSwapVertBuf->at(i).at(j);

							GDBuilderCxt->monster->deleteVMABuffer(
								vBuf.explicitGetBuffer()->buffer,
								vBuf.explicitGetBuffer()->alloc
							);
							vBuf.explicitGetBuffer()->buffer = VK_NULL_HANDLE;
							vBuf.explicitGetBuffer()->alloc = VK_NULL_HANDLE;
							vBuf.setBuffer(frameJobs.front().frameSwapVertBuf->at(i).at(j).releaseBuffer());
						}

					}
				}

				
			}

			// unlock
			_lockingBuffers(frameJobs.front().frameTBuffer, false);
			_lockingBuffers(frameJobs.front().frameFragBuf, false);
			_lockingBuffers(frameJobs.front().frameVertBuf, false);
			_lockingBuffers(frameJobs.front().frameSwapTBuffer, true);
			_lockingBuffers(frameJobs.front().frameSwapFragBuf, true);
			_lockingBuffers(frameJobs.front().frameSwapVertBuf, true);

			frameJobs.erase(frameJobs.begin());
			frameCount = 0;

			if (frameJobs.empty())
			{
				frameUpdating = false;
				return;
			}
		}

		if (frameJobs.front().swapping)
		{
			_frameUpdateSwapping(frameIndex, frameJobs.front());
		}
		else {
			_frameUpdateDescriptor(frameIndex, frameJobs.front());
		}
			

		frameCount += 1;

		

		
	}
}
// 0 - transform bindings
	// 1 - fragment bindings
	// 2 - vertex bindings
	// >2 - image Bindings
void Shader::_updateDescriptorWrites(
	std::vector<vk::raii::DescriptorSets>* descriptorSets,
	std::vector<MonsterBuffer>* tBuffer, // transform buffer only has one buffer per shader as such only frames-per-flight vector is used
	std::vector<std::vector<MonsterBuffer>>* vertBuf,
	std::vector<std::vector<MonsterBuffer>>* fragBuf
) {

	ToastComponent::GetInstance()->addMessage("UPDATING DESCRIPTOR WRITES : " + getName());
	//ToastComponent::GetInstance()->addMessage("vertBuf : " + std::to_string(vertBuf->size()));
	//ToastComponent::GetInstance()->addMessage("fragBuf : " + std::to_string(fragBuf->size()));
	_lockingBuffers(tBuffer, true);
	_lockingBuffers(fragBuf, true);
	_lockingBuffers(vertBuf, true);

	ShaderFrameSwitch frameSwitch = ShaderFrameSwitch();
	frameSwitch.frameDescriptorSets = descriptorSets;
	frameSwitch.frameTBuffer = tBuffer;
	frameSwitch.frameFragBuf = fragBuf;
	frameSwitch.frameVertBuf = vertBuf;
	frameJobs.push_back(std::move(frameSwitch));
	frameUpdating = true;

}

void Shader::_swapDescriptorWrites(std::vector<vk::raii::DescriptorSets>* descriptorSets, std::vector<MonsterBuffer>* tBuffer, std::vector<std::vector<MonsterBuffer>>* vertBuf, std::vector<std::vector<MonsterBuffer>>* fragBuf, std::vector<MonsterBuffer>* tSwapBuffer, std::vector<std::vector<MonsterBuffer>>* vertSwapBuf, std::vector<std::vector<MonsterBuffer>>* fragSwapBuf)
{
	ToastComponent::GetInstance()->addMessage("SWAPING DESCRIPTOR WRITES : " + getName());
	
	// Lock Buffers
	_lockingBuffers(tBuffer, true);
	_lockingBuffers(fragBuf, true);
	_lockingBuffers(vertBuf, true);
	_lockingBuffers(tSwapBuffer, true);
	_lockingBuffers(fragSwapBuf, true);
	_lockingBuffers(vertSwapBuf, true);
	
	ShaderFrameSwitch frameSwitch = ShaderFrameSwitch();
	frameSwitch.frameDescriptorSets = descriptorSets;
	frameSwitch.frameTBuffer = tBuffer;
	frameSwitch.frameFragBuf = fragBuf;
	frameSwitch.frameVertBuf = vertBuf;
	frameSwitch.frameSwapTBuffer = tSwapBuffer;
	frameSwitch.frameSwapVertBuf = vertSwapBuf;
	frameSwitch.frameSwapFragBuf = fragSwapBuf;
	frameSwitch.swapping = true;
	frameJobs.push_back(std::move(frameSwitch));
	frameUpdating = true;
}

void Shader::loadShader()
{

}

void Shader::_refreshShader()
{
	// ADD a rsus function to update only a shaderProgram with value, only limited to Shader class. ig use the GDBuilderCxt for that function!
}

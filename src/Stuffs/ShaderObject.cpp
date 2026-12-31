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

	auto& descripSet = switchJob.frameDescriptorSets->at(frameIndex);

	if (!switchJob.frameTBuffer->empty())
	{
		descriptorInfo.push_back({
			.buffer = switchJob.frameTBuffer->at(frameIndex).getBuffer()->buffer,
			.offset = 0,
			.range = switchJob.frameTBuffer->at(frameIndex).getBuffer()->bufferSize
			});
		descriptorWrites.push_back({
			.dstSet = descripSet,
			.dstBinding = switchJob.frameTBuffer->at(frameIndex).getBuffer()->binding,
			.descriptorCount = 1,
			.descriptorType = switchJob.frameTBuffer->at(frameIndex).getBuffer()->descriptorType,
			.pBufferInfo = &descriptorInfo.back(),
			});
	}

	if (!switchJob.frameFragBuf->empty())
	{
		for (size_t i = 0; i < switchJob.frameFragBuf->at(frameIndex).size(); i++)
		{
			auto& fragBuf = switchJob.frameFragBuf->at(frameIndex).at(i);
			if (fragBuf.getBuffer()->bufferView != nullptr)
			{
				descriptorWrites.push_back({
					.dstSet = descripSet,
					.dstBinding = 1,
					.descriptorCount = 1,
					.descriptorType = vk::DescriptorType::eUniformTexelBuffer,
					.pTexelBufferView = &fragBuf.getBuffer()->bufferView
					});
			}
			else {
				descriptorInfo.push_back({
					.buffer = fragBuf.getBuffer()->buffer,
					.offset = 0,
					.range = fragBuf.getBuffer()->bufferSize
					});
				descriptorWrites.push_back({
					.dstSet = descripSet,
					.dstBinding = fragBuf.getBuffer()->binding,
					.descriptorCount = 1,
					.descriptorType = fragBuf.getBuffer()->descriptorType,
					.pBufferInfo = &descriptorInfo.back(),
					});
			}
		}


	}

	if (!switchJob.frameVertBuf->empty())
	{
		for (size_t i = 0; i < switchJob.frameVertBuf->at(frameIndex).size(); i++)
		{
			auto& vertBuf = switchJob.frameVertBuf->at(frameIndex).at(i);
			if (vertBuf.getBuffer()->bufferView != nullptr)
			{
				descriptorWrites.push_back({
					.dstSet = descripSet,
					.dstBinding = 1,
					.descriptorCount = 1,
					.descriptorType = vertBuf.getBuffer()->descriptorType,
					.pTexelBufferView = &vertBuf.getBuffer()->bufferView
					});
			}
			else {
				descriptorInfo.push_back({
					.buffer = vertBuf.getBuffer()->buffer,
					.offset = 0,
					.range = vertBuf.getBuffer()->bufferSize
					});
				descriptorWrites.push_back({
					.dstSet = descripSet,
					.dstBinding = vertBuf.getBuffer()->binding,
					.descriptorCount = 1,
					.descriptorType = vertBuf.getBuffer()->descriptorType,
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

void Shader::frameUpdate(uint32_t frameIndex)
{
	if (frameUpdating)
	{
		if (frameJobs.empty())
		{
			frameUpdating = false;
			return;
		}

		for (size_t i = 0; i < frameJobs.size(); i++)
		{
			_frameUpdateDescriptor(frameIndex, frameJobs[i]);
		}

		frameJobs.pop_back();
	}
}
// 0 - transform bindings
	// 1 - fragment bindings
	// 2 - vertex bindings
	// >2 - image Bindings
void Shader::_updateDescriptorWrites(
	vk::raii::Device* device,
	std::vector<vk::raii::DescriptorSets>* descriptorSets,
	std::vector<MonsterBuffer>* tBuffer, // transform buffer only has one buffer per shader as such only frames-per-flight vector is used
	std::vector<std::vector<MonsterBuffer>>* vertBuf,
	std::vector<std::vector<MonsterBuffer>>* fragBuf,
	const std::vector<vk::DescriptorSetLayoutBinding>& bindings // pipe the bindings function here, for use with virtual function. Mainly to set different discriptorTypes.
) {

	ToastComponent::GetInstance()->addMessage("UPDATING DESCRIPTOR WRITES : " + getName());
	//ToastComponent::GetInstance()->addMessage("vertBuf : " + std::to_string(vertBuf->size()));
	//ToastComponent::GetInstance()->addMessage("fragBuf : " + std::to_string(fragBuf->size()));
	ShaderFrameSwitch frameSwitch = ShaderFrameSwitch();
	frameSwitch.frameDescriptorSets = descriptorSets;
	frameSwitch.frameTBuffer = tBuffer;
	frameSwitch.frameFragBuf = fragBuf;
	frameSwitch.frameVertBuf = vertBuf;
	frameJobs.push_back(std::move(frameSwitch));
	frameUpdating = true;
	/*std::vector<vk::WriteDescriptorSet> descriptorWrites{};
	std::vector<vk::DescriptorBufferInfo> bufferInfo{};

	for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
	{
		uint32_t binding = 0;

		descriptorWrites.clear();
		bufferInfo.clear();


		vk::DescriptorBufferInfo binfo{
			.buffer = tBuffer.at(i).getBuffer()->buffer,
			.offset = vk::DeviceSize(0),
			.range = sizeof(UniformBufferObject)
		};
		bufferInfo.push_back(std::move(binfo));

		descriptorWrites.push_back({
			.dstSet = descriptorSets->front().at(i),
			.dstBinding = binding,
			.dstArrayElement = 0,
			.descriptorCount = 1,
			.descriptorType = vk::DescriptorType::eUniformBuffer,
			.pBufferInfo = &bufferInfo.back()
			});
		binding += 1;

		ToastComponent::GetInstance()->addMessage("SET TRANSFROMS : " + getName());


		if (!fragBuf.empty())
		{
			for(auto& buffer : fragBuf){
				if (buffer.at(i).getBuffer()->bufferView != nullptr)
				{

					descriptorWrites.push_back(
						{
						.dstSet = descriptorSets->front()[i],
						.dstBinding = binding,
						.dstArrayElement = 0,
						.descriptorCount = 1,
						.descriptorType = bindings.at(binding).descriptorType,
						.pTexelBufferView = &buffer.at(i).getBuffer()->bufferView
						}
					);

					binding += 1;

					ToastComponent::GetInstance()->addMessage("SET FRAG : BUFFER VIEW " + getName());
				}
				else {
					vk::DescriptorBufferInfo binfo{
					.buffer = buffer.at(i).getBuffer()->buffer,
					.offset = vk::DeviceSize(0),
					.range = buffer.at(i).getBuffer()->bufferSize
					};
					bufferInfo.push_back(std::move(binfo));

					descriptorWrites.push_back(
						{
						.dstSet = descriptorSets->front()[i],
						.dstBinding = binding,
						.dstArrayElement = 0,
						.descriptorCount = 1,
						.descriptorType = bindings.at(binding).descriptorType,
						.pBufferInfo = &bufferInfo.back(),
						}
						);

					binding += 1;

					ToastComponent::GetInstance()->addMessage("SET FRAG : BUFFER " + getName());
				}


			}

		}

		if (!vertBuf.empty())
		{

			for (auto& buffer: vertBuf)
			{
				if (buffer.at(i).getBuffer()->bufferView != nullptr)
				{
					descriptorWrites.push_back(
						{
						.dstSet = descriptorSets->front()[i],
						.dstBinding = binding,
						.dstArrayElement = 0,
						.descriptorCount = 1,
						.descriptorType = bindings.at(binding).descriptorType,
						.pTexelBufferView = &buffer.at(i).getBuffer()->bufferView
						}
					);
					binding += 1;

					ToastComponent::GetInstance()->addMessage("SET VERT : " + getName());
				}
				else {
					vk::DescriptorBufferInfo binfo{
					.buffer = buffer.at(i).getBuffer()->buffer,
					.offset = vk::DeviceSize(0),
					.range = buffer.at(i).getBuffer()->bufferSize
					};
					bufferInfo.push_back(std::move(binfo));
					descriptorWrites.push_back(
						{
						.dstSet = descriptorSets->front()[i],
						.dstBinding = binding,
						.dstArrayElement = 0,
						.descriptorCount = 1,
						.descriptorType = bindings.at(binding).descriptorType,
						.pBufferInfo = &bufferInfo.back()
						}
					);
					binding += 1;

					ToastComponent::GetInstance()->addMessage("SET VERT : " + getName());
				}


			}

		}


		ToastComponent::GetInstance()->addMessage("WRITING TO DESCRIPTORS : " + getName());

		device->updateDescriptorSets(descriptorWrites, {});


	}*/

}

void Shader::loadShader()
{

}

void Shader::_refreshShader()
{
	// ADD a rsus function to update only a shaderProgram with value, only limited to Shader class. ig use the GDBuilderCxt for that function!
}

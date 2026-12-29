#include "CaseHandler.h"





/*bool CaseHandler::resourceExists(std::string resourceName)
{
	return Ogre::ResourceGroupManager::getSingleton().resourceExistsInAnyGroup(resourceName);
}
*/



/*Scene* CaseHandler::CreateScene(std::string scnName, SceneType scnType, Ogre::SceneNode* parentNode_p)
{
	if (this->sceneExists(scnName))
	{
		ToastComponent::GetInstance()->addMessage("Scene Already exists!!");
		return nullptr;
	}
	Ogre::SceneNode* sceneNode = monCreateSceneNode(scnName,parentNode_p);
	Scene* new_scn = new Scene(this, scnType, scnName,sceneNode);
	return new_scn;
	
}

Scene* CaseHandler::CreateScene(std::string scnName, SceneType scnType)
{
	if (scnName.empty())
	{
		ToastComponent::GetInstance()->addMessage("Scene Name is Empty!!");
		return nullptr;
	}
	if (this->sceneExists(scnName))
	{
		ToastComponent::GetInstance()->addMessage("Scene Already exists!!");
		return nullptr;
	}
	Ogre::SceneNode* sceneNode = monCreateSceneNode(scnName, oScnManager->getRootSceneNode());
	Scene* new_scn = new Scene(this, scnType, scnName, sceneNode);
	return new_scn;
}

Object* CaseHandler::CreateObject(std::string objectName_p, std::filesystem::path meshPath_p ,  PhysXType type)
{
	
	// Get RenderMesh
	Ogre::MeshPtr mesh = fetchMeshByName(meshPath_p);
	if (!mesh)
	{
		ToastComponent::GetInstance()->addMessage("Unable to create Object invaild Mesh");
		return nullptr;
	}

	if (!this->objectExists(objectName_p))
	{
		Ogre::Entity* ent = this->monCreateEntity(objectName_p, mesh);
		Object* new_obj = new Object(this, ent, objectName_p, type,meshPath_p);
		return new_obj;

	}
	ToastComponent::GetInstance()->addMessage("Object already exists");
	return nullptr;
	
}

Ogre::MeshPtr CaseHandler::fetchMeshByName(std::filesystem::path meshPath_p)
{

	//this->monAddLocation(meshPath_p.parent_path(), OGRE_MESH_GROUP); // must get initialized once a new path is added!
	Ogre::MeshPtr mesh = this->monGetMesh(meshPath_p.filename().string());

	if (!mesh)
	{
		ToastComponent::GetInstance()->addMessage("Mesh file : " + meshPath_p.filename().string() + " does not exist! ");
		return nullptr;
	}

	return mesh;
}

Ogre::MeshPtr CaseHandler::fetchMeshById(ResID meshID_p)
{
	for (int i = 0; i < meshVec->size(); i++)
	{
		if (meshVec->at(i)->getId() == meshID_p)
		{
			return meshVec->at(i)->getMesh();
		}
	}

	return nullptr;
}
*/
/*Ogre::TexturePtr CaseHandler::fetchImageByName(std::filesystem::path imagePath_p)
{
	this->monAddLocation(imagePath_p.parent_path(), OGRE_TEXTURE_GROUP);
	this->monster->initalizeResourceGroup(OGRE_TEXTURE_GROUP);

	// Duplicate Resource is checked!
	return this->monGetTexture(imagePath_p.filename().string());


}


Material* CaseHandler::CreateMaterial(std::filesystem::path materialPath_p, std::string materialName)
{

	Ogre::MaterialPtr ogreMaterial = monCreateMaterial(resourceHandler->readMaterialName(materialPath_p));

	if (ogreMaterial.isNull())
	{
		return nullptr;
	}

	Ogre::MaterialPtr newMat = monCreateNewMaterial(materialName);
	if (newMat)
	{
		ogreMaterial->copyDetailsTo(newMat);
		Material* mat = new Material(this, newMat,materialPath_p.string());

		return mat;
	}
	else {
		return nullptr;
	}
	

}


Image* CaseHandler::CreateImage(std::filesystem::path filePath_p)
{
	if (std::filesystem::exists(filePath_p))
	{
		Image* new_img = new Image(filePath_p);
		return new_img;
	}
	return nullptr;
	
}

void CaseHandler::unload()
{
	selectedCase.reset();
}


void CaseHandler::loadCase(std::filesystem::path yamlFilePath)
{
	RLCase rlCase = resourceHandler->fetchCaseData(yamlFilePath);
	
	Case* wCase = CreateCase(rlCase.name,yamlFilePath.filename().string());

	if (!wCase)
	{
		ToastComponent::GetInstance()->addMessage("Failed To Load Case : " + rlCase.name + "Failed to create case resource!");
		return;
	}

	for (int scenesIndex = 0; scenesIndex < rlCase.Scenes.size(); scenesIndex++)
	{
		std::weak_ptr<Scene> wScene = wCase->attachNewSceneToRoot(rlCase.Scenes.at(scenesIndex).name,SceneType(rlCase.Scenes.at(scenesIndex).scnType));
		if (wScene.expired())
		{
			ToastComponent::GetInstance()->addMessage("Failed To Load Case : " + wCase->getName() + "Failed to create scene : " + rlCase.Scenes.at(scenesIndex).name);
			return;
		}

		for (int objIndex = 0; objIndex < rlCase.Scenes.at(scenesIndex).objects.size(); objIndex++)
		{
			RLObject obj = rlCase.Scenes.at(scenesIndex).objects.at(objIndex);

			std::weak_ptr<Object> wObj =  wScene.lock()->attachNewObject(obj.name, obj.mesh.filepath, PhysXType(obj.ObjectPhysxType));
			
			if (wObj.expired())
			{
				ToastComponent::GetInstance()->addMessage("Failed To Load Case : " + wCase->getName() + "Failed to create object : " + obj.name + " in Scene : " + rlCase.Scenes.at(scenesIndex).name);
				return;
			}

			if (wObj.lock()->setMaterial(obj.material.materialFilePath, obj.material.name))
			{
				ToastComponent::GetInstance()->addMessage("culling - " + std::to_string(obj.material.culling));
				wObj.lock()->getwMaterial().lock()->setCullingMode(obj.material.culling);
				wObj.lock()->getwMaterial().lock()->setWireFrameMode(obj.material.wireframe);

				if (!obj.material.vertShader.shaderVars.empty())
				{
					wObj.lock()->getwMaterial().lock()->getVertexShader()->loadShaderVar(obj.material.vertShader.shaderVars);
				}

				if (!obj.material.fragShader.shaderVars.empty())
				{
					wObj.lock()->getwMaterial().lock()->getFragmentShader()->loadShaderVar(obj.material.fragShader.shaderVars);
				}
			}
			

		}

		// Scene Scale/Position/Rotation is set after objects have been added. As Objects under the scene will not reflect value set to the scene prior.

		

		wScene.lock()->setScale(Ogre::Vector3(rlCase.Scenes.at(scenesIndex).scale[0], rlCase.Scenes.at(scenesIndex).scale[1],
			rlCase.Scenes.at(scenesIndex).scale[2]));

		wScene.lock()->setPosition(Ogre::Vector3(rlCase.Scenes.at(scenesIndex).position[0], rlCase.Scenes.at(scenesIndex).position[1],
			rlCase.Scenes.at(scenesIndex).position[2]));

		wScene.lock()->setOrientation(Ogre::Quaternion(rlCase.Scenes.at(scenesIndex).rotation[0], rlCase.Scenes.at(scenesIndex).rotation[1],
			rlCase.Scenes.at(scenesIndex).rotation[2], rlCase.Scenes.at(scenesIndex).rotation[3]));

		
		

	}

	selectedCase.reset(wCase);
	wCase = nullptr;

	// notify GDNotifier that new csae has been create, which will trigger GUI update to reflect new case in the UI.
	this->notifyLoadCase();

	ToastComponent::GetInstance()->addMessage("Loaded");
}

std::string CaseHandler::loadDefaultCase()
{
	if (resourceHandler->openLoadFile(resourceHandler->getSourceDir().string() + CASE_DEFAULT_CASE_PATH))
	{
		return  resourceHandler->fetchNodeByMapKey(CASE_DEFAULT_CASE_NAME);
	}
	return "";



}*/

void CaseHandler::createCase(std::string name_p, std::string filename_p)
{
	mCases->emplace_back(std::make_shared<Case>(this, name_p, filename_p));

}

void CaseHandler::createScene(std::string name_p)
{
	mScenes->emplace_back(std::make_shared<Scene>(this, name_p));
}

void CaseHandler::createObject(std::string name_p, std::shared_ptr<RenderMesh> mesh)
{
	mObjects->emplace_back(std::make_shared<Object>(this, name_p, mesh));
}

void CaseHandler::createObject(std::string name_p, std::filesystem::path* mesh, std::filesystem::path* vertPath, std::filesystem::path* fragPath)
{
	createShader(vertPath->filename().string(), vertPath, fragPath);
	createRenderMesh(mesh->filename().string(), mesh, mShader->back());

	createObject(name_p, mRenderMesh->back());

}

bool CaseHandler::createShader(std::string name_p, std::filesystem::path* vertPath, std::filesystem::path* fragPath)
{
	// verify paths

	if (std::filesystem::exists(*vertPath) && std::filesystem::exists(*fragPath))
	{
		mShader->emplace_back(std::make_shared<Shader>(this, name_p, ShaderType::Vertex, *vertPath, *fragPath));
		this->loadShader(mShader->back().get());
		return true;

	}
	else {
		ToastComponent::GetInstance()->addMessage("Invaild vert/frag Paths provided for Shader creation!");
		return false;

	}

}

bool CaseHandler::createRenderMesh(std::string name_p, std::filesystem::path* mesh, std::shared_ptr<Shader> shader)
{
	if (std::filesystem::exists(*mesh))
	{
		mRenderMesh->emplace_back(std::make_shared<RenderMesh>(this, name_p, *mesh,shader));
		mRenderMesh->back()->loadRenderMesh();
		return true;
	}
	else {
		ToastComponent::GetInstance()->addMessage("Invaild mesh Path provided for RenderMesh creation!");
		return false;
	}
}

void CaseHandler::loadCase(std::shared_ptr<Case> case_p)
{
	// refresh Vulkan
	if (case_p->getScenes())
	{
		for (auto& scene : *case_p->getScenes())
		{
			loadScene(scene);

		}
	}


}

void CaseHandler::loadScene(std::shared_ptr<Scene> scene_p)
{
	for (auto& scene : *scene_p->getAttachedScenes())
	{
		loadScene(scene); //// RECURSIVE ------------------|
	}
	for (auto& obj : *scene_p->getObjects())
	{
		auto mesh = obj->mesh;
		monster->addLoadMesh(mesh.get());
	}

}

void CaseHandler::saveScenes(const std::vector<std::shared_ptr<Scene>>* scenesVec, YAML::Emitter& out)
{
	
	for (size_t i = 0; i < scenesVec->size(); i++)
	{
		std::shared_ptr<Scene> scn = scenesVec->at(i);

		resourceHandler->saveScnScn(scn.get(), out);

		// scn in scn
		if (scn->getAttachedScenes() && scn->getAttachedScenes()->size() > 0)
		{
			resourceHandler->startSceneSave(out);
			saveScenes(scn->getAttachedScenes(), out);
			resourceHandler->endSceneSave(out);
		}

		// object in scn
		if (scn->getObjects() && scn->getObjects()->size() > 0)
		{
			resourceHandler->startSceneObjSave(scn.get(), out);

			for (size_t j = 0; j < scn->getObjects()->size(); j++)
			{
				resourceHandler->saveScnObj(scn->getObjects()->at(j).get(), out);
			}

			resourceHandler->endSceneObjSave(scn.get(), out);

		}


		resourceHandler->endSceneScnSave(out);

	}
	
}

void CaseHandler::saveCase(std::shared_ptr<Case> case_p)
{
	YAML::Emitter out = YAML::Emitter();

	if (case_p)
	{
		resourceHandler->startSaveCase(case_p.get(), out);

		if (case_p->getScenes() && case_p->getScenes()->size() > 0)
		{
			resourceHandler->startSceneSave(out);
			saveScenes(case_p->getScenes(), out);
			resourceHandler->endSceneSave(out);
		}

		resourceHandler->SaveCase(out);
	}
	else {
		ToastComponent::GetInstance()->addMessage("NO CASE SELECTED!");
	}

}

void CaseHandler::openCase(std::filesystem::path& path)
{
	CaseResource caseRes = resourceHandler->readCaseFile(path);

	createCase(caseRes.getName(), *caseRes.getFileName());
	std::shared_ptr<Case> caseObj = mCases->back();
	for (size_t i = 0; i < caseRes._scenes.size(); i++)
	{
		 caseObj->attachNewScene(openScene(caseRes._scenes.at(i)));
	}

}

std::shared_ptr<Scene> CaseHandler::openScene(SceneResource resource)
{
	createScene(resource.getName());
	std::shared_ptr<Scene> scn = mScenes->back();
	for (size_t i = 0; i < resource._scenes.size(); i++)
	{
		scn.get()->attachNewScene(openScene(resource._scenes.at(i))); ///// RECURSIVE------------|
		
	}
	//objects
	for (size_t i = 0; i < resource._objects.size(); i++)
	{
		ObjectResource obj = resource._objects.at(i);
		RenderMeshResource* mesh = obj.meshResource;
		if (!mesh)
		{
			throw std::runtime_error("INVALID MESH!");
		}
		ShaderResource* shader = mesh->shaderResource;
		if (!shader)
		{
			throw std::runtime_error("INVALID SHADER!");
		}

		createShader(shader->getName(), &shader->vertPath, &shader->fragPath);
		createRenderMesh(mesh->getName(), &mesh->meshFile, mShader->back());
		auto renderMesh = mRenderMesh->back();
		renderMesh->fragParameters = mesh->fragParameters;
		renderMesh->position = mesh->position;
		renderMesh->rotation = mesh->rotation;
		renderMesh->scale = mesh->scale;
		createObject(obj.getName(), mRenderMesh->back());

		scn->attachNewObject(mObjects->back());
	}

	return scn;
}

void CaseHandler::loadSlugObject(const std::filesystem::path& fontPath)
{
	slugMesh->obj->loadRenderMesh();
	mRenderMesh->push_back(slugMesh->obj);
	createObject("SLUG", slugMesh->obj);
}

void CaseHandler::addSlugFont(const std::filesystem::path& fontPath)
{
	slugMesh->obj->addFontAtlas(fontPath);
}

void CaseHandler::initSlugObject()
{
	if (slugMesh->obj)
	{
		throw std::runtime_error("SLUGHORN CAN ONLY BE MADE ONCE!");
	}

	auto slugVert = ResourceHandler::GetInstance()->fetchFileInGroup("slugH_vert.slang", ResourceGroup::SHADER);
	auto slugFrag = ResourceHandler::GetInstance()->fetchFileInGroup("slugH_frag.slang", ResourceGroup::SHADER);

	std::shared_ptr<SlugShader> shader = std::make_shared<SlugShader>(this, "SLUG_SHADER", ShaderType::Fragment,
		*slugVert,
		*slugFrag
	); // SHADER MODELS ARE NULL 
	this->loadShader(shader.get());
	mShader->push_back(shader);
	SlugMesh* mesh = new SlugMesh(this, "SLUG_MESH", shader);
	slugMesh->obj.reset(mesh);
}

void CaseHandler::attachSlugToCase(std::shared_ptr<Case> selCase)
{
	if (slugMesh->obj->fontsData.empty())
	{
		ToastComponent::GetInstance()->addMessage("ADD A FONT FIRST!!!!");
		return;
	}
	createScene("Slug");
	createObject("SlugObj",slugMesh->obj);
	mScenes->back()->attachNewObject(mObjects->back());
	selCase->attachNewScene(mScenes->back());

}



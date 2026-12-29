#pragma once

#include <base/Mediator.h>

class GuiSlugViewerModel : public ModelComponent {
public:

	std::shared_ptr<Observ<SlugMesh>> slugMesh;

	std::string writter = "";

	GuiSlugViewerModel(const char* name_p) : ModelComponent(name_p) {}

	void init() override {

		this->slugMesh = this->gdSource->getCaseHandler()->slugMesh;

	}

	void loadSlugMesh() {
		this->gdSource->getCaseHandler()->loadSlugObject("C:/Users/lenovo/source/repos/mHorseShoeeVCmake/mHorseShoe/required/assets/fonts/Dosis-VariableFont_wght.ttf");
	}

	void addSlugFont(const std::filesystem::path& path) {
		this->gdSource->getCaseHandler()->addSlugFont(path);
	}

	void selectFont(uint32_t index) {
		slugMesh->obj->currentFont = index;
	}

	void loadVertex() {
		slugMesh->obj->loadCurrentAtlas();
	}

	void writeString() {
		if (!writter.empty())
		{
			slugMesh->obj->writeString(writter);
		}
		
	}
	
};

class GuiSlugViewerView : public ViewComponent {
public:
	
	GuiSlugViewerModel* model;

	int selectedFontFile = 0;

	GuiSlugViewerView(GuiSlugViewerModel* model_p,const char* name_p): ViewComponent(name_p)
	{
		model = model_p;
	}

	void view() override;
};
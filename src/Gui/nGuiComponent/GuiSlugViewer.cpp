#pragma once

#include <Gui/nGuiComponent/GuiSlugViewer.h>

void GuiSlugViewerView::view()
{
	ImGui::Begin("Slug Viewer");
	
	if (!model->slugMesh->obj)
	{
		/*if (ImGui::Button("Load SlugMesh"))
		{
			model->loadSlugMesh();
		}*/
		ImGui::Text("SULG NOT LOADED!");
	}
	else {
		ImGui::Text("Slug Mesh Name : "); ImGui::SameLine();
		ImGui::Text(model->slugMesh->obj->getName().c_str());

		ImGui::Text("CURRENT SELECTION : "); ImGui::SameLine();
		if (model->slugMesh->obj->fontsData.size() > model->slugMesh->obj->currentFont)
		{
			ImGui::Text(model->slugMesh->obj->fontsData.at(model->slugMesh->obj->currentFont).fontName.c_str());
		}
		else {
			ImGui::Text("NONE");
		}

		selectedFontFile = ResourceSelector(model->slugMesh->obj->fontFiles, "Font Files", selectedFontFile);

		if (ImGui::Button("add Font"))
		{
			model->addSlugFont(model->slugMesh->obj->fontFiles->at(selectedFontFile));
		}

		ImGui::Spacing();

		for (size_t i = 0; i < model->slugMesh->obj->fontsData.size(); i++)
		{
			if (ImGui::TreeNode(model->slugMesh->obj->fontsData.at(i).fontName.c_str())) {

				ImGui::Text("Band Texture Data");
				ImGui::Text(std::to_string(model->slugMesh->obj->fontsData.at(i).bandTexSize).c_str());
				ImGui::Text("Curve Texture Data");
				ImGui::Text(std::to_string(model->slugMesh->obj->fontsData.at(i).curveTexSize).c_str());
				if (ImGui::Button("Select"))
				{
					model->slugMesh->obj->currentFont = i;
				}

				ImGui::TreePop();
			}


		}

		ImGui::Spacing();

		if (ImGui::Button("vertexLoad"))
		{
			model->loadVertex();
		}
		if (ImGui::InputText("Sample", &model->writter)) {
			model->writeString();
		}
		if (ImGui::Button("Set Text"))
		{
			model->writeString();
		}
	}

	ImGui::End();
}
#include "PickingPass.h"
#include "Picking.h"
#include "Shader.h"

PickingPass::PickingPass(PickingTexture& target, Shader& shader)
	: target_(target), shader_(shader)
{
}

void PickingPass::Execute(const std::vector<std::unique_ptr<RenderItem>>& items, 
                            const glm::mat4& view, const glm::mat4& projection) const
{
    //bind to picking texture and store index information
    target_.EnableWriting();
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    for (size_t i = 0; i < items.size(); i++)
    {
        //第i个模型未被禁用
        if (!items[i]->isDisabled())
            for (size_t j = 0; j < items[i]->getModel().getMeshes().size(); j++)
            {
                Material& material = *(items[i]->getModel().getMeshes()[j].material);
                material.setShader(&shader_);
                material.m_shader->use();
                material.m_shader->setMVP(items[i]->transform.getModelMat(),
                    view, projection);
                material.m_shader->setUint("ModelIndex", i);
                material.m_shader->setUint("MeshSize", items[i]->getModel().getMeshes().size());
                items[i]->getModel().getMeshes()[j].Draw_PickingEffects(j);
            }
    }
    target_.DisableWriting();
}



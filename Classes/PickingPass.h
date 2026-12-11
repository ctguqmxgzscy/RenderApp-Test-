#pragma once
#include <memory>
#include <vector>
#include "../glm/glm.hpp"

class PickingTexture;
class RenderItem;
class Shader;

class PickingPass 
{
public :
	PickingPass(PickingTexture& target, Shader& shader);

	void Execute(const std::vector<std::unique_ptr<RenderItem>>& items,
					const glm::mat4& view, const glm::mat4& projection) const;

private:
	PickingTexture& target_;
	Shader& shader_;
};
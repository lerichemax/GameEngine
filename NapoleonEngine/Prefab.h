#pragma once
#include "Scene.h"

class Prefab final : public BaseScene
{
	friend class PrefabsManager;
	friend class Scene;

public:
	explicit Prefab(std::string const& name);

	std::shared_ptr<GameObject> CreateGameObject() override;
	void Serialize(StreamWriter& writer) const;

private:
	ecs::Entity m_pRootEntity;
};
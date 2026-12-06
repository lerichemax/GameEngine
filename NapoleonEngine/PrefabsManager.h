#pragma once

#include <memory>

#include "Singleton.h"

class Scene;
class Prefab;
class JSonReader;
class PrefabsManager final : public Singleton<PrefabsManager>
{
public:
	PrefabsManager();
	~PrefabsManager();
	PrefabsManager(PrefabsManager const& other) = delete;
	PrefabsManager(PrefabsManager&& other) = delete;
	PrefabsManager& operator=(PrefabsManager const&) = delete;
	PrefabsManager& operator=(PrefabsManager&&) = delete;
		
	std::shared_ptr<Prefab> CreatePrefab(std::string const& name);
	void SavePrefab(std::weak_ptr<Prefab> pPrefab);
	void InstantiatePrefab(std::string const& name, Scene* const targetScene) const;

private:
	friend class Singleton<PrefabsManager>;

	class PrefabsManagerImpl;
	std::unique_ptr<PrefabsManagerImpl> m_pImpl;
};

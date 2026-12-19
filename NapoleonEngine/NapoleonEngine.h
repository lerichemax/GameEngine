#pragma once

namespace ecs {
	struct Component;
}

class Renderer;
class Timer;
class PrefabsManager;
class Prefab;
class NapoleonEngine
{
public:
	NapoleonEngine(unsigned int Width, unsigned int Height, std::string const& name);
	virtual void Cleanup();
	void Run();
		
	static void Quit();
	static NapoleonEngine* GetEngine();

	//These should be global helpers
	int GetWindowWidth() const;
	int GetWindowHeight() const;

	void AddPrefab(Prefab const* pPrefab) const;

private:
	static bool m_bQuit;
	static NapoleonEngine* m_pEngine;

	std::unique_ptr<Renderer> m_pRenderer;
	std::unique_ptr<Timer> m_pTimer;

	void StartHeapControl();
	void DumpMemoryLeaks();
};
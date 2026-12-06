#include "PCH.h"
#include "NapoleonEngine.h"

#include "TestScene.h"
#include "2DPlanets.h"

#include "Debugger.h"
#include "Config.h"

#include <iostream>

void RegisterScenes()
{
	SceneManager::Get().AddScene(new TestScene{});
	SceneManager::Get().AddScene(new Planets{});
	SceneManager::Get().LoadScene("Planets");
}

int main()
{
	auto engine = NapoleonEngine{ 1000, 1000, "Tests" };

	RegisterScenes();
	
	engine.Run();

	return 0;
}
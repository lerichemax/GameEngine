#pragma once
#include "Shapes.h"

using namespace geo;

struct SDL_Window;
struct SDL_Renderer;
struct Shape;
class Texture2D;
class TransformComponent;
class Camera2D;

namespace ecs 
{
	class Registry;
}

struct SDLDestroyer
{
	void operator()(SDL_Window* pWindow) const;
	void operator()(SDL_Renderer* pRenderer) const;
};

class IRenderer
{
public:
	virtual ~IRenderer() = default;
	virtual void RenderShape(geo::Shape const& pShape, glm::vec2 const& loc) const = 0;
};

class RendererLocator final
{
public:
	static IRenderer* Get() { return m_pRendererService; }
	static void RegisterRenderer(IRenderer* const pRendererService) { m_pRendererService = pRendererService; }

private:
	static IRenderer* m_pRendererService;
};

//TODO: Update renderer 
// We want a renderer system that will call the engine renderer
// We also want to all rendering happening in this class, so no Draw or fill function in Shapes
class Renderer final : public IRenderer
{
public:
	Renderer(unsigned int Width, unsigned int Height, std::string const& name);
	~Renderer();

	void Render(ecs::Registry* const pRegistry, Color const& backgroundColor);
	void Destroy();

	void RenderTexture(Texture2D& texture, float x, float y) const;
	void RenderTexture(Texture2D& texture, float x, float y, float Width, float Height) const;
	void RenderTexture(Texture2D& texture, glm::mat3 const& transform) const;
	void RenderShape(geo::Shape const& pShape, glm::vec2 const& loc) const override;
		
	SDL_Renderer* const GetSDLRenderer() { return m_pRenderer.get(); }

	int GetWindowWidth() const { return m_WindowWidth; } // maybe remove
	int GetWindowHeight() const { return m_WindowHeight; } // maybe remove
	
private:
	Renderer();
		
	std::unique_ptr<SDL_Renderer, SDLDestroyer> m_pRenderer{};
	std::unique_ptr<SDL_Window, SDLDestroyer> m_pWindow{};

	int m_WindowWidth{};
	int m_WindowHeight{};

	int GetOpenGLDriverIndex();

	void CreateSDLWindow(unsigned int Width, unsigned int Height, std::string const& name);
};

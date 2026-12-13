#pragma once
#include <SDL_opengl.h>
#include <any>

#include "Renderer.h"
#include "Singleton.h"
#include "Shapes.h"
#include <glm/glm.hpp>


using namespace geo;
using namespace glm;

enum LogLevel
{
	Info, Warning, Error, None
};

inline void WriteLog(const char* level, const char* format, ...)
{
	va_list arg;
	va_start(arg, format);
	std::string formatStr{ std::string{level} + std::string{format} + "\n" };
	vprintf(formatStr.c_str(), arg);
	va_end(arg);
}
namespace ecs
{
	class Registry;
}

class Debugger final : public Singleton<Debugger>
{
public:
	~Debugger();
	void SetConsoleColor(LogLevel level) const;
		
	void DrawDebugLine(vec2 const& startPoint, vec2 const& endPoint, Color const& Color);
	void DrawDebugPoint(vec2 const& Pos, int thickness, Color const& Color);
	void DrawDebugCircle(vec2 const& center, int radius, Color const& Color);
	void DrawDebugRectangle(vec2 const& Pos, int witdth, int Height, Color const& Color);
	void DrawDebugShape(geo::Shape* const pShape);

	template <typename T> bool TryGetConfig(std::string_view const& name, T& confValue) const;
	template <typename T> void AddConfig(std::string_view const& name, T const& confValue);

	
private:
	friend class Singleton<Debugger>;

	friend void Renderer::Render(ecs::Registry* const pRegistry, Color const& backgroundColor);
		
	Debugger();

	HANDLE m_ConsoleHandle;

	std::vector<geo::Shape*> m_Shapes;
	std::vector<geo::Shape*> m_OwnedShapes;
	std::map<std::string_view, std::any> m_DebugConfig;

	void Render(Renderer* const pRenderer);
};

#define FORMAT_LOG(level) #level " : " 

#define LOG_INFO(format, ...) Debugger::Get().SetConsoleColor(LogLevel::Info); WriteLog(FORMAT_LOG(INFO), format __VA_OPT__(,) __VA_ARGS__); Debugger::Get().SetConsoleColor(LogLevel::None);
#define LOG_WARNING(format, ...) Debugger::Get().SetConsoleColor(LogLevel::Warning); WriteLog(FORMAT_LOG(WARNING), format __VA_OPT__(,) __VA_ARGS__); Debugger::Get().SetConsoleColor(LogLevel::None);
#define LOG_ERROR(format, ...) Debugger::Get().SetConsoleColor(LogLevel::Error); WriteLog(FORMAT_LOG(ERROR), format __VA_OPT__(,) __VA_ARGS__); Debugger::Get().SetConsoleColor(LogLevel::None);

template <typename T>
inline bool Debugger::TryGetConfig(std::string_view const& name, T& confValue) const
{
	if (!m_DebugConfig.contains(name))
	{
		LOG_WARNING("%s not found in debug config", name.data());
		return false;
	}

	confValue = any_cast<T>(m_DebugConfig.at(name));
	return true;
}

template <typename T>
inline void Debugger::AddConfig(std::string_view const& name, T const& confValue)
{
	if (m_DebugConfig.contains(name))
	{
		LOG_WARNING("%s already registered in debug config. Overwriting value.", name);
	}

	m_DebugConfig[name] = confValue;
}

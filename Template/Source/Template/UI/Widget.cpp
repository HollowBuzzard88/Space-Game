#include "pch.h"
#include "Template/UI/Widget.h"

// Default to nullptr because neither glad nor AssetManager have been initialized yet
std::shared_ptr<Template::Shader> Template::Widget::s_QuadShader = nullptr;
std::shared_ptr<Template::VertexArray> Template::Widget::s_QuadVA = nullptr;

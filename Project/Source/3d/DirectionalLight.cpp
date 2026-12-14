#include "DirectionalLight.h"

#include "Graphics/GraphicsSystem.h"

DirectionalLight::DirectionalLight() = default;

DirectionalLight::~DirectionalLight() = default;

bool DirectionalLight::Initialize() {
	if (!m_buffer.Create(GraphicsSystem::GetInstance()->GetDevice())) {
		return false;
	}

	//使用しない場合でもGPUデータの転送をしておく
	Update();

	return true;
}

void DirectionalLight::Update() {
	m_buffer->color = m_color;
	m_buffer->direction = m_direction;
	m_buffer->intensity = m_is_enabled ? m_intensity : 0.0f;
}

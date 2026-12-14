#include "PointLight.h"

#include "Graphics/GraphicsSystem.h"

PointLight::PointLight() = default;

PointLight::~PointLight() = default;

bool PointLight::Initialize() {
	if (!m_buffer.Create(GraphicsSystem::GetInstance()->GetDevice())) {
		return false;
	}

	//使用しない場合でもGPUデータの転送をしておく
	Update();

	return true;
}

void PointLight::Update() {
	m_buffer->color = m_color;
	m_buffer->position = m_position;
	m_buffer->intensity = m_is_enabled ? m_intensity : 0.0f;
	m_buffer->radius = m_radius;
	m_buffer->decay = m_decay;
}


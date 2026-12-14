#define NOMINMAX
#include "SpotLight.h"

#include "Graphics/GraphicsSystem.h"

#include <algorithm>

namespace {
	constexpr float k_epsilon = 1e-5f;
}

SpotLight::SpotLight() = default;

SpotLight::~SpotLight() = default;

bool SpotLight::Initialize() {
	if (!m_buffer.Create(GraphicsSystem::GetInstance()->GetDevice())) {
		return false;
	}

	//使用しない場合でもGPUデータの転送をしておく
	Update();

	return true;
}

void SpotLight::Update() {
	m_buffer->color = m_color;
	m_buffer->position = m_position;
	m_buffer->intensity = m_is_enabled ? m_intensity : 0.0f;
	m_buffer->direction = m_direction;
	m_buffer->distance = m_distance;
	m_buffer->decay = m_decay;
	m_buffer->cos_angle = m_cos_angle;
	m_cos_falloff_start = std::max(m_cos_falloff_start, m_cos_angle + k_epsilon);
	m_buffer->cos_falloff_start = m_cos_falloff_start;
}

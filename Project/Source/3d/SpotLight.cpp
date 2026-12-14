#include "SpotLight.h"

#include "Graphics/D3D12Utility.h"
#include "Graphics/GraphicsSystem.h"

SpotLight::SpotLight() = default;

SpotLight::~SpotLight() {
	if (m_constant_buffer_resource && m_constant_buffer_data) {
		m_constant_buffer_resource->Unmap(0, nullptr);
		m_constant_buffer_data = nullptr;
	}
}

void SpotLight::Initialize() {
	//定数バッファリソースの作成
	m_constant_buffer_resource = D3D12Utility::CreateBufferResource(GraphicsSystem::GetInstance()->GetDevice(), sizeof(ConstantBufferData));
	//書き込むためのアドレスを取得
	m_constant_buffer_resource->Map(0, nullptr, reinterpret_cast<void**>(&m_constant_buffer_data));

	//一度更新を行う
	Update();
}

void SpotLight::Update() {
	if (!m_constant_buffer_data) {
		return;
	}

	m_constant_buffer_data->color = m_color;
	m_constant_buffer_data->position = m_position;
	m_constant_buffer_data->intensity = m_intensity;
	m_constant_buffer_data->direction = m_direction;
	m_constant_buffer_data->distance = m_distance;
	m_constant_buffer_data->decay = m_decay;
	m_constant_buffer_data->cos_angle = m_cos_angle;
	m_constant_buffer_data->cos_falloff_start = m_cos_falloff_start;

	if (m_cos_angle == m_cos_falloff_start) {
		m_cos_falloff_start = m_cos_angle + 0.1f;
	}
}

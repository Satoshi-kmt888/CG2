#include "PointLight.h"

#include "Graphics/D3D12Utility.h"
#include "Graphics/GraphicsSystem.h"

PointLight::PointLight() = default;

PointLight::~PointLight() {
	if (m_constant_buffer_resource && m_constant_buffer_data) {
		m_constant_buffer_resource->Unmap(0, nullptr);
		m_constant_buffer_data = nullptr;
	}
}

void PointLight::Initialize() {
	//定数バッファリソースの作成
	m_constant_buffer_resource = D3D12Utility::CreateBufferResource(GraphicsSystem::GetInstance()->GetDevice(), sizeof(ConstantBufferData));
	//書き込むためのアドレスを取得
	m_constant_buffer_resource->Map(0, nullptr, reinterpret_cast<void**>(&m_constant_buffer_data));

	//一度更新を行う
	Update();
}

void PointLight::Update() {
	if (!m_constant_buffer_data) {
		return;
	}

	m_constant_buffer_data->color = m_color;
	m_constant_buffer_data->position = m_position;
	m_constant_buffer_data->intensity = m_intensity;
	m_constant_buffer_data->radius = m_radius;
	m_constant_buffer_data->decay = m_decay;
}


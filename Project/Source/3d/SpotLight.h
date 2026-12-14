#pragma once

#include "Graphics/ConstantBuffer.h"
#include "Light.h"
#include "Math/Vector3.h"
#include "Math/Vector4.h"

#include <d3d12.h>

/// <summary>
/// スポットライト
/// </summary>
class SpotLight : public Light{
public:
	struct ConstantBufferData {
		Vector4 color;
		Vector3 position;
		float intensity;
		Vector3 direction;
		float distance;
		float decay;
		float cos_angle;
		float cos_falloff_start;
		float pad;
	};

	//=========================================================
	// public methods
	//=========================================================

	SpotLight();
	~SpotLight() override;

	bool Initialize() override;
	void Update() override;

	D3D12_GPU_VIRTUAL_ADDRESS GetGPUVirtualAddress() const {
		return m_buffer.GetGPUAddress();
	}

	//=========================================================
	// accessor
	//=========================================================

	const Vector3& GetPosition() const { return m_position; }
	const Vector3& GetDirection() const { return m_direction; }
	float GetDistance() const { return m_distance; }
	float GetDecay() const { return m_decay; }
	float GetCosAngle() const { return m_cos_angle; }
	float GetCosFalloffStart() const { return m_cos_falloff_start; }

	//---------------------------------------------------------

	void SetPosition(const Vector3& position) { m_position = position; }
	void SetDirection(const Vector3& direction) { m_direction = direction; }
	void SetDistance(float distance) { m_distance = distance; }
	void SetDecay(float decay) { m_decay = decay; }
	void SetCosAngle(float cos_angle) { m_cos_angle = cos_angle; }
	void SetCosFalloffStart(float cos_falloff_start) { m_cos_falloff_start = cos_falloff_start; }

private:
	//CPU側の設定値
	Vector3 m_position = { 0.0f, 3.0f, 0.0f };
	Vector3 m_direction = { 0.0f, -1.0f, 0.0f };
	float m_distance = 10.0f;
	float m_decay = 1.0f;
	float m_cos_angle = 0.5f;
	float m_cos_falloff_start = 0.8f;

	//GPUリソース
	ConstantBuffer<ConstantBufferData> m_buffer;
};


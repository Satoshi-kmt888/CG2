#pragma once

#include "Graphics/ConstantBuffer.h"
#include "Light.h"
#include "Math/Vector3.h"
#include "Math/Vector4.h"

#include <array>
#include <d3d12.h>

/// <summary>
/// ポイントライト
/// </summary>
class PointLight : public Light {
public:
	//GPU転送データ
	struct ConstantBufferData {
		Vector4 color;    //色
		Vector3 position; //位置
		float intensity;  //輝度
		float radius;     //ライトの届く最大距離
		float decay;      //減衰率
		std::array<float, 2> pad;
	};

	//=========================================================
	// public methods
	//=========================================================

	PointLight();
	~PointLight() override;

	bool Initialize() override;
	void Update() override;

	D3D12_GPU_VIRTUAL_ADDRESS GetGPUVirtualAddress() const {
		return m_buffer.GetGPUAddress();
	}

	//=========================================================
	// accessor
	//=========================================================

	const Vector3& GetPosition() const { return m_position; }
	float GetRadius() const { return m_radius; }
	float GetDecay() const { return m_decay; }

	//---------------------------------------------------------

	void SetPosition(const Vector3& position) { m_position = position; }
	void SetRadius(float radius) { m_radius = radius; }
	void SetDecay(float decay) { m_decay = decay; }

private:
	//CPU側の設定値
	Vector3 m_position = { 0.0f, -1.0f, 0.0f };
	float m_radius = 5.0f;
	float m_decay = 1.0f;

	//GPUリソース
	ConstantBuffer<ConstantBufferData> m_buffer;
};


#pragma once

#include "Math/Vector3.h"
#include "Math/Vector4.h"

#include <array>
#include <d3d12.h>
#include <wrl/client.h>

/// <summary>
/// ポイントライト
/// </summary>
class PointLight {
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
	~PointLight();

	void Initialize();

	void Update();

	D3D12_GPU_VIRTUAL_ADDRESS GetGPUVirtualAddress() const {
		return m_constant_buffer_resource->GetGPUVirtualAddress();
	}

	//=========================================================
	// accessor
	//=========================================================

	const Vector4& GetColor() const { return m_color; }
	const Vector3& GetPosition() const { return m_position; }
	float GetIntensity() const { return m_intensity; }
	float GetRadius() const { return m_radius; }
	float GetDecay() const { return m_decay; }

	//---------------------------------------------------------

	void SetColor(const Vector4& color) { m_color = color; }
	void SetPosition(const Vector3& position) { m_position = position; }
	void SetIntensity(float intensity) { m_intensity = intensity; }
	void SetRadius(float radius) { m_radius = radius; }
	void SetDecay(float decay) { m_decay = decay; }

private:
	//CPU側の設定値
	Vector4 m_color = { 1.0f, 1.0f, 1.0f, 1.0f };
	Vector3 m_position = { 0.0f, -1.0f, 0.0f };
	float m_intensity = 1.0f;
	float m_radius = 5.0f;
	float m_decay = 1.0f;

	//GPUリソース
	Microsoft::WRL::ComPtr<ID3D12Resource> m_constant_buffer_resource = nullptr;
	ConstantBufferData* m_constant_buffer_data = nullptr;
};


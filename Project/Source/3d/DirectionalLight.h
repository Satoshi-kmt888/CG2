#pragma once

#include "Graphics/ConstantBuffer.h"
#include "Light.h"
#include "Math/Vector3.h"
#include "Math/Vector4.h"

#include <d3d12.h>

/// <summary>
/// 平行光源を管理するクラス
/// </summary>
class DirectionalLight : public Light {
public:
	struct ConstantBufferData {
		Vector4 color;     //色
		Vector3 direction; //向き
		float intensity;   //輝度
	};

	//=========================================================
	// public methods
	//=========================================================

	DirectionalLight();
	~DirectionalLight() override;

	bool Initialize() override;
	void Update() override;

	D3D12_GPU_VIRTUAL_ADDRESS GetGPUVirtualAddress() const {
		return m_buffer.GetGPUAddress();
	}

	//=========================================================
	// accessor
	//=========================================================

	const Vector3& GetDirection() const { return m_direction; }

	//---------------------------------------------------------

	void SetDirection(const Vector3& direction) { m_direction = direction.Normalized(); }

private:
	//=========================================================
	// private variables
	//=========================================================

	//CPU側の設定値
	Vector3 m_direction = { 0.0f, -1.0f, 0.0f }; //向き

	//GPUリソース
	ConstantBuffer<ConstantBufferData> m_buffer;
};

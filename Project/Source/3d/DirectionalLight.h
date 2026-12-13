#pragma once

#include "Math/Vector3.h"
#include "Math/Vector4.h"

#include <d3d12.h>
#include <wrl/client.h>

/// <summary>
/// 平行光源を管理するクラス
/// </summary>
class DirectionalLight {
public:
	/// <summary>
	/// GPU側の定数バッファへ転送するためのライトデータ
	/// </summary>
	struct ConstantBufferData {
		Vector4 color;     //<! ライトの色
		Vector3 direction; //<! ライトの向き
		float intensity;   //<! 輝度
	};

	//=========================================================
	// public methods
	//=========================================================

	DirectionalLight();
	~DirectionalLight();

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize();

	/// <summary>
	/// 更新処理
	/// </summary>
	void Update();

	D3D12_GPU_VIRTUAL_ADDRESS GetGPUVirtualAddress() const {
		return constantBufferResource_->GetGPUVirtualAddress();
	}

	//=========================================================
	// accessor
	//=========================================================

	const Vector3& GetDirection() const { return direction_; }
	const Vector4& GetColor() const { return color_; }
	float GetIntensity() const { return intensity_; }

	//---------------------------------------------------------

	void SetDirection(const Vector3& direction) { direction_ = direction.Normalized(); }
	void SetColor(const Vector4& color) { color_ = color; }
	void SetIntensity(const float intensity) { intensity_ = intensity; }

private:
	//=========================================================
	// private variables
	//=========================================================

	//CPU側の設定値
	Vector3 direction_ = { 0.0f, -1.0f, 0.0f };
	Vector4 color_ = { 1.0f, 1.0f, 1.0f, 1.0f };
	float intensity_ = 1.0f;

	//GPUリソース
	Microsoft::WRL::ComPtr<ID3D12Resource> constantBufferResource_ = nullptr;
	ConstantBufferData* constantBufferData_ = nullptr;
};

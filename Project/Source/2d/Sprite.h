#pragma once

#include "3d/Material.h"
#include "3d/Mesh.h"
#include "Graphics/ConstantBuffer.h"
#include "Math/Matrix4x4.h"
#include "Math/Vector2.h"
#include "Math/Vector4.h"
#include "Math/WorldTransform.h"

#include <d3d12.h>
#include <memory>
#include <string>
#include <wrl/client.h>

template<typename T> using ComPtr = Microsoft::WRL::ComPtr<T>;

/// <summary>
/// 2Dスプライトを管理すクラス
/// </summary>
class Sprite {
public:
	//GPUへ送るための座標変換行列データ
	struct TransformationMatrix {
		Matrix4x4 wvp;
		Matrix4x4 world;
	};

	//=========================================================
	// public methods
	//=========================================================

	Sprite() = default;
	~Sprite();

	/// <summary>
	/// 通常のスプライトを生成
	/// </summary>
	/// <returns></returns>
	static std::unique_ptr<Sprite> Create(const std::string& filename);

	/// <summary>
	/// 描画処理
	/// </summary>
	/// <param name="transform"></param>
	/// <param name="viewProjectionMatrix"></param>
	void Draw();

	//=========================================================
	// accessor
	//=========================================================

	const WorldTransform& GetUVTransform() const { return m_material->GetTransform(); }

	const Vector2& GetPosition() const { return m_position; }
	float GetRotation() const { return m_rotation; }
	const Vector2& GetSize() const { return m_size; }
	const Vector2& GetAnchorPoint() const { return m_anchor_point; }
	const Vector4& GetColor() const { return m_material->GetColor(); }

	bool IsFlipX() const { return m_is_flip_x; }
	bool IsFlipY() const { return m_is_flip_y; }

	const Vector2& GetTextureLeftTop() const { return m_texture_left_top; }
	const Vector2& GetTextureSize() const { return m_texture_size; }

	//---------------------------------------------------------

	void SetUVTransform(const WorldTransform& transform) { m_material->SetTransform(transform); }

	void SetPosition(const Vector2& position) { m_position = position; }
	void SetRotation(float rotation) { m_rotation = rotation; }
	void SetSize(const Vector2& size) { m_size = size; }
	void SetAnchorPoint(const Vector2& anchor_point) { m_anchor_point = anchor_point; }
	void SetColor(const Vector4& color) { m_material->SetColor(color); }

	void SetIsFlipX(bool is_flip_x) { m_is_flip_x = is_flip_x; }
	void SetIsFlipY(bool is_flip_y) { m_is_flip_y = is_flip_y; }

	void SetTextureLeftTop(const Vector2& texture_left_top) { m_texture_left_top = texture_left_top; }
	void SetTextureSize(const Vector2& texture_size) { m_texture_size = texture_size; }

private:
	//=========================================================
	// private methods
	//=========================================================

	/// <summary>
	/// テクスチャサイズをイメージに合わせる
	/// </summary>
	void AdjustTextureSize(const std::string& filename);

	//=========================================================
	// private variables
	//=========================================================

	ConstantBuffer<TransformationMatrix> m_buffer;

	//パーツへの参照
	std::unique_ptr<Mesh> m_mesh = nullptr;
	std::unique_ptr<Material> m_material = nullptr;

	WorldTransform m_world_transform{};

	//基本操作
	Vector2 m_position{};
	float m_rotation{};
	Vector2 m_size{};
	Vector2 m_anchor_point{};
	Vector4 m_color{};

	//フリップ
	bool m_is_flip_x = false;
	bool m_is_flip_y = false;

	//範囲切り取り
	Vector2 m_texture_left_top{};
	Vector2 m_texture_size = {1.0f, 1.0f};
	Vector2 m_texture_base_size{};
};

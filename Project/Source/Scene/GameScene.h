#pragma once

#include "2d/Sprite.h"
#include "2d/SpriteCommon.h"
#include "3d/Camera.h"
#include "3d/DebugCamera.h"
#include "3d/Emitter.h"
#include "3d/Model.h"
#include "3d/ModelCommon.h"
#include "3d/Particle.h"
#include "3d/ParticleSystem.h"
#include "Geometry/AABB.h"
#include "IScene.h"
#include "Math/Vector3.h"
#include "Math/Vector4.h"
#include "Math/WorldTransform.h"
#include "Pipeline/PipelineParticle.h"

#include <list>
#include <memory>

class Input;
class DirectionalLight;
class PointLight;
class SpotLight;
class Sprite;
class Model;
class ParticleSystem;

/// <summary>
/// ゲームシーン
/// </summary>
class GameScene : public IScene {
public:
	struct AccelerationField {
		Vector3 acceleration;
		AABB area;
	};

	//=========================================================
	// public methods
	//=========================================================

	GameScene();
	~GameScene() override;

	void Enter() override;
	void Update() override;
	void Draw() override;
	void Exit() override;

private:
	//=========================================================
	// private methods
	//=========================================================

	//ImGui操作
	void ControlImGui();

	//カメラの更新と切り替え
	void UpdateCamera();

	//=========================================================
	// private variables
	//=========================================================

	//入力
	Input* m_input = nullptr;

	//カメラ
	Camera m_camera{ 1280.0f, 720.0f };
	//デバッグカメラ
	DebugCamera m_debug_camera{};
	bool m_is_debug_camera_enabled = false;

	//平行ライト
	std::unique_ptr<DirectionalLight> m_directional_light;
	Vector4 m_directional_light_color = { 1.0f, 1.0f, 1.0f, 1.0f };
	//ポイントライト
	std::unique_ptr<PointLight> m_point_light;
	Vector4 m_point_light_color = { 1.0f, 1.0f, 1.0f, 1.0f };
	//スポットライト
	std::unique_ptr<SpotLight> m_spot_light;
	Vector4 m_spot_light_color = { 1.0f, 1.0f, 1.0f, 1.0f };

	//描画前準備クラス
	SpriteCommon* m_sprite_common = nullptr;
	ModelCommon* m_model_common = nullptr;
	PipelineParticle m_pipeline_particle{};

	//スプライト
	std::unique_ptr<Sprite> m_sprite;
	Vector2 m_sprite_pos = { 0.0f, 0.0f };
	float m_sprite_rotation = 0.0f;
	Vector2 m_sprite_size = { 512.0f, 512.0f };
	Vector2 m_sprite_anchor_point = { 0.5f, 0.5f };
	Vector2 m_sprite_texture_left_top = { 0.0f, 0.0f };
	Vector2 m_sprite_texture_size = { 512.0f, 512.0f };

	//モデル
	std::unique_ptr<Model> m_model;
	WorldTransform m_model_transform{};

	//パーティクル
	std::list<Particle> m_particles;
	std::unique_ptr<ParticleSystem> m_particle_system;
	//エミッター
	Emitter m_emitter;
	//フィールド
	AccelerationField m_field;
	bool m_is_field_enabled = false;

	//地面
	std::unique_ptr<Model> m_terrain;
	WorldTransform m_terrain_transform{};
};


#include "GameScene.h"

#include "3d/DirectionalLight.h"
#include "3d/PointLight.h"
#include "3d/SpotLight.h"
#include "Graphics/GraphicsSystem.h"
#include "Input/Input.h"
#include "Physics/Collision.h"

#include <imgui.h>
#include <numbers>

namespace {
	//Δタイム
	constexpr float k_delta_time = 1.0f / 60.0f;
}

GameScene::GameScene() = default;

GameScene::~GameScene() = default;

void GameScene::Enter() {
	//入力クラスのインスタンスを取得
	m_input = Input::GetInstance();

	auto device = GraphicsSystem::GetInstance()->GetDevice();

	//スプライト描画前処理用
	m_sprite_common = SpriteCommon::GetInstance();
	if (!m_sprite_common->Initialize(device)) {
		return;
	}

	//モデル描画前処理用
	m_model_common = ModelCommon::GetInstance();
	if (!m_model_common->Initialize(device)) {
		return;
	}

	//パーティクルパイプライン
	if (!m_pipeline_particle.Initialize(device)) {
		return;
	}

	//カメラ
	m_camera.Initialize(1280.0f, 720.0f);
	m_camera.SetTranslation(Vector3{ 0.0f, 5.0f, -10.0f });
	m_camera.SetRotation(Vector3{ 30.0f * (std::numbers::pi_v<float> / 180.0f), 0.0f, 0.0f });

	//平行ライト
	m_directional_light = std::make_unique<DirectionalLight>();
	m_directional_light->Initialize();
	//ポイントライト
	m_point_light = std::make_unique<PointLight>();
	m_point_light->Initialize();
	m_point_light->SetPosition(Vector3{ 0.0f, 2.0f, 0.0f });
	//スポットライト
	m_spot_light = std::make_unique<SpotLight>();
	m_spot_light->Initialize();

	//スプライト
	m_sprite = Sprite::Create("uvChecker.png");

	//モデル
	m_model = Model::CreateSphere("uvChecker.png");

	//パーティクル
	m_particle_system = std::make_unique<ParticleSystem>();
	m_particle_system->Initialize();
	//エミッター
	m_emitter.world_transform.translation = { 0.0f, 0.0f, 0.0f };
	m_emitter.world_transform.rotation = { 0.0f, 0.0f, 0.0f };
	m_emitter.world_transform.scale = { 1.0f, 1.0f, 1.0f };
	m_emitter.count = 3;
	m_emitter.frequency = 0.5f;
	m_emitter.frequency_time = 0.0f;
	//フィールド
	m_field.acceleration = { 15.0f, 0.0f, 0.0f };
	m_field.area.min = { -1.0f, -1.0f, -1.0f };
	m_field.area.max = { 1.0f, 1.0f, 1.0f };

	//地面
	m_terrain = Model::CreateFromOBJ("terrain.obj");
}

void GameScene::Update() {
	//ImGui操作
	ControlImGui();

	//シーン環境のオブジェクトを更新
	UpdateCamera();
	if (m_directional_light) {
		m_directional_light->Update();
	}
	if (m_point_light) {
		m_point_light->Update();
	}
	if (m_spot_light) {
		m_spot_light->Update();
	}

	/*--- オブジェクトを更新 ---*/

	m_emitter.frequency_time += k_delta_time;
	if (m_emitter.frequency <= m_emitter.frequency_time) {
		m_particles.splice(m_particles.end(), m_particle_system->Emit(m_emitter));
		m_emitter.frequency_time -= m_emitter.frequency;
	}

	for (auto particle_iterator = m_particles.begin(); particle_iterator != m_particles.end(); ++particle_iterator) {
		if (m_is_field_enabled) {
			if (Collision::IsCollision(m_field.area, particle_iterator->transform.translation)) {
				particle_iterator->velocity += m_field.acceleration * k_delta_time;
			}
		}

		particle_iterator->transform.translation += particle_iterator->velocity * k_delta_time;
		particle_iterator->current_time += k_delta_time;
	}
	m_particle_system->SetParticle(m_particles);
	m_particle_system->Update();

	//スプライト適用
	m_sprite->SetPosition(m_sprite_pos);
	m_sprite->SetRotation(m_sprite_rotation);
	m_sprite->SetSize(m_sprite_size);
	m_sprite->SetAnchorPoint(m_sprite_anchor_point);
	m_sprite->SetTextureLeftTop(m_sprite_texture_left_top);
	m_sprite->SetTextureSize(m_sprite_texture_size);
}

void GameScene::Draw() {
	auto command_list = GraphicsSystem::GetInstance()->GetCommandList();

	//=====================================================
	// モデル
	//=====================================================

	m_model_common->SetPipelineState(command_list);
	command_list->SetGraphicsRootConstantBufferView(3, m_directional_light->GetGPUVirtualAddress());
	command_list->SetGraphicsRootConstantBufferView(5, m_point_light->GetGPUVirtualAddress());
	command_list->SetGraphicsRootConstantBufferView(6, m_spot_light->GetGPUVirtualAddress());

	//モデルを描画
	m_model->Draw(m_model_transform, m_camera);
	//地面を描画
	m_terrain->Draw(m_terrain_transform, m_camera);

	//=====================================================
	// パーティクル
	//=====================================================

	//m_pipeline_particle.Bind(command_list);

	//m_particle_system->Draw(&m_camera);

	//=====================================================
	// スプライト
	//=====================================================

	//m_sprite_common->SetPipelineState(command_list);
	//command_list->SetGraphicsRootConstantBufferView(3, m_light->GetGPUVirtualAddress());

	////スプライトを描画
	//m_sprite->Draw();
}

void GameScene::Exit() {
	Model::ClearCache();
	m_model_common->Finalize();
	m_sprite_common->Finalize();
}

void GameScene::ControlImGui() {
#ifdef USE_IMGUI
	//=========================================================
	// 設定集
	//=========================================================

	ImGui::Begin("Settings");
	/*--- カメラ ---*/
	if (ImGui::CollapsingHeader("Camera")) {
		Vector3 translation = m_camera.GetTranslation();
		ImGui::DragFloat3("transform: translation###Camera::translation", &translation.x, 0.01f);
		m_camera.SetTranslation(translation);

		Vector3 rotation = m_camera.GetRotation();
		ImGui::DragFloat3("transform: rotation###Camera::rotation", &rotation.x, 0.01f);
		m_camera.SetRotation(rotation);
	}

	/*--- 平行ライト ---*/
	if (ImGui::CollapsingHeader("DirectionalLight")) {
		//色
		Vector4 color = m_directional_light->GetColor();
		ImGui::ColorEdit4("color###DirectionalLight::color ", &color.x);
		m_directional_light->SetColor(color);

		//向き
		Vector3 direction = m_directional_light->GetDirection().Normalized();
		ImGui::DragFloat3("direction###DirectionalLight::direction", &direction.x, 0.01f, -1.0f, 1.0f);
		m_directional_light->SetDirection(Normalize(direction));

		//明るさ
		float intensity = m_directional_light->GetIntensity();
		ImGui::DragFloat("intensity###DirectionalLight::intensity", &intensity, 0.01f, 0.0f, 5.0f);
		m_directional_light->SetIntensity(intensity);

		//有効化
		bool is_enabled = m_directional_light->IsEnabled();
		ImGui::Checkbox("enabled###DirectionalLight::is_enabled", &is_enabled);
		m_directional_light->SetEnabled(is_enabled);
	}

	/*--- ポイントライト ---*/
	if (ImGui::CollapsingHeader("PointLight")) {
		//色
		Vector4 color = m_point_light->GetColor();
		ImGui::ColorEdit4("color###PointLight::color ", &color.x);
		m_point_light->SetColor(color);

		//位置
		Vector3 position = m_point_light->GetPosition();
		ImGui::DragFloat3("position###PointLight::position", &position.x, 0.01f);
		m_point_light->SetPosition(position);

		//明るさ
		float intensity = m_point_light->GetIntensity();
		ImGui::DragFloat("intensity###PointLight::intensity", &intensity, 0.01f, 0.0f, 5.0f);
		m_point_light->SetIntensity(intensity);

		//最大範囲
		float radius = m_point_light->GetRadius();
		ImGui::DragFloat("radius###PointLight::radius", &radius, 0.1f, 0.0f, 10.0f);
		m_point_light->SetRadius(radius);

		//減衰率
		float decay = m_point_light->GetDecay();
		ImGui::DragFloat("decay###PointLight::decay", &decay, 0.01f, 0.1f, 5.0f);
		m_point_light->SetDecay(decay);

		//有効化
		bool is_enabled = m_point_light->IsEnabled();
		ImGui::Checkbox("enabled###PointLight::is_enabled", &is_enabled);
		m_point_light->SetEnabled(is_enabled);
	}

	/*--- スポットライト ---*/
	if (ImGui::CollapsingHeader("SpotLight")) {
		//色
		Vector4 color = m_spot_light->GetColor();
		ImGui::ColorEdit4("color###SpotLight::color ", &color.x);
		m_spot_light->SetColor(color);

		//位置
		Vector3 position = m_spot_light->GetPosition();
		ImGui::DragFloat3("position###SpotLight::position", &position.x, 0.01f);
		m_spot_light->SetPosition(position);

		//明るさ
		float intensity = m_spot_light->GetIntensity();
		ImGui::DragFloat("intensity###SpotLight::intensity", &intensity, 0.01f, 0.0f, 5.0f);
		m_spot_light->SetIntensity(intensity);

		//向き
		Vector3 direction = m_spot_light->GetDirection();
		ImGui::DragFloat3("direction###SpotLight::direction", &direction.x, 0.01f, -1.0f, 1.0f);
		m_spot_light->SetDirection(direction);

		//距離
		float distance = m_spot_light->GetDistance();
		ImGui::DragFloat("distance###SpotLight::distance", &distance, 0.01f, 0.1f);
		m_spot_light->SetDistance(distance);

		//減衰率
		float decay = m_spot_light->GetDecay();
		ImGui::DragFloat("decay###SpotLight::decay", &decay, 0.01f, 0.1f, 5.0f);
		m_spot_light->SetDecay(decay);

		//アングル
		float cos_angle = m_spot_light->GetCosAngle();
		ImGui::SliderFloat("cos angle###SpotLight::cos_angle", &cos_angle, 0.0f, 0.99f);
		m_spot_light->SetCosAngle(cos_angle);

		//開始フォールオフ
		float cos_falloff_start = m_spot_light->GetCosFalloffStart();
		ImGui::SliderFloat("cos falloff start###SpotLight::cos_falloff_start", &cos_falloff_start, 0.0f, 0.99f);
		m_spot_light->SetCosFalloffStart(cos_falloff_start);

		//有効化
		bool is_enabled = m_spot_light->IsEnabled();
		ImGui::Checkbox("enabled###SpotLight::is_enabled", &is_enabled);
		m_spot_light->SetEnabled(is_enabled);
	}

	ImGui::End();

	//=========================================================
	// デバッグ項目
	//=========================================================

	ImGui::Begin("Debug");
	/*--- モデル ---*/
	if (ImGui::CollapsingHeader("Model")) {
		ImGui::DragFloat3("translation###ModelTranslation", &m_model_transform.translation.x, 0.01f);
		ImGui::DragFloat3("rotation###ModelRotation", &m_model_transform.rotation.x, 0.01f);
		ImGui::DragFloat3("scale###ModelScale", &m_model_transform.scale.x, 0.01f);

		//ライトタイプ
		auto light_type = static_cast<int>(m_model->GetLightType());
		ImGui::SliderInt("light type", &light_type, 0, 2);
		m_model->SetLightType(static_cast<uint32_t>(light_type));

		//反射の鋭さ
		float shininess = m_model->GetShininess();
		ImGui::DragFloat("shininess", &shininess, 0.01f, 0.0f, 256.0f);
		m_model->SetShininess(shininess);
	}

	/*--- パーティクル ---*/
	if (ImGui::CollapsingHeader("Particle")) {
		ImGui::DragFloat3("emitter translation###EmitterTranslation", &m_emitter.world_transform.translation.x, 0.01f);
		ImGui::DragFloat3("emitter rotation###EmitterRotation", &m_emitter.world_transform.rotation.x, 0.01f);
		ImGui::DragFloat3("emitter scale###EmitterScale", &m_emitter.world_transform.scale.x, 0.01f);

		ImGui::Checkbox("enable wind field", &m_is_field_enabled);

		if (ImGui::Button("Emit Particle")) {
			m_particles.splice(m_particles.end(), m_particle_system->Emit(m_emitter));
		}
	}

	/*--- スプライト ---*/
	if (ImGui::CollapsingHeader("Sprite")) {
		ImGui::DragFloat2("position###SpritePosition", &m_sprite_pos.x, 1.0f);
		ImGui::DragFloat("rotation###SpriteRotation", &m_sprite_rotation, 0.01f);
		ImGui::DragFloat2("size", &m_sprite_size.x, 1.0f);
		ImGui::DragFloat2("anchor point", &m_sprite_anchor_point.x, 0.1f, 0.0f, 1.0f);
		ImGui::DragFloat2("texture left top", &m_sprite_texture_left_top.x, 0.1f);
		ImGui::DragFloat2("texture size", &m_sprite_texture_size.x, 0.1f);
	}

	/*--- 地面 ---*/
	if (ImGui::CollapsingHeader("Terrain")) {
		//ライトタイプ
		auto light_type = static_cast<int>(m_terrain->GetLightType());
		ImGui::SliderInt("light type###Terrain::light_type", &light_type, 0, 2);
		m_terrain->SetLightType(static_cast<uint32_t>(light_type));

		//反射の鋭さ
		float shininess = m_terrain->GetShininess();
		ImGui::DragFloat("shininess###Terrain::shininess", &shininess, 0.01f, 0.0f, 256.0f);
		m_terrain->SetShininess(shininess);
	}

	ImGui::End();
#endif
}

void GameScene::UpdateCamera() {
#ifdef _DEBUG
	if (Input::GetInstance()->GetKeyboard().Trigger(DIK_F1)) {
		m_is_debug_camera_enabled = !m_is_debug_camera_enabled;
	}
#endif
	/*--- カメラを更新 ---*/

	if (m_is_debug_camera_enabled) {
		m_debug_camera.Update();
		m_camera.SetWorldMatrix(m_debug_camera.GetCamera().GetWorldMatrix());
		m_camera.SetViewProjectionMatrix(m_debug_camera.GetCamera().GetViewProjMatrix());
	} else {
		m_camera.Update();
	}
}

#include "GameScene.h"

#include "3d/DirectionalLight.h"
#include "Graphics/GraphicsSystem.h"
#include "Input/Input.h"
#include "Physics/Collision.h"

#include <imgui.h>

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

	//ライト
	m_light = std::make_unique<DirectionalLight>();
	m_light->Initialize();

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
}

void GameScene::Update() {
	//ImGui操作
	ControlImGui();

	//シーン環境のオブジェクトを更新
	UpdateCamera();
	if (m_light) { m_light->Update(); }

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
	command_list->SetGraphicsRootConstantBufferView(3, m_light->GetGPUVirtualAddress());

	//モデルを描画
	m_model->Draw(m_model_transform, m_camera);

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

	/*--- ライト ---*/
	if (ImGui::CollapsingHeader("DirectionalLight")) {
		//向き
		Vector3 direction = m_light->GetDirection().Normalized();
		ImGui::DragFloat3("direction", &direction.x, 0.01f, -1.0f, 1.0f);
		m_light->SetDirection(direction);

		//明るさ
		float intensity = m_light->GetIntensity();
		ImGui::SliderFloat("intensity", &intensity, 0.0f, 1.0f);
		m_light->SetIntensity(intensity);

		//色
		ImGui::ColorEdit4("color###DirectionalLight::color ", &light_color.x);
		m_light->SetColor(light_color);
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

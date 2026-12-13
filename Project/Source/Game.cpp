#include "Game.h"

#include "App/StarEngine.h"
#include "Debugger/D3D12ResourceLeakChecker.h"
#include "Scene/SceneManager.h"

Game::Game() = default;

Game::~Game() = default;

bool Game::Initialize() {
	leak_check = std::make_unique<D3D12ResourceLeakChecker>();

	//エンジンの初期化
	StarEngine::Initialize(k_game_title);

	//シーンマネージャーの初期化
	m_scene_manager = std::make_unique<SceneManager>();
	m_scene_manager->Initialize();

	return true;
}

void Game::Run() {
	while (StarEngine::ProcessMessage() && !m_is_finished) {
		//フレーム開始処理
		StarEngine::BeginFrame();

		Update();
		Draw();

		//フレーム終了処理
		StarEngine::EndFrame();
	}
}

void Game::Finalize() {
	m_scene_manager->Finalize();
	m_scene_manager.reset();

	//エンジンの終了
	StarEngine::Finalize();

	leak_check.reset();
}

void Game::Update() {
	m_scene_manager->Update();
}

void Game::Draw() {
	m_scene_manager->Draw();
}

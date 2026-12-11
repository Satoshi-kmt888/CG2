#pragma once

#include "Debugger/D3D12ResourceLeakChecker.h"

#include <memory>

class SceneManager;

/// <summary>
/// ゲームの起動・ループ・終了を管理する
/// </summary>
class Game {
public:
	//=========================================================
	// public methods
	//=========================================================

	Game();
	~Game();

	//コピー・ムーブ禁止
	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;
	Game(Game&&) = delete;
	Game& operator=(Game&&) = delete;

	[[nodiscard]] bool Initialize();
	void Run();
	void Finalize();

	static void RequestEndGame() { m_is_finished = true; }

private:
	//=========================================================
	// private methods
	//=========================================================

	void Update();
	void Draw();

	//=========================================================
	// private variables
	//=========================================================

	//ゲームタイトル
	static inline const wchar_t* k_game_title = L"LE2B_04_カマタ_サトシ";

	//ゲーム終了フラグ
	static inline bool m_is_finished = false;

	//リークチェック(デストラクタでチェックが入る)
	std::unique_ptr<D3D12ResourceLeakChecker> leak_check;

	//シーンマネージャー
	std::unique_ptr<SceneManager> m_scene_manager;
};


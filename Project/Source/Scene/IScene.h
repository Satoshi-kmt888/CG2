#pragma once

#include "SceneType.h"

#include <optional>

/// <summary>
/// 各シーンのインターフェイスクラス
/// </summary>
class IScene {
public:
	//==================================================
	// public methods
	//==================================================

	virtual ~IScene() = default;

	/// <summary>
	/// 開始処理
	/// </summary>
	virtual void Enter() = 0;

	/// <summary>
	/// 更新処理
	/// </summary>
	virtual void Update() = 0;

	/// <summary>
	/// 描画処理
	/// </summary>
	virtual void Draw() = 0;

	/// <summary>
	/// 終了処理
	/// </summary>
	virtual void Exit() = 0;

	std::optional<SceneType> GetNextScene() const { return m_next_scene_type; }

protected:
	//==================================================
	// private methods
	//==================================================

	/// <summary>
	/// シーン遷移を要求
	/// </summary>
	/// <param name="nextScene"></param>
	void RequestChangeScene(SceneType next_scene) { m_next_scene_type = next_scene; }

private:
	//==================================================
	// private variables
	//==================================================

	// シーン変更リクエスト
	std::optional<SceneType> m_next_scene_type = std::nullopt;
};

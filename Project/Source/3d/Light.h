#pragma once

#include "Math/Vector4.h"

/// <summary>
/// ライト基底クラス
/// </summary>
class Light/*NOSONAR*/ {
public:
	//=========================================================
	// public methods
	//=========================================================

	virtual ~Light() = default;

	virtual bool Initialize() = 0;

	virtual void Update() = 0;

	//=========================================================
	// accessor
	//=========================================================

	const Vector4& GetColor() const { return m_color; }
	float GetIntensity() const { return m_intensity; }
	bool IsEnabled() const { return m_is_enabled; }

	//---------------------------------------------------------

	void SetColor(const Vector4& color) { m_color = color; }
	void SetIntensity(float intensity) { m_intensity = intensity; }
	void SetEnabled(bool is_enabled) { m_is_enabled = is_enabled; }

protected:
	//=========================================================
	// private methods
	//=========================================================

	//全ライト共通項目
	Vector4 m_color = { 1.0f, 1.0f, 1.0f, 1.0f }; //色
	float m_intensity = 1.0f; //輝度
	bool m_is_enabled = true; //有効化
};

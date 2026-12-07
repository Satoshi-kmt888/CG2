#pragma once

#include <d3d12.h>
#include <memory>

class PipelineObject3D;

/// <summary>
/// 
/// </summary>
class ModelCommon {
public:
	//=========================================================
	// public methods
	//=========================================================

	static ModelCommon* GetInstance();

	//コピー・ムーブ禁止
	ModelCommon(const ModelCommon&) = delete;
	ModelCommon& operator=(const ModelCommon&) = delete;
	ModelCommon(ModelCommon&&) = delete;
	ModelCommon& operator=(ModelCommon&&) = delete;

	[[nodiscard]] bool Initialize(ID3D12Device* device);

	void Finalize();

	void SetPipelineState(ID3D12GraphicsCommandList* command_list);

private:
	//=========================================================
	// private methods
	//=========================================================

	ModelCommon() = default;
	~ModelCommon() = default;

	//=========================================================
	// private methods
	//=========================================================

	std::unique_ptr<PipelineObject3D> m_pipeline;
};


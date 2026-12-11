#pragma once

#include <array>
#include <cstdint>
#include <Windows.h>
#include <wrl/client.h>
#include <xaudio2.h>

/// <summary>
/// サウンドを管理するクラス
/// </summary>
class Audio {
public:
	struct ChunkHeader {
		std::array<char, 4> id;   //チャンクごとのID
		int32_t size; //チャンクサイズ
	};

	struct RiffHeader {
		ChunkHeader chunk; //RIFF
		std::array<char, 4> type;       //WAVE
	};

	struct FormatChunk {
		ChunkHeader chunk; //fmt
		WAVEFORMATEX fmt;  //波形フォーマット
	};

	struct SoundData {
		WAVEFORMATEX wfex; //波形フォーマット
		BYTE* p_buffer; //バッファの先頭アドレス
		unsigned int buffer_size; //バッファのサイズ
	};

	//=========================================================
	// public methods
	//=========================================================

	//インスタンスの取得
	static Audio* GetInstance();

	//コピーガード
	Audio(const Audio&) = delete;
	Audio& operator=(const Audio&) = delete;

	bool Initialize();

	SoundData SoundLoadWave(const char* filename);

	void SoundUnload(SoundData* soundData);

	void SoundPlayWave(const SoundData& soundData);

	void SoundLoadFile(const std::string& filename);

	void Finalize();

private:
	//=========================================================
	// private methods
	//=========================================================

	Audio() = default;
	~Audio() = default;

	//=========================================================
	// private variables
	//=========================================================

	Microsoft::WRL::ComPtr<IXAudio2> m_x_audio2;
	IXAudio2MasteringVoice* m_master_voice = nullptr;
};


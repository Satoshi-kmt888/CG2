#include "Audio/Audio.h"

#include "App/StringUtility.h"
#include "Debugger/Logger.h"

#include <cassert>
#include <fstream>
#include <mfapi.h>
#include <mfreadwrite.h>

#pragma comment(lib,"xaudio2.lib")
#pragma comment(lib,"mfplat.lib")
#pragma comment(lib,"Mfreadwrite.lib")

Audio* Audio::GetInstance() {
	static Audio instance;
	return &instance;
}

bool Audio::Initialize() {
	//XAudio2エンジンのインスタンスを生成
	if (FAILED(XAudio2Create(&m_x_audio2, 0, XAUDIO2_DEFAULT_PROCESSOR))) {
		LOG_ERROR("XAuaioのインスタンス生成に失敗しました。");
		return false;
	}

	//マスターボイスを生成
	if (FAILED(m_x_audio2->CreateMasteringVoice(&m_master_voice))) {
		LOG_ERROR("マスターボイスの生成に失敗しました。");
		return false;
	}

	//Windows Media Foundationを初期化
	if (FAILED(MFStartup(MF_VERSION, MFSTARTUP_NOSOCKET))) {
		LOG_ERROR("Windows Media Foundationの初期化に失敗");
		return false;
	}

	return true;
}

Audio::SoundData Audio::SoundLoadWave(const char* filename) {
	//--- ファイルオープン ---

	//ファイル入力ストリームのインスタンス
	std::ifstream file;
	//.wavファイルをバイナリモードで開く
	file.open(filename, std::ios_base::binary);
	//ファイルオープン失敗を検出する
	assert(file.is_open());

	//--- .wavデータ読み込み ---

	//RIFFヘッダーの読み込み
	RiffHeader riff{};
	file.read((char*)&riff, sizeof(riff));
	//ファイルがRIFFかチェック
	if (strncmp(riff.chunk.id.data(), "RIFF", 4) != 0) {
		assert(0);
	}
	//タイプがWAVEかチェック
	if (strncmp(riff.type.data(), "WAVE", 4) != 0) {
		assert(0);
	}

	//Formatチャンクの読み込み
	FormatChunk format = {};
	//チャンクヘッダーの確認
	file.read((char*)&format, sizeof(ChunkHeader));
	if (strncmp(format.chunk.id.data(), "fmt ", 4) != 0) {
		assert(0);
	}
	//チャンク本体の読み込み
	assert(format.chunk.size <= sizeof(format.fmt));
	file.read((char*)&format.fmt, format.chunk.size);

	//Dataチャンクの読み込み
	ChunkHeader data{};
	file.read((char*)&data, sizeof(data));
	//JUNKチャンクを検出した場合
	if (strncmp(data.id.data(), "JUNK", 4) == 0) {
		//読み取り位置をJUNKチャンクの終わりまで進める
		file.seekg(data.size, std::ios_base::cur);
		//再読み込み
		file.read((char*)&data, sizeof(data));
	}

	if (strncmp(data.id.data(), "data", 4) != 0) {
		assert(0);
	}
	//Dataチャンクのデータ部(波形データ)の読み込み
	auto* pBuffer = new char[data.size];
	file.read(pBuffer, data.size);

	//waveファイルを閉じる
	file.close();

	//--- 読み込んだ音声データを返す ---

	//returnするための音声データ
	SoundData sound_data = {};

	sound_data.wfex = format.fmt;
	sound_data.p_buffer = reinterpret_cast<BYTE*>(pBuffer);
	sound_data.buffer_size = data.size;

	return sound_data;
}

void Audio::SoundUnload(SoundData* sound_data) {
	//バッファのメモリを解放
	delete[] sound_data->p_buffer;

	sound_data->p_buffer = nullptr;
	sound_data->buffer_size = 0;
	sound_data->wfex = {};
}

void Audio::SoundPlayWave(const SoundData& sound_data) {
	//波形フォーマットをもとにSoundVoiceの生成
	IXAudio2SourceVoice* pSourceVoice = nullptr;
	HRESULT result = m_x_audio2->CreateSourceVoice(&pSourceVoice, &sound_data.wfex);
	assert(SUCCEEDED(result));

	//再生する波形データの設定
	XAUDIO2_BUFFER buf{};
	buf.pAudioData = sound_data.p_buffer;
	buf.AudioBytes = sound_data.buffer_size;
	buf.Flags = XAUDIO2_END_OF_STREAM;

	//波形データの再生
	result = pSourceVoice->SubmitSourceBuffer(&buf);
	result = pSourceVoice->Start();
}

void Audio::SoundLoadFile(const std::string& filename) {
	std::wstring file_path_w = StringUtility::ConvertString(filename);

	Microsoft::WRL::ComPtr<IMFSourceReader> p_reader;
	if (SUCCEEDED(MFCreateSourceReaderFromURL(file_path_w.c_str(), nullptr, &p_reader))) {
		LOG_INFO("SourceReaderの作成に失敗しました。");
	}
}

void Audio::Finalize() {
	if (m_master_voice) {
		m_master_voice->DestroyVoice();
		m_master_voice = nullptr;
	}

	if (SUCCEEDED(MFShutdown())) {
		LOG_INFO("Windows Media Founationを終了");
	}

	m_x_audio2.Reset();
}

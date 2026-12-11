#include "Audio/Audio.h"

#include "App/StringUtility.h"
#include "Debugger/Logger.h"

#include <cassert>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>

#pragma comment(lib, "xaudio2.lib")
#pragma comment(lib, "mfplat.lib")
#pragma comment(lib, "mfuuid.lib")
#pragma comment(lib, "Mfreadwrite.lib")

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

Audio::SoundData Audio::SoundLoadFile(const std::string& file_path) {
	std::wstring file_path_w = StringUtility::ConvertString(file_path);

	Microsoft::WRL::ComPtr<IMFSourceReader> reader;
	if (FAILED(MFCreateSourceReaderFromURL(file_path_w.c_str(), nullptr, &reader))) {
		LOG_ERROR("SourceReaderの作成に失敗しました。");
	}

	//PCM形式にフォーマット指定する
	Microsoft::WRL::ComPtr<IMFMediaType> pcm_type;
	MFCreateMediaType(&pcm_type);
	pcm_type->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
	pcm_type->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
	if (FAILED(reader->SetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM, nullptr, pcm_type.Get()))) {
		LOG_ERROR("音声メディアのセットに失敗しました。");
	}

	//実際にセットされたメディアタイプを取得する
	Microsoft::WRL::ComPtr<IMFMediaType> out_type;
	reader->GetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM, &out_type);

	//Waveフォーマットを取得する
	WAVEFORMATEX* wave_format = nullptr;
	MFCreateWaveFormatExFromMFMediaType(out_type.Get(), &wave_format, nullptr);

	//コンテナに格納する音声データ
	SoundData sound_data{};
	sound_data.wfex = *wave_format;

	//生成したWaveフォーマットを解放
	CoTaskMemFree(wave_format);

	//PCMデータのバッファを構築
	while (true) {
		Microsoft::WRL::ComPtr<IMFSample> sample;
		DWORD stream_index = 0;
		DWORD flags = 0;
		LONGLONG time_stamp = 0;

		//サンプルを読み込み
		if (FAILED(reader->ReadSample(MF_SOURCE_READER_FIRST_AUDIO_STREAM, 0, &stream_index, &flags, &time_stamp, &sample))) {
			LOG_ERROR("サンプルの読み込みに失敗しました。");
			break;
		}
		//ストリームの末尾に達したら抜ける
		if (flags & MF_SOURCE_READERF_ENDOFSTREAM) {
			break;
		}

		if (sample) {
			Microsoft::WRL::ComPtr<IMFMediaBuffer> buffer;
			//サンプルに含まれるサウンドデータのバッファを一つなぎにして取得
			sample->ConvertToContiguousBuffer(&buffer);

			BYTE* data = nullptr;
			DWORD max_length = 0;
			DWORD current_length = 0;
			//バッファ読み取り用にロック
			buffer->Lock(&data, &max_length, &current_length);
			//バッファの末尾にデータを追加
			sound_data.buffers.insert(sound_data.buffers.end(), data, data + current_length);
			buffer->Unlock();
		}
	}

	return sound_data;
}

void Audio::SoundUnload(SoundData* sound_data) {
	sound_data->buffers.clear();
	sound_data->wfex = {};
}

void Audio::SoundPlayWave(const SoundData& sound_data) {
	//波形フォーマットをもとにSoundVoiceの生成
	IXAudio2SourceVoice* pSourceVoice = nullptr;
	HRESULT result = m_x_audio2->CreateSourceVoice(&pSourceVoice, &sound_data.wfex);
	assert(SUCCEEDED(result));

	//再生する波形データの設定
	XAUDIO2_BUFFER buf{};
	buf.pAudioData = sound_data.buffers.data();
	buf.AudioBytes = static_cast<UINT32>(sound_data.buffers.size());
	buf.Flags = XAUDIO2_END_OF_STREAM;

	//波形データの再生
	result = pSourceVoice->SubmitSourceBuffer(&buf);
	result = pSourceVoice->Start();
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

#pragma once

#include "Base.h"

// 하나의 애니메이션이 몇개의 뼈를 컨트롤해야하는지. 그 뼈들은 무엇인지
// 이 애니메이션을 재생하는데 걸리는 총 거리
// 이 애니메이션을 구동하는 속도

BEGIN(Engine)

class CAnimation final : public CBase
{
private:
	CAnimation();
	//CAnimation(const CAnimation& rhs);
	virtual ~CAnimation() = default;

public:
	_bool isFinished() const {
		return m_isFinished;
	}

	void isStarted() {
		m_isFinished = false;
		Initialize_Animation();
	}

	void Set_TickPerSecondWeight(_float fTickPerSecondWeight) {
		m_fTickPerSecondWeight += fTickPerSecondWeight;
	}

public:
	vector<class CChannel*>* Get_Channel() {
		return &m_Channels;
	}

	_float Get_TickPerSecondWeight() {
		return m_fTickPerSecondWeight;
	}

	_float Get_Duration() {
		return m_fDuration;
	}

	_float Get_TrackPosition() {
		return m_fTrackPosition;
	}

public:
	HRESULT Initialize(const aiAnimation* pAIAnimation, const vector<class CBone*>& Bones);
	void Invalidate_TransformationMatrix(_float fTimeDelta, const vector<class CBone*>& Bones, _bool isLoop);
	void Change_Animation(vector<class CBone*>& Bones, vector<class CChannel*> Channels, _float fRatio);
	void Initialize_Animation();

	HRESULT Save_Data_Animation(ofstream& fout);

private:
	_char					m_szName[MAX_PATH] = { "" };

	_float					m_fDuration = { 0.0f };		// 전체 재생 길이
	_float					m_fTickPerSecond = { 0.0f };	// 초당 얼마나 재생을 해야하는가 (속도)
	_float					m_fTrackPosition = { 0.0f };	// 현재 애니메이션이 어디까지 재생되었는지?
	_float					m_fTickPerSecondWeight = { 1.f }; // 초당 가중치

	_uint					m_iNumChannels = { 0 };
	vector<class CChannel*> m_Channels;

	/* 현재 뼈는 어떤 키프레임을 취해야하는가? */
	vector<_uint>			m_CurrentKeyFrameIndices;

	_bool					m_isFinished = { false };
	_bool					m_isCloned = { true };

public:
	static CAnimation* Create(const aiAnimation* pAIAnimation, const vector<class CBone*>& Bones);
	CAnimation* Clone();
	virtual void Free() override;
};

END
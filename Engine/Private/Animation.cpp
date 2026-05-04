#include "Animation.h"
#include "Channel.h"
#include "Bone.h"

CAnimation::CAnimation()
	: m_isCloned{ false }

{
}

//CAnimation::CAnimation(const CAnimation& rhs)
//	: m_fDuration{ rhs.m_fDuration }
//	, m_fTickPerSecond{ rhs.m_fTickPerSecond }
//	, m_fTrackPosition{ rhs.m_fTrackPosition }
//	, m_iNumChannels{ rhs.m_iNumChannels }
//	, m_Channels{ rhs.m_Channels }
//	, m_CurrentKeyFrameIndices{ rhs.m_CurrentKeyFrameIndices }
//	, m_isFinished{ rhs.m_isFinished }
//{
//	for (auto& pChannel : m_Channels)
//		Safe_AddRef(pChannel);
//}

HRESULT CAnimation::Initialize(const aiAnimation* pAIAnimation, const vector<class CBone*>& Bones)
{
	strcpy_s(m_szName, pAIAnimation->mName.data);

	m_fDuration = (_float)pAIAnimation->mDuration;

	m_fTickPerSecond = (_float)pAIAnimation->mTicksPerSecond;

	// 이 애니메이션은 몇개의 뼈를 컨트롤해야하는가?
	m_iNumChannels = pAIAnimation->mNumChannels;

	m_CurrentKeyFrameIndices.resize(m_iNumChannels);

	for (size_t i = 0; i < m_iNumChannels; i++)
	{
		CChannel* pChannel = CChannel::Create(pAIAnimation->mChannels[i], Bones);
		if (nullptr == pChannel)
			return E_FAIL;

		m_Channels.push_back(pChannel);
	}

	return S_OK;
}

void CAnimation::Invalidate_TransformationMatrix(_float fTimeDelta, const vector<CBone*>& Bones, _bool isLoop)
{
	m_isFinished = false;

	m_fTrackPosition += m_fTickPerSecond * m_fTickPerSecondWeight * fTimeDelta;

	if (m_fDuration <= m_fTrackPosition)
	{
		if (false == isLoop)
		{
			m_isFinished = true;
			return;
		}

		m_fTrackPosition = 0.f;
	}

	for (_uint i = 0; i < m_iNumChannels; i++)
	{
		// 이 뼈의 상태행렬을 만들어서 CBone의 TransformationMatrix를 바꿔라
		m_Channels[i]->Invalidate_TransformationMatrix(Bones, m_fTrackPosition, &m_CurrentKeyFrameIndices[i]);
	}
}

void CAnimation::Change_Animation(vector<class CBone*>& Bones, vector<CChannel*> Channels, _float fRatio)
{
	for (_uint i = 0; i < m_iNumChannels; i++)
	{
		m_Channels[i]->Linear_TransformationMatrix(Bones, Channels, fRatio);
	}
}

void CAnimation::Initialize_Animation()
{
	m_fTrackPosition = 0;
	for (_uint i = 0; i < m_iNumChannels; i++)
	{
		m_CurrentKeyFrameIndices[i] = 0;
	}
}

HRESULT CAnimation::Save_Data_Animation(ofstream& fout)
{
	_uint iNameLength = (_uint)strlen(m_szName) + 1;
	fout.write(reinterpret_cast<const _char*>(&iNameLength), sizeof(_uint));
	fout.write(reinterpret_cast<const _char*>(m_szName), sizeof(_char) * iNameLength);

	fout.write(reinterpret_cast<const _char*>(&m_fDuration), sizeof(_float));
	fout.write(reinterpret_cast<const _char*>(&m_fTickPerSecond), sizeof(_float));
	fout.write(reinterpret_cast<const _char*>(&m_iNumChannels), sizeof(_uint));

	for (auto pChannel : m_Channels)
		pChannel->Save_Data_Channel(fout);

	return S_OK;
}

CAnimation* CAnimation::Create(const aiAnimation* pAIAnimation, const vector<class CBone*>& Bones)
{
	CAnimation* pInstance = new CAnimation();

	if (FAILED(pInstance->Initialize(pAIAnimation, Bones)))
	{
		MSG_BOX(TEXT("Failed To Created : CAnimation"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CAnimation* CAnimation::Clone()
{
	CAnimation* pAnimation = new CAnimation(*this);
	pAnimation->m_isCloned = true;
	return pAnimation;
}

void CAnimation::Free()
{
	if (false == m_isCloned)
	{
		for (auto& pChannel : m_Channels)
			Safe_Release(pChannel);

		m_Channels.clear();
	}
}

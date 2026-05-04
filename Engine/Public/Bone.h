#pragma once

#include "Base.h"

/* 뼈의 정보를 표현하기위한 타입 세가지 제공한다. */
/* aiNode, aiBone, aiAnimNode */

BEGIN(Engine)

class CBone final : public CBase
{
private:
	CBone();
	virtual ~CBone() = default;

public:
	void Set_TransformationMatrix(_fmatrix TransformationMatrix) {
		XMStoreFloat4x4(&m_TransformationMatrix, TransformationMatrix);
	}

public:
	const _float4x4* Get_CombinedTransformMatrix() const {
		return &m_CombinedTransformationMatrix;
	}

public:
	HRESULT Initialize(const aiNode* pAINode, _int iParentIndex);
	void Invalidate_CombinedTransformationMatrix(const vector<CBone*>& Bones, _fmatrix TransformMatrix);

	_bool Compare_Name(const _char* pBoneName) {
		return !strcmp(m_szName, pBoneName);
	}

public:
	HRESULT Save_Data_Bone(ofstream& fout);

private:
	_char			m_szName[MAX_PATH] = { "" };

	// 이 뼈 만의 상태행렬
	_float4x4		m_TransformationMatrix;

	// 최종 상태행렬
	_float4x4		m_CombinedTransformationMatrix;

	_int			m_iParentBoneIndex = { -1 };

public:
	static CBone* Create(const aiNode* pAINode, _int  iParentIndex);
	CBone* Clone();
	virtual void Free() override;
};

END
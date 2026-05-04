#pragma once

#include "Component.h"
#include "Animation.h"

#define MAX_BONES 512

BEGIN(Engine)

class ENGINE_DLL CModel final : public CComponent
{
public:
	enum TYPE { TYPE_NONANIM, TYPE_ANIM, TYPE_END };

private:
	CModel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CModel(const CModel& rhs);
	virtual ~CModel() = default;

public:
	_uint Get_NumMeshes() const {
		return m_iNumMeshes;
	}
	_uint Get_AnimIndex() {
		return m_iCurrentAnimIndex;
	}

	class CBone* Get_BonePtr(const _char* pBoneName) const;

	_bool isFinished() {
		return m_Animations[m_iCurrentAnimIndex]->isFinished();
	}

	_bool isSelectFinished(_uint iCurrentAnimIndex) {
		return m_Animations[iCurrentAnimIndex]->isFinished();
	}

	void isStarted() {
		return m_Animations[m_iCurrentAnimIndex]->isStarted();
	}

	_float Get_Duration() {
		return m_Animations[m_iCurrentAnimIndex]->Get_Duration();
	}

	_float Get_TrackPosition() {
		return m_Animations[m_iCurrentAnimIndex]->Get_TrackPosition();
	}

public:
	void Set_TickPerSecondWeight(_uint iAnimIndex, _float fTickPerSecondWeight) {
		m_Animations[iAnimIndex]->Set_TickPerSecondWeight(fTickPerSecondWeight);
	}

	void Set_Animation(_uint iAnimIndex, _bool isLoop) {
		m_iCurrentAnimIndex = iAnimIndex;
		m_isLoop = isLoop;
		//if (m_iCurrentAnimIndex == iAnimIndex)
		//{
		//	m_iBeforeAnimIndex = m_iCurrentAnimIndex;
		//	m_iCurrentAnimIndex = 0;
		//}
		//else
		//{
		//	m_iBeforeAnimIndex = m_iCurrentAnimIndex;
		//	m_iCurrentAnimIndex = iAnimIndex;
		//}

		//m_isLoop = isLoop;
		//m_bSwitch = true;
		//m_fRatio = 0.f;
	}

	void LinearSet_Animation(_uint iAnimIndex, _bool isLoop) {
		if (m_iCurrentAnimIndex == iAnimIndex)
		{
			return;
			//m_iBeforeAnimIndex = m_iCurrentAnimIndex;
			//m_iCurrentAnimIndex = 0;
		}
		else
		{
			m_iBeforeAnimIndex = m_iCurrentAnimIndex;
			m_iCurrentAnimIndex = iAnimIndex;
		}

		m_isLoop = isLoop;
		m_bSwitch = true;
		m_fRatio = 0.f;
	}

public:
	_uint Get_NumAnimation() {
		return m_iNumAnimations;
	}

	_uint Get_BeforeAnimation() {
		return m_iBeforeAnimIndex;
	}

public:
	virtual HRESULT Initialize_Prototype(TYPE eType, const string& strModelFilePath, _fmatrix TransformMatrix, _bool bBinaryCheck = false);
	virtual HRESULT Initialize(void* pArg) override;

public:
	HRESULT Bind_BoneMatrices(class CShader* pShader, const _char* pConstantName, _uint iMeshIndex);
	HRESULT Bind_ShaderResource(class CShader* pShader, const _char* pConstantName, _uint iMeshIndex, aiTextureType eTextureType);
	HRESULT Play_Animation(_float fTimeDelta);
	HRESULT Linear_Animation(_float fTimeDelta);
	HRESULT Render(_uint iMeshIndex);

public:
	_bool Check_Picking(class CTransform* pTransform);

	HRESULT Save_NonAniModel();
	HRESULT Save_AniModel();

	HRESULT Load_NonAniModel(ifstream& fin);
	HRESULT Load_AniModel(ifstream& fin);

private:
	TYPE						m_eModelType = { TYPE_END };
	const aiScene*				m_pAIScene = { nullptr };
	Assimp::Importer			m_Importer;

private:
	_uint						m_iNumMeshes = { 0 };
	vector<class CMesh*>		m_Meshes;

	_uint						m_iNumMaterials = { 0 };
	vector<MESH_MATERIAL>		m_Materials;

	_float4x4					m_TransformMatrix;

	vector<class CBone*>		m_Bones;

	_uint						m_iNumAnimations = { 0 };
	_uint						m_iCurrentAnimIndex = { 0 };
	_uint						m_iBeforeAnimIndex = { 0 }; // 이전 애니메이션 인덱스

	_bool						m_isLoop = { false };
	vector<class CAnimation*>	m_Animations;

	_float4x4					m_MeshBoneMatrices[MAX_BONES];

private:
	// 바이너리화 변수
	string m_strModelFilePath = { "" };

	_bool m_bSwitch = { false };
	_float m_fRatio = { 0.f };
	_float m_fLinearTime = { 0.2f };

private:
	HRESULT Ready_Meshes();
	HRESULT Ready_Materials(const _char* pModelFilePath);
	HRESULT Ready_Bones(aiNode* pAINode, _int iParentIndex = -1);
	HRESULT Ready_Animations();

public:
	static CModel* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, TYPE eType, const string& strModelFilePath, _fmatrix TransformMatrix, _bool bBinaryCheck = false);
	virtual CComponent* Clone(void* pArg) override;
	virtual void Free() override;
};

END
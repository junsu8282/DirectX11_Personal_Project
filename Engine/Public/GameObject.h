#pragma once

#include "Transform.h"

BEGIN(Engine)

class ENGINE_DLL CGameObject abstract : public CBase
{
public:
	enum SKILL { SK_ASPD, SK_RECOVERHP, SK_SIDEARROW, SK_REFLECT, SK_FORWARD, SK_BACKWARD, SK_MULTI, SK_PENETRATE, SK_DIGONAL, SK_SHIELD, SK_ORBIT, SK_RICOCHET, SK_END };

public:
	typedef struct tagGameObject_Desc : public CTransform::TRANSFORM_DESC
	{		
	}GAMEOBJECT_DESC;

protected:
	CGameObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CGameObject(const CGameObject& rhs);
	virtual ~CGameObject() = default;

public:
	class CComponent* Get_Component(const wstring& strComTag);

	void Set_Dead() { m_isDead = true; }
	_bool Get_Dead() { return m_isDead; }
	void Set_WallCollison(_float fLeft, _float fRight, _float fUp, _float fDown) {
		m_fLeft = fLeft;
		m_fRight = fRight;
		m_fUp = fUp;
		m_fDown = fDown;
	}

	void Set_IsSkillAct(SKILL eSkill, _bool isAct = true) {
		m_isSkillAct[eSkill] = isAct;
	}

	_bool Get_IsSkillAct(SKILL eSkill) {
		return m_isSkillAct[eSkill];
	}

public:
	virtual HRESULT Initialize_Prototype();
	virtual HRESULT Initialize(void* pArg);
	virtual _bool Tick(_float fTimeDelta);
	virtual void Late_Tick(_float fTimeDelta);
	virtual HRESULT Render();
	virtual HRESULT Render_LightDepth() { return S_OK; }

protected:
	ID3D11Device*						m_pDevice = { nullptr };
	ID3D11DeviceContext*				m_pContext = { nullptr };

	class CGameInstance*				m_pGameInstance = { nullptr };
	CTransform*							m_pTransformCom = { nullptr };

	_bool								m_isCloned = { false };
	_bool								m_isDead = { false };
	_bool								m_isSkillAct[SK_END] = { false };

	_float								m_fLeft = { 0.f }, m_fRight = { 0.f }, m_fUp = { 0.f }, m_fDown = { 0.f };

protected:
	map<const wstring, class CComponent*>		m_Components;

protected:
	HRESULT Add_Component(_uint iLevelIndex, const wstring& strPrototypeTag, const wstring& strComponentTag, class CComponent** ppOut, void* pArg = nullptr);

public:
	virtual CGameObject* Clone(void* pArg) = 0;
	virtual void Free() override;
};

END
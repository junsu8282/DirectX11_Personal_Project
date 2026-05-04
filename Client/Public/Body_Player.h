#pragma once

#include "Client_Defines.h"
#include "PartObject.h"

BEGIN(Engine)
class CModel;
class CShader;
END

BEGIN(Client)

class CBody_Player final : public CPartObject
{
public:
	typedef struct tagBodyDesc : public CPartObject::PARTOBJECT_DESC
	{
		const _ubyte* pState;
		const _uint* pPass;
	}BODY_DESC;

private:
	CBody_Player(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CBody_Player(const CBody_Player& rhs);
	virtual ~CBody_Player() = default;

public:
	_bool Get_IsFinished() {
		return m_pModelCom->isFinished();
	}
	_bool Get_IsShoot() {
		return m_isShoot;
	}

public:
	void Set_IsShoot() {
		m_isShoot = !m_isShoot;
	}

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_LightDepth() override;

private:
	CModel*			m_pModelCom = { nullptr };
	CShader*		m_pShaderCom = { nullptr };
	const _ubyte*	m_pState = {};
	const _uint*	m_pPass = {};

private:
	_bool						m_isShoot = { false };
	_bool						m_isAttack = { false };
	_bool						m_isMulti = { false };
	_bool						m_isGameOver = { false };
	_uint						m_iDeath = { false };


private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CBody_Player* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
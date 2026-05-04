#pragma once

#include "Client_Defines.h"
#include "LandObject.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CFreezing final : public CLandObject
{
public:
	typedef struct tagFreezing_Desc : public CLandObject::LANDOBJECT_DESC {
		_float	fScale = { 1.f };
		_vector vPosition = {};
	}FREEZING_DESC;

private:
	CFreezing(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CFreezing(const CFreezing& rhs);
	virtual ~CFreezing() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CCollider* m_pColliderCom = { nullptr };

private:
	_float		m_fLifeTime = { 0.f };
	_vector		m_vColor = { 0.f };
	_float		m_fAlpha = { 0.f };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CFreezing* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
#pragma once

#include "Client_Defines.h"
#include "BlendObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
class CCollider;
END

BEGIN(Client)

class CArea final : public CBlendObject
{
public:
	typedef struct tagArea_Desc : public CGameObject::GAMEOBJECT_DESC {
		_vector vPosition = {};
		_bool isType = { false };
	}AREA_DESC;

private:
	CArea(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CArea(const CArea& rhs);
	virtual ~CArea() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CShader* m_pShaderCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	CCollider* m_pColliderCom = { nullptr };

private:
	_float		m_fLifeTime = { 0.f };
	_float		m_fAlpha = { 0.f };
	_vector		m_vColor = { 0.f };
	_float		m_fHitTime = { 0.f };

	_bool		m_isCollision = { false };
	_bool		m_isType = { false };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CArea* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
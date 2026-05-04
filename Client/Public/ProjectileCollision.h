#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CProjectileCollision final : public CGameObject
{
public:
	typedef struct tagProjectileCollision_Desc : public CGameObject::GAMEOBJECT_DESC {
		_vector vPosition = {};
		_vector vColor = {};
	}PROJECTILECOLLISION_DESC;

private:
	CProjectileCollision(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CProjectileCollision(const CProjectileCollision& rhs);
	virtual ~CProjectileCollision() = default;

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

private:
	_float		m_fFrame = { 0.f };
	_float		m_fScale = { 0.f };
	_float		m_fSpeed = { 0.f };
	_float		m_fTimeDelta = { 0.f };

	_vector		m_vColor = { 0.f };
	_vector		m_vPosition = {};

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

	void SetUp_BillBoard();

public:
	static CProjectileCollision* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
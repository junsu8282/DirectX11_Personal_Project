#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CTarget final : public CGameObject
{
public:
	//typedef struct tagArrow_Desc : public CGameObject::GAMEOBJECT_DESC
	//{
	//	_vector vPosition = {};
	//}ARROW_DESC;

private:
	CTarget(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CTarget(const CTarget& rhs);
	virtual ~CTarget() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

private:
	CModel*			m_pModelCom = { nullptr };
	CShader*		m_pShaderCom = { nullptr };
	//CShader*		m_pTextureShaderCom = { nullptr };
	//CTexture*		m_pTextureCom = { nullptr };
	//CVIBuffer_Rect* m_pVIBufferCom = { nullptr };

public:
	static CTarget* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
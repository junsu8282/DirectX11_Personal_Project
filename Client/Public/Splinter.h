#pragma once

#include "Client_Defines.h"
#include "LandObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
class CCollider;
END

BEGIN(Client)

class CSplinter final : public CLandObject
{
public:
	typedef struct tagSplinter_Desc : public CLandObject::LANDOBJECT_DESC {
		_matrix WorldMatrix;
	}SPLINTER_DESC;

private:
	CSplinter(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CSplinter(const CSplinter& rhs);
	virtual ~CSplinter() = default;

public:
	void Set_Pos(_vector vPosition) {
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPosition);
	}

	const _matrix Get_WorldMatrix() {
		return m_pTransformCom->Get_WorldMatrix();
	}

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
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CSplinter* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
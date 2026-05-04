#pragma once

#include "Client_Defines.h"
#include "LandObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CGear final : public CLandObject
{
public:
	typedef struct tagGear_Desc : public CLandObject::LANDOBJECT_DESC {
		_matrix WorldMatrix;
		_uint iTextureIndex;
	}GEAR_DESC;

private:
	CGear(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CGear(const CGear& rhs);
	virtual ~CGear() = default;

public:
	void Set_Pos(_vector vPosition) {
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPosition);
	}

	const _matrix Get_WorldMatrix() {
		return m_pTransformCom->Get_WorldMatrix();
	}

	_uint Get_TextureIndex() {
		return m_iTextureIndex;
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

	_uint		m_iTextureIndex = { 0 };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CGear* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
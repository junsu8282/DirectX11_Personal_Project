#pragma once

#include "Client_Defines.h"
#include "LandObject.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CBox final : public CLandObject
{
public:
	typedef struct tagBox_Desc : public CLandObject::LANDOBJECT_DESC {
		_matrix WorldMatrix;
		wstring strComponentTag = {};
		_float2 fSize = {};
	}BOX_DESC;

private:
	CBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CBox(const CBox& rhs);
	virtual ~CBox() = default;

public:
	_float2 Get_Size() {
		return m_fSize;
	}

public:
	void Set_Pos(_vector vPosition) {
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPosition);
	}

	const _matrix Get_WorldMatrix() {
		return m_pTransformCom->Get_WorldMatrix();
	}

	wstring Get_StrComponentTag() {
		return m_strComponentTag;
	}

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CCollider* m_pColliderCom = { nullptr };
	CCollider* m_pColliderBarrelCom = { nullptr };

	wstring		m_strComponentTag = { L"" };

	_float2		m_fSize = {};

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CBox* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
#pragma once

#include "Client_Defines.h"
#include "LandObject.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CObject final : public CLandObject
{
public:
	typedef struct tagObject_Desc : public CLandObject::LANDOBJECT_DESC {
		_matrix WorldMatrix;
		wstring strComponentTag = {};
		_uint	iGrassCnt = { 0 };
	}OBJECT_DESC;

private:
	CObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CObject(const CObject& rhs);
	virtual ~CObject() = default;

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
	CCollider*	m_pColliderCom = { nullptr };

	wstring		m_strComponentTag = { L"" };
	_uint		m_iGrassCnt = { 0 };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CObject* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
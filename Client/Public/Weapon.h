#pragma once

#include "Client_Defines.h"
#include "PartObject.h"

BEGIN(Engine)
class CBone;
class CModel;
class CShader;
END

BEGIN(Client)

class CWeapon final : public CPartObject
{
public:
	typedef struct tagWeaponDesc: public CPartObject::PARTOBJECT_DESC
	{
		CBone* pSocket = { nullptr };
		const _ubyte* pState;
		//_float	fLeft = { 0.f }, fRight = { 0.f }, fUp = { 0.f }, fDown = { 0.f };
		_float* fLeft = {  };
		_float* fRight = {  };
		_float* fUp = {  };
		_float* fDown = {  };
	}WEAPON_DESC;

private:
	CWeapon(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CWeapon(const CWeapon& rhs);
	virtual ~CWeapon() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_LightDepth() override;

public:
	void Shot_Arrow();

private:
	CModel* m_pModelCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };
	CBone* m_pSocket = { nullptr };
	const _ubyte* m_pState;

	_float fCoolTime = { 0.f };

	_float* m_pLeft = {  };
	_float* m_pRight = {  };
	_float* m_pUp = {  };
	_float* m_pDown = {  };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CWeapon* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
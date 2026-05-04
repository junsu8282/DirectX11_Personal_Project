#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CModel;
class CShader;
END

BEGIN(Client)

class CTerrainMesh final : public CGameObject
{
public:
	typedef struct tagMTerrain_Desc : public CGameObject::GAMEOBJECT_DESC {
		_vector vPosition = { 0.f,0.f,0.f };
	}TERRAIN_DESC;

private:
	CTerrainMesh(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CTerrainMesh(const CTerrainMesh& rhs);
	virtual ~CTerrainMesh() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CModel* m_pModelCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };

	ID3D11RasterizerState* m_pRState = { nullptr };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CTerrainMesh* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
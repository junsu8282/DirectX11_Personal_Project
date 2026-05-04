#include "LandObject.h"

CLandObject::CLandObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CLandObject::CLandObject(const CLandObject& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CLandObject::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CLandObject::Initialize(void* pArg)
{
	//LANDOBJECT_DESC* pLandObjectDesc = (LANDOBJECT_DESC*)pArg;

	//m_pTerrainTransform = pLandObjectDesc->pTerrainTransform;
	//m_pTerrainVIBuffer = pLandObjectDesc->pTerrainVIBuffer;

	//Safe_AddRef(m_pTerrainTransform);
	//Safe_AddRef(m_pTerrainVIBuffer);

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	return S_OK;
}

_bool CLandObject::Tick(_float fTimeDelta)
{
	return OBJ_NOEVENT;
}

void CLandObject::Late_Tick(_float fTimeDelta)
{
}

HRESULT CLandObject::Render()
{
	return S_OK;
}

HRESULT CLandObject::SetUp_OnTerrain(_float fRevision)
{
	return S_OK;
}

void CLandObject::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pModelCom);
}

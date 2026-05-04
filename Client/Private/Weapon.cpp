#include "Weapon.h"

#include "Bone.h"
#include "Player.h"
#include "Arrow.h"

CWeapon::CWeapon(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPartObject{ pDevice, pContext }
{
}

CWeapon::CWeapon(const CWeapon& rhs)
	: CPartObject{ rhs }
{

}

HRESULT CWeapon::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CWeapon::Initialize(void* pArg)
{
	WEAPON_DESC* pWeaponDesc = (WEAPON_DESC*)pArg;

	m_pSocket = pWeaponDesc->pSocket;
	Safe_AddRef(m_pSocket);

	m_pState = pWeaponDesc->pState;

	// 벽 충돌
	m_pLeft = pWeaponDesc->fLeft;
	m_pRight = pWeaponDesc->fRight;
	m_pUp = pWeaponDesc->fUp;
	m_pDown = pWeaponDesc->fDown;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;



	return S_OK;
}

_bool CWeapon::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	XMStoreFloat4x4(&m_WorldMatrix, m_pTransformCom->Get_WorldMatrix() * XMLoadFloat4x4(m_pSocket->Get_CombinedTransformMatrix()) * XMLoadFloat4x4(m_pParentMatrix));


	//m_pColliderCom->Tick(XMLoadFloat4x4(&m_WorldMatrix));

	return OBJ_NOEVENT;
}

void CWeapon::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONLIGHT, this);
}

HRESULT CWeapon::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;



	_uint iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (size_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", (_uint)i, aiTextureType_DIFFUSE)))
			return E_FAIL;

		/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		m_pModelCom->Render((_uint)i);
	}


	return S_OK;
}

HRESULT CWeapon::Render_LightDepth()
{
	return E_NOTIMPL;
}

void CWeapon::Shot_Arrow()
{
	m_pGameInstance->StopSound(CSound::WEAPON);
	m_pGameInstance->PlaySoundW(TEXT("BulletCreate2001001.wav"), CSound::WEAPON, 1.f);

	CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Player")));
	if (nullptr == pPlayer)
		return;

	CArrow::PROJECTILE_DESC ProjectileDesc = {};

	ProjectileDesc.fSpeedPerSec = 25.f;
	ProjectileDesc.fLeft = *m_pLeft;
	ProjectileDesc.fRight = *m_pRight;
	ProjectileDesc.fUp = *m_pUp;
	ProjectileDesc.fDown = *m_pDown;
	ProjectileDesc.fAngle = XMConvertToRadians(0.f);
	// 전방 화살
	if (pPlayer->Get_IsSkillAct(SK_FORWARD))
	{
		_float4x4 WorldMatrix = m_WorldMatrix;

		memcpy(&ProjectileDesc.vPosition, &m_WorldMatrix.m[3], sizeof(_float4));
		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Arrow"), TEXT("Prototype_GameObject_Object_Projectile_Arrow"), &ProjectileDesc)))
			return;

		XMStoreFloat(&WorldMatrix.m[3][0], XMLoadFloat(&m_WorldMatrix.m[3][0]) - XMLoadFloat(&m_pParentMatrix->m[0][0]) * 0.5f);
		XMStoreFloat(&WorldMatrix.m[3][1], XMLoadFloat(&m_WorldMatrix.m[3][1]) - XMLoadFloat(&m_pParentMatrix->m[0][1]) * 0.5f);
		XMStoreFloat(&WorldMatrix.m[3][2], XMLoadFloat(&m_WorldMatrix.m[3][2]) - XMLoadFloat(&m_pParentMatrix->m[0][2]) * 0.5f);
		memcpy(&ProjectileDesc.vPosition, &WorldMatrix.m[3], sizeof(_float4));
		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Arrow"), TEXT("Prototype_GameObject_Object_Projectile_Arrow"), &ProjectileDesc)))
			return;
	}
	else
	{
		memcpy(&ProjectileDesc.vPosition, &m_WorldMatrix.m[3], sizeof(_float4));
		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Arrow"), TEXT("Prototype_GameObject_Object_Projectile_Arrow"), &ProjectileDesc)))
			return;
	}

	// 좌우 화살
	if (true == pPlayer->Get_IsSkillAct(SK_SIDEARROW))
	{
		ProjectileDesc.fAngle = XMConvertToRadians(-90.f);
		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Arrow"), TEXT("Prototype_GameObject_Object_Projectile_Arrow"), &ProjectileDesc)))
			return;

		ProjectileDesc.fAngle = XMConvertToRadians(90.f);
		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Arrow"), TEXT("Prototype_GameObject_Object_Projectile_Arrow"), &ProjectileDesc)))
			return;
	}

	// 후방 화살
	if (true == pPlayer->Get_IsSkillAct(SK_BACKWARD))
	{
		ProjectileDesc.fAngle = XMConvertToRadians(-180.f);
		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Arrow"), TEXT("Prototype_GameObject_Object_Projectile_Arrow"), &ProjectileDesc)))
			return;
	}

	// 사선 화살
	if (true == pPlayer->Get_IsSkillAct(SK_DIGONAL))
	{
		ProjectileDesc.fAngle = XMConvertToRadians(-30.f);
		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Arrow"), TEXT("Prototype_GameObject_Object_Projectile_Arrow"), &ProjectileDesc)))
			return;

		ProjectileDesc.fAngle = XMConvertToRadians(30.f);
		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Arrow"), TEXT("Prototype_GameObject_Object_Projectile_Arrow"), &ProjectileDesc)))
			return;
	}

}

HRESULT CWeapon::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxModel"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Model_Weapon_Bow"),
		TEXT("Com_Model"), (CComponent**)&m_pModelCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CWeapon::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_WorldMatrix", &m_WorldMatrix)))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_VIEW))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_PROJ))))
		return E_FAIL;

	return S_OK;
}

CWeapon* CWeapon::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CWeapon* pInstance = new CWeapon(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CWeapon"));

		Safe_Release(pInstance);
	}

	return pInstance;

}

CGameObject* CWeapon::Clone(void* pArg)
{
	CWeapon* pInstance = new CWeapon(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Created : CWeapon"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CWeapon::Free()
{
	__super::Free();

	Safe_Release(m_pSocket);
	Safe_Release(m_pShaderCom);
	Safe_Release(m_pModelCom);
}

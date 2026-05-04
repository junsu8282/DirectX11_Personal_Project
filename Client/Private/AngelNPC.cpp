#include "AngelNPC.h"
#include "Player.h"

CAngelNPC::CAngelNPC(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CAngelNPC::CAngelNPC(const CAngelNPC& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CAngelNPC::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CAngelNPC::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	//if (nullptr != pArg)
	//{
	//	BULLET_DESC* pBulletDesc = (BULLET_DESC*)pArg;

	//	//pBulletDesc->fSpeedPerSec = 16.f;
	//	pBulletDesc->fRotationPerSec = XMConvertToRadians(90.0f);
	//	m_vPosition = pBulletDesc->vPosition;
	//	m_vLook = pBulletDesc->vLook;
	//	m_fAngle = pBulletDesc->fAngle;
	//}

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_fScaledX = 4.5f;
	m_fScaledY = 15.5f;

	//Look_At();
	m_pTransformCom->Set_Scaled(m_fScaledX, m_fScaledY, 4.5f);
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, _float4(9.f, 5.f, 19.f, 1.f));

	return S_OK;
}

_bool CAngelNPC::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	_float4 vPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

	if (1.f < vPos.y)
	{
		vPos.y -= 0.2f;
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
	}
	else
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, _float4(9.f, 1.f, 19.f, 1.f));

	if (false == m_isIncrease)
	{
		if (4.3f < m_fScaledY)
		{
			m_fScaledY -= 0.3f;
		}
		else
			m_isIncrease = true;
	}

	if(true == m_isIncrease)
		if (m_fScaledY < 4.5f)
			m_fScaledY += fTimeDelta;

	m_pTransformCom->Set_Scaled(m_fScaledX, m_fScaledY, 4.5f);

	m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());

	return OBJ_NOEVENT;
}

void CAngelNPC::Late_Tick(_float fTimeDelta)
{
	SetUp_BillBoard();

	CCollider* pCollider = dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Player"), TEXT("Com_Collider")));
	if (nullptr == pCollider)
		return;

	if (m_pColliderCom->Intersect(pCollider))
	{
		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE5, TEXT("Layer_BackGround"), TEXT("Prototype_GameObject_SkillBg"))))
			return;

		Set_Dead();

		CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Player")));
		if (nullptr == pPlayer)
			return;

		pPlayer->Set_NonKeyInput(true);
	}

	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONLIGHT, this);
}

HRESULT CAngelNPC::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(0)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

#ifdef _DEBUG
	m_pColliderCom->Render();
#endif

	return S_OK;
}

HRESULT CAngelNPC::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture_Diffuse */
	if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_AngelNPC"),
		TEXT("Com_Texture_Diffuse"), (CComponent**)&m_pTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	/* Com_Collider */
	CBounding_Sphere::BOUNDING_SPHERE_DESC		ColliderDesc{};

	/* 로컬상의 정보를 셋팅한다. */
	ColliderDesc.fRadius = 0.4f;

	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Collider_Sphere"),
		TEXT("Com_Collider"), (CComponent**)&m_pColliderCom, &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CAngelNPC::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_VIEW))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_PROJ))))
		return E_FAIL;

	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0);

	return S_OK;
}

void CAngelNPC::Look_At()
{
	_matrix		ViewMatrix;

	m_pCameraTransformCom = dynamic_cast<const CTransform*>(m_pGameInstance->Get_Component(LEVEL_STAGE5, TEXT("Layer_Camera"), g_strTransformTag));

	ViewMatrix = m_pCameraTransformCom->Get_WorldMatrix();


	m_pTransformCom->Set_State(CTransform::STATE_RIGHT, ViewMatrix.r[CTransform::STATE_RIGHT]);
	m_pTransformCom->Set_State(CTransform::STATE_UP, ViewMatrix.r[CTransform::STATE_UP]);
	//m_pTransformCom->Set_State(CTransform::STATE_LOOK, ViewMatrix.r[CTransform::STATE_LOOK]);
}

void CAngelNPC::SetUp_BillBoard()
{
	_matrix		ViewMatrix;

	m_pCameraTransformCom = dynamic_cast<const CTransform*>(m_pGameInstance->Get_Component(LEVEL_STAGE5, TEXT("Layer_Camera"), g_strTransformTag));

	ViewMatrix = m_pCameraTransformCom->Get_WorldMatrix();
	_float3	vScaled = m_pTransformCom->Get_Scaled();

	m_pTransformCom->Set_State(CTransform::STATE_RIGHT, ViewMatrix.r[CTransform::STATE_RIGHT] * vScaled.x);
	m_pTransformCom->Set_State(CTransform::STATE_UP, ViewMatrix.r[CTransform::STATE_UP] * vScaled.y);
}

CAngelNPC* CAngelNPC::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CAngelNPC* pInstance = new CAngelNPC(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CAngelNPC"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CAngelNPC::Clone(void* pArg)
{
	CAngelNPC* pInstance = new CAngelNPC(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CAngelNPC"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CAngelNPC::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pColliderCom);
}

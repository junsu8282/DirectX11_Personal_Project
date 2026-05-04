#include "GameOverBg.h"
#include "GameOverButton.h"
#include "Player.h"

CGameOverBg::CGameOverBg(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CGameOverBg::CGameOverBg(const CGameOverBg& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CGameOverBg::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CGameOverBg::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(&pArg)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_fSizeX = 360;
	m_fSizeY = 852;
	m_fX = 360 * 0.5f;
	m_fY = 852 * 0.5f;

	m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
		m_fX - 360 * 0.5f,
		-m_fY + 852 * 0.5f,
		0.f,
		1.f
	));

	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());

	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(g_iWinSizeX, g_iWinSizeY, 0.f, 1.f));

	if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_ZButton"), TEXT("Prototype_GameObject_GameOverButton"))))
		return E_FAIL;

	return S_OK;
}

_bool CGameOverBg::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	CGameOverButton* pGameOverButton = dynamic_cast<CGameOverButton*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_ZButton")));

	if (true == pGameOverButton->Get_Dead())
	{
		Set_Dead();

		CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Player")));
		if (nullptr == pPlayer)
			return OBJ_NOEVENT;

		pPlayer->Set_NonKeyInput(false);
		pPlayer->Set_MaxHp();
	}

	return OBJ_NOEVENT;
}

void CGameOverBg::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);
}

HRESULT CGameOverBg::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(10)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

HRESULT CGameOverBg::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_GameOverBg"),
		TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CGameOverBg::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	//if (FAILED(m_pShaderCom->Bind_Matrix("g_WorldMatrix", &m_WorldMatrix)))
	//	return E_FAIL;
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_ViewMatrix)))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_ProjMatrix)))
		return E_FAIL;

	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0);

	return S_OK;
}

CGameOverBg* CGameOverBg::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CGameOverBg* pInstance = new CGameOverBg(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CGameOverBg"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CGameOverBg::Clone(void* pArg)
{
	CGameOverBg* pInstance = new CGameOverBg(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CGameOverBg"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CGameOverBg::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}

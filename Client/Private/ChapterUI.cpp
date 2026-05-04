#include "ChapterUI.h"

CChapterUI::CChapterUI(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CChapterUI::CChapterUI(const CChapterUI& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CChapterUI::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CChapterUI::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_fSizeX = 503.f;
	m_fSizeY = 455.f;
	m_fX = 0.f;
	m_fY = -80.f;

	m_fBottomSizeX = 360.f;
	m_fBottomSizeY = 67.f;
	//m_pTransformCom->Set_Scaled(m_fSizeX * 0.5f, m_fSizeY * 0.5f, 1.f);
	//m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
	//	m_fX - 503 * 0.5f,
	//	-m_fY + 455 * 0.5f,
	//	0.f,
	//	1.f
	//));

	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());

	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(g_iWinSizeX, g_iWinSizeY, 0.f, 1.f));

	return S_OK;
}

_bool CChapterUI::Tick(_float fTimeDelta)
{
	return OBJ_NOEVENT;
}

void CChapterUI::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);
}

HRESULT CChapterUI::Render()
{
	m_pTextureCom = m_pChapterTextureCom;
	Render_Again(m_fSizeX, m_fSizeY, m_fX, m_fY);

	m_pTextureCom = m_pBottomTextureCom;
	Render_Again(m_fBottomSizeX * 2.f, m_fBottomSizeY * 2.f, 0.f, g_iWinSizeY - 67.f);

	return S_OK;
}

HRESULT CChapterUI::Render_Again(_float fSizeX, _float fSizeY, _float fPosX, _float fPosY)
{
	m_pTransformCom->Set_Scaled(fSizeX * 0.5f, fSizeY * 0.5f, 1.f);
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
		fPosX,
		-fPosY * 0.5f,
		0.f,
		1.f
	));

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

HRESULT CChapterUI::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_LOBBY, TEXT("Prototype_Component_Texture_ChapterUI"),
		TEXT("Com_Texture1"), (CComponent**)&m_pChapterTextureCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_LOBBY, TEXT("Prototype_Component_Texture_BottomUI"),
		TEXT("Com_Texture2"), (CComponent**)&m_pBottomTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CChapterUI::Bind_ShaderResources()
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

CChapterUI* CChapterUI::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CChapterUI* pInstance = new CChapterUI(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CChapterUI"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CChapterUI::Clone(void* pArg)
{
	CChapterUI* pInstance = new CChapterUI(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CChapterUI"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CChapterUI::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
#ifdef _DEBUG
	Safe_Release(m_pChapterTextureCom);
	Safe_Release(m_pBottomTextureCom);
#endif
	Safe_Release(m_pVIBufferCom);
}

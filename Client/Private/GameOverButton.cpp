#include "GameOverButton.h"

CGameOverButton::CGameOverButton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CGameOverButton::CGameOverButton(const CGameOverButton& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CGameOverButton::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CGameOverButton::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_fSizeX = 100 * 1.2f;
	m_fSizeY = 48 * 1.2f;
	m_fX = m_fSizeX * 0.5f;
	m_fY = m_fSizeY * 0.5f + 80.f;

	m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
		m_fX - m_fSizeX * 0.5f,
		-m_fY + m_fSizeY * 0.5f,
		0.f,
		1.f
	));

	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());

	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(g_iWinSizeX, g_iWinSizeY, 0.f, 1.f));

	return S_OK;
}

_bool CGameOverButton::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	POINT		ptMouse;
	GetCursorPos(&ptMouse);
	ScreenToClient(g_hWnd, &ptMouse);

	RECT		rcRect;
	SetRect(&rcRect, (_uint)(g_iWinSizeX * 0.5f - m_fSizeX * 0.5f), (_uint)(g_iWinSizeY * 0.5f - m_fSizeY * 0.5f + 80.f),
		(_uint)(g_iWinSizeX * 0.5f + m_fSizeX * 0.5f), (_uint)(g_iWinSizeY * 0.5f + m_fSizeY * 0.5f + 80.f));

	if (true == PtInRect(&rcRect, ptMouse))
	{
		if (m_pGameInstance->Get_DIMouseState(DIMKS_LBUTTON, CInput_Device::KEY_DOWN))
		{
			m_pGameInstance->PlaySoundW(TEXT("Button_Click_Big.wav"), CSound::UI, 1.f);
			m_isButton = true;

			if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_ZZAdvertisement"), TEXT("Prototype_GameObject_Advertisement"))))
			{
				MSG_BOX(TEXT("Failed to Cloned : CAdvertisement to CGameOverButton"));
				return OBJ_NOEVENT;
			}
		}
	}

	return OBJ_NOEVENT;
}

void CGameOverButton::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);
}

HRESULT CGameOverButton::Render()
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

	return S_OK;
}

HRESULT CGameOverButton::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_GameOverButton"),
		TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CGameOverButton::Bind_ShaderResources()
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

CGameOverButton* CGameOverButton::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CGameOverButton* pInstance = new CGameOverButton(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CGameOverButton"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CGameOverButton::Clone(void* pArg)
{
	CGameOverButton* pInstance = new CGameOverButton(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CGameOverButton"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CGameOverButton::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}

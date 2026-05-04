#include "Advertisement.h"
#include "Player.h"
#include "GameOverBg.h"
#include "GameOverButton.h"

CAdvertisement::CAdvertisement(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CAdvertisement::CAdvertisement(const CAdvertisement& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CAdvertisement::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CAdvertisement::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_fSizeX = 364.f;
	m_fSizeY = 300.f;
	m_fX = 0.f;
	m_fY = 0.f;

	m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
		m_fX,
		m_fY,
		0.f,
		1.f
	));

	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());

	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(g_iWinSizeX, g_iWinSizeY, 0.f, 1.f));

	return S_OK;
}

_bool CAdvertisement::Tick(_float fTimeDelta)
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

			ShellExecute(NULL, L"open", L"https://www.inflearn.com/course/%EC%A5%AC%EC%8B%A0-%EC%B4%88%EB%B3%B4%EC%9E%90-cpp", NULL, NULL, SW_SHOWNORMAL);
		}
	}

	if (m_pGameInstance->Get_DIKeyState(DIK_RETURN, CInput_Device::KEY_DOWN))
	{
		Set_Dead();

		CGameOverBg* pGameOverBg = dynamic_cast<CGameOverBg*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_ZBackGround")));
		if (nullptr == pGameOverBg)
			return OBJ_NOEVENT;

		pGameOverBg->Set_Dead();

		CGameOverButton* pGameOverButton = dynamic_cast<CGameOverButton*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_ZButton")));
		if (nullptr == pGameOverButton)
			return OBJ_NOEVENT;

		pGameOverButton->Set_Dead();

		CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Player")));
		if (nullptr == pPlayer)
		{
			MSG_BOX(TEXT("Failed to Get_Object : CPlayer to CAdvertisement"));
			return OBJ_NOEVENT;
		}

		pPlayer->Set_NonKeyInput(false);
		pPlayer->Set_IsDeath(false);
		pPlayer->Set_ResetHp(9.f * 7.5f);
	}

	return OBJ_NOEVENT;
}

void CAdvertisement::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);
}

HRESULT CAdvertisement::Render()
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

HRESULT CAdvertisement::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Advertisement"),
		TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CAdvertisement::Bind_ShaderResources()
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

CAdvertisement* CAdvertisement::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CAdvertisement* pInstance = new CAdvertisement(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CAdvertisement"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CAdvertisement::Clone(void* pArg)
{
	CAdvertisement* pInstance = new CAdvertisement(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CAdvertisement"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CAdvertisement::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}

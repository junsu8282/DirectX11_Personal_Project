#include "Button.h"
#include"Level_Loading.h"

CButton::CButton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CButton::CButton(const CButton& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CButton::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CButton::Initialize(void* pArg)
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
	m_fY = m_fSizeY * 0.5f + 200.f;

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

_bool CButton::Tick(_float fTimeDelta)
{
	POINT		ptMouse;
	GetCursorPos(&ptMouse);
	ScreenToClient(g_hWnd, &ptMouse);

	RECT		rcRect;
	SetRect(&rcRect, (_uint)(g_iWinSizeX * 0.5f - m_fSizeX * 0.5f), (_uint)(g_iWinSizeY * 0.5f - m_fSizeY * 0.5f + 200.f),
		(_uint)(g_iWinSizeX * 0.5f + m_fSizeX * 0.5f), (_uint)(g_iWinSizeY * 0.5f + m_fSizeY * 0.5f + 200.f));

	m_isFontSize = false;

	if (true == PtInRect(&rcRect, ptMouse))
	{
		if (m_pGameInstance->Get_DIMouseState(DIMKS_LBUTTON, CInput_Device::KEY_PRESSING))
		{
			m_pGameInstance->PlaySoundW(TEXT("Button_Click_Big.wav"), CSound::UI, 1.f);
			m_isButton = true;
		}
		else
		{
			m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
		}

		if (true == m_isButton)
		{
			m_isFontSize = true;

			_float3 vScaled = m_pTransformCom->Get_Scaled();
			_float fScaledRatio = m_fSizeX * 0.95f;

			if (vScaled.x > fScaledRatio)
			{
				vScaled.x *= 0.99f;
				vScaled.y *= 0.99f;
				m_pTransformCom->Set_Scaled(vScaled.x, vScaled.y, vScaled.z);

				m_isButton = false;
				m_pGameInstance->StopSound(CSound::UI);
			}
			else
				m_isNextStage = true;
		}
	}

	return OBJ_NOEVENT;
}

void CButton::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);

	//if (false == m_isButton)
	//{
	//	if (FAILED(m_pGameInstance->Open_Level(LEVEL_LOADING, CLevel_Loading::Create(m_pDevice, m_pContext, LEVEL_GAMEPLAY))))
	//		return;
	//}
}

HRESULT CButton::Render()
{
	wsprintf(m_szPlay, TEXT("플레이"));

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(0)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	if (true == m_isFontSize)
	{
		// 그림자
		m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 34.f, 544.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
		m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 35.f, 544.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
		m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 36.f, 544.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
		// 테두리
		m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 34.f, 540.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
		m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 36.f, 540.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
		m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 34.f, 542.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
		m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 36.f, 542.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
		// 글씨
		m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 35.f, 541.f), XMVectorSet(1.f, 1.f, 1.f, 1.f), 0.f);
	}
	else
	{
		// 그림자
		m_pGameInstance->Render_Font(TEXT("Font_Size20"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 37.f, 543.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
		m_pGameInstance->Render_Font(TEXT("Font_Size20"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 38.f, 543.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
		m_pGameInstance->Render_Font(TEXT("Font_Size20"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 39.f, 543.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
		// 테두리
		m_pGameInstance->Render_Font(TEXT("Font_Size20"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 37.f, 539.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
		m_pGameInstance->Render_Font(TEXT("Font_Size20"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 39.f, 539.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
		m_pGameInstance->Render_Font(TEXT("Font_Size20"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 37.f, 541.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
		m_pGameInstance->Render_Font(TEXT("Font_Size20"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 39.f, 541.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
		// 글씨
		m_pGameInstance->Render_Font(TEXT("Font_Size20"), m_szPlay, _float2(g_iWinSizeX * 0.5f - 38.f, 540.f), XMVectorSet(1.f, 1.f, 1.f, 1.f), 0.f);
	}

	return S_OK;
}

HRESULT CButton::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_LOBBY, TEXT("Prototype_Component_Texture_Button"),
		TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CButton::Bind_ShaderResources()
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

CButton* CButton::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CButton* pInstance = new CButton(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CButton"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CButton::Clone(void* pArg)
{
	CButton* pInstance = new CButton(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CButton"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CButton::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}

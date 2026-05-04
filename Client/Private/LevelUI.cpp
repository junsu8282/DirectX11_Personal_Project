#include "LevelUI.h"

CLevelUI::CLevelUI(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CLevelUI::CLevelUI(const CLevelUI& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CLevelUI::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CLevelUI::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_fSpeed = 25.f;

	m_fSizeX = 23.f;
	m_fSizeY = 42.f * 0.7f;
	m_fX = 0.f;
	m_fY = 67.f;

	m_fOriginExpSizeX = 25.f * 15.f * 0.9f;
	m_fOriginExpSizeY = m_fSizeY * 0.9f;

	m_fExpX = 0.f;
	m_fExpSizeX = 0.f;
	m_fCurExp = 0.f;

	m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
		0.f,
		-m_fY + g_iWinSizeY * 0.5f,
		0.f,
		1.f
	));

	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());

	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(g_iWinSizeX, g_iWinSizeY, 0.f, 1.f));

	m_vFirstWorldMatrix = m_pTransformCom->Get_WorldFloat4x4();

	return S_OK;
}

_bool CLevelUI::Tick(_float fTimeDelta)
{
	m_fTimeDelta = fTimeDelta;

	if (23.f * 15.f > m_fSizeX)
	{
		m_fSizeX += m_fSpeed;
		m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
	}
	else
	{
		m_isFontDescend = true;
	}

	return OBJ_NOEVENT;
}

void CLevelUI::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);
}

HRESULT CLevelUI::Render()
{
	if (LEVEL_STAGE10 == g_eLevel)
		return S_OK;

	random_device rd;
	mt19937_64 gen(rd());
	uniform_real_distribution<_float> dis1(-0.5f, 0.5f);

	_float fRand = dis1(gen);

	wsprintf(m_szLevel, TEXT("Lv.%d"), m_iLevel);

	m_pTextureCom = m_pTextureBgCom;
	if (true == m_isIncrease)
	{
		if (FAILED(Render_Again(m_fSizeX, m_fSizeY, m_fX + fRand, m_fY + fRand)))
			return E_FAIL;
	}
	else
	{
		if (FAILED(Render_Again(m_fSizeX, m_fSizeY, m_fX, m_fY)))
			return E_FAIL;
	}

	m_pTransformCom->Set_WorldMatrix(m_vFirstWorldMatrix);

	m_pTextureCom = m_pTextureExpCom;
	//if (m_pGameInstance->Get_DIKeyState(DIK_T, CInput_Device::KEY_DOWN))
	if (true == m_isLevelExp || m_pGameInstance->Get_DIKeyState(DIK_T, CInput_Device::KEY_DOWN))
	{
		m_fCurExp += m_fOriginExpSizeX * 0.1f;
		m_isIncrease = true;
		m_isLevelExp = false;
	}

	if (true == m_isIncrease)
	{
		if (m_fExpSizeX < m_fOriginExpSizeX)
		{
			if (m_fCurExp / m_fOriginExpSizeX > m_fExpSizeX / m_fOriginExpSizeX)
			{
				m_fExpSizeX = m_fExpSizeX + m_fTimeDelta * 90.f;
				m_fExpX = (m_fOriginExpSizeX - m_fExpSizeX) * 0.5f;
			}
			else
			{
				m_isIncrease = false;
				//m_fDuration = 0.f;
			}
		}
		else
		{
			m_pGameInstance->StopSound(CSound::EFFECT);
			m_pGameInstance->PlaySoundW(TEXT("LevelUp.wav"), CSound::EFFECT, 1.f);

			m_fExpSizeX = 0.f;
			m_fCurExp = 0.f;
			m_fExpX = 0.f;
			++m_iLevel;

			if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_LevelUI"), TEXT("Prototype_GameObject_LevelUp"))))
				return E_FAIL;
		}
	}

	if (true == m_isIncrease)
	{
		if (FAILED(Render_Again(m_fExpSizeX, m_fOriginExpSizeY * 0.9f, m_fX - m_fExpX + fRand, m_fY + fRand)))
			return E_FAIL;
	}
	else
	{
		if (FAILED(Render_Again(m_fExpSizeX, m_fOriginExpSizeY * 0.9f, m_fX - m_fExpX, m_fY)))
			return E_FAIL;
	}


	m_pTransformCom->Set_WorldMatrix(m_vFirstWorldMatrix);

	if (true == m_isFontDescend)
	{
		if (true == m_isIncrease)
		{
			// 그림자
			if (44.f > m_fFontY + 4.f)
			{
				m_fFontY += m_fFontSpeed;
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 30.f + fRand, m_fFontY + 4.f + fRand), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 31.f + fRand, m_fFontY + 4.f + fRand), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 32.f + fRand, m_fFontY + 4.f + fRand), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			}
			else
			{
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 30.f + fRand, m_fFontY + 4.f + fRand), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 31.f + fRand, m_fFontY + 4.f + fRand), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 32.f + fRand, m_fFontY + 4.f + fRand), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			}

			// 테두리
			if (40.f > m_fFontY)
			{
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 30.f + fRand, m_fFontY + fRand), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 32.f + fRand, m_fFontY + fRand), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			}
			else
			{
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 30.f + fRand, m_fFontY + fRand), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 32.f + fRand, m_fFontY + fRand), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			}

			// 테두리
			if (42.f > m_fFontY + 2.f)
			{
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 30.f + fRand, m_fFontY + 2.f + fRand), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 32.f + fRand, m_fFontY + 2.f + fRand), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			}
			else
			{
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 30.f + fRand, m_fFontY + 2.f + fRand), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 32.f + fRand, m_fFontY + 2.f + fRand), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			}

			// 글씨
			if (41.f > m_fFontY + 1.f)
			{
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 31.f + fRand, m_fFontY + 1.f + fRand), XMVectorSet(1.f, 1.f, 1.f, 1.f), 0.f);
			}
			else
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 31.f + fRand, m_fFontY + 1.f + fRand), XMVectorSet(1.f, 1.f, 1.f, 1.f), 0.f);
		}
		else
		{
			// 그림자
			if (44.f > m_fFontY + 4.f)
			{
				m_fFontY += m_fFontSpeed;
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 30.f, m_fFontY + 4.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 31.f, m_fFontY + 4.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 32.f, m_fFontY + 4.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			}
			else
			{
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 30.f, m_fFontY + 4.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 31.f, m_fFontY + 4.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 32.f, m_fFontY + 4.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			}

			// 테두리
			if (40.f > m_fFontY)
			{
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 30.f, m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 32.f, m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			}
			else
			{
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 30.f, m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 32.f, m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			}

			// 테두리
			if (42.f > m_fFontY + 2.f)
			{
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 30.f, m_fFontY + 2.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 32.f, m_fFontY + 2.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			}
			else
			{
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 30.f, m_fFontY + 2.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 32.f, m_fFontY + 2.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			}

			// 글씨
			if (41.f > m_fFontY + 1.f)
			{
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 31.f, m_fFontY + 1.f), XMVectorSet(1.f, 1.f, 1.f, 1.f), 0.f);
			}
			else
				m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szLevel, _float2(g_iWinSizeX * 0.5f - 31.f, m_fFontY + 1.f), XMVectorSet(1.f, 1.f, 1.f, 1.f), 0.f);
		}
	}
	
	return S_OK;
}

HRESULT CLevelUI::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_LevelUI"),
		TEXT("Com_Texture"), (CComponent**)&m_pTextureBgCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_LevelExpUI"),
		TEXT("Com_Texture1"), (CComponent**)&m_pTextureExpCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevelUI::Bind_ShaderResources()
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

	//if (FAILED(m_pShaderCom->Bind_RawValue("g_fRatio", &m_fRatio, sizeof(_float))))
	//	return E_FAIL;
	//if (FAILED(m_pShaderCom->Bind_RawValue("g_fMul", &m_fMul, sizeof(_float))))
	//	return E_FAIL;


	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0);

	return S_OK;
}

HRESULT CLevelUI::Render_Again(_float fSizeX, _float fSizeY, _float fPosX, _float fPosY)
{
	m_pTransformCom->Set_Scaled(fSizeX, fSizeY, 1.f);
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
		fPosX,
		-fPosY + g_iWinSizeY * 0.5f,
		0.f,
		1.f
	));

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(2)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

CLevelUI* CLevelUI::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CLevelUI* pInstance = new CLevelUI(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CLevelUI"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CLevelUI::Clone(void* pArg)
{
	CLevelUI* pInstance = new CLevelUI(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CLevelUI"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CLevelUI::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);

	Safe_Release(m_pTextureBgCom);
	Safe_Release(m_pTextureExpCom);

	Safe_Release(m_pVIBufferCom);
}

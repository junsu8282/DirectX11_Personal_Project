#include "AngelButton.h"
#include "AngelSkill.h"
#include "Layer.h"

CAngelButton::CAngelButton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CAngelButton::CAngelButton(const CAngelButton& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CAngelButton::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CAngelButton::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (nullptr != pArg)
	{
		ANGELBUTTON_DESC* pAngelButtonDesc = (ANGELBUTTON_DESC*)pArg;
		
		m_fTexIndex = pAngelButtonDesc->fTexIndex;
		m_fX = pAngelButtonDesc->fX;
		m_fY = pAngelButtonDesc->fY;
		m_fRectX = pAngelButtonDesc->fRectX;
		m_fRectY = pAngelButtonDesc->fRectY;
		m_fFontX = pAngelButtonDesc->fFontX;
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_fSpeed = 200.f;

	m_fModifySizeX = 0.f;
	m_fModifySizeY = 0.f;

	m_fSizeX = 273.f * 0.3f;
	m_fSizeY = 298.f * 0.3f;
	//m_fX = m_fSizeX * 0.5f;
	//m_fY = m_fSizeY * 0.5f + 145.f;

	m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
		m_fX - m_fSizeX * 0.5f,
		-m_fY + m_fSizeY * 0.5f,
		0.f,
		1.f
	));

	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());

	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(g_iWinSizeX, g_iWinSizeY, 0.f, 1.f));

	CAngelSkill::ANGELSKILL_DESC AngelSkillDesc = {};
	AngelSkillDesc.fTexIndex = m_fTexIndex;
	AngelSkillDesc.fSizeX = 121.f;
	AngelSkillDesc.fSizeY = 121.f;
	AngelSkillDesc.fX = m_fX - 11.f;
	AngelSkillDesc.fY = m_fY - 15.f;
	AngelSkillDesc.fRectX = m_fRectX;
	AngelSkillDesc.fRectY = m_fRectY;
	AngelSkillDesc.fFontX = m_fFontX;
	if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Skill"), TEXT("Prototype_GameObject_AngelSkill"), &AngelSkillDesc)))
		return E_FAIL;

	return S_OK;
}

_bool CAngelButton::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	POINT		ptMouse;
	GetCursorPos(&ptMouse);
	ScreenToClient(g_hWnd, &ptMouse);

	RECT		rcRect;
	SetRect(&rcRect, (_uint)(g_iWinSizeX * 0.5f - m_fSizeX * 0.5f + m_fRectX),
		(_uint)(g_iWinSizeY * 0.5f - m_fSizeY * 0.5f + m_fRectY),
		(_uint)(g_iWinSizeX * 0.5f + m_fSizeX * 0.5f + m_fRectX),
		(_uint)(g_iWinSizeY * 0.5f + m_fSizeY * 0.5f + m_fRectY));

	if (m_fModifySizeX < m_fSizeX)
		m_fModifySizeX += fTimeDelta * m_fSpeed;

	if (m_fModifySizeY < m_fSizeY)
	{
		m_fModifySizeY += fTimeDelta * m_fSpeed;
		m_pTransformCom->Set_Scaled(m_fModifySizeX, m_fModifySizeY, 1.f);
	}
	else if (true == PtInRect(&rcRect, ptMouse))
	{
		if (m_pGameInstance->Get_DIMouseState(DIMKS_LBUTTON, CInput_Device::KEY_PRESSING))
		{
			m_pGameInstance->PlaySoundW(TEXT("Button_Click_Small.wav"), CSound::UI, 1.f);
			m_isButton = true;
		}
		else
		{
			m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
		}

		if (true == m_isButton)
		{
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
			{
				CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Button"));
				if (nullptr == pLayer)
				{
					MSG_BOX(TEXT("Failed to Get_Layer : CLayer to CAngelButton"));
					return OBJ_NOEVENT;
				}

				size_t iNumButton = pLayer->Get_ListSize();

				for (size_t i = 0; i < iNumButton; i++)
				{
					CAngelButton* pAngelButton = dynamic_cast<CAngelButton*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Button"), (_uint)i));
					if (nullptr == pAngelButton)
					{
						MSG_BOX(TEXT("Failed to Get_Layer : CLayer to CAngelButton"));
						return OBJ_NOEVENT;
					}

					pAngelButton->Set_Dead();
				}
			}
		}
	}

	return OBJ_NOEVENT;
}

void CAngelButton::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);
}

HRESULT CAngelButton::Render()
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

HRESULT CAngelButton::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_SkillButton"),
		TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CAngelButton::Bind_ShaderResources()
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

CAngelButton* CAngelButton::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CAngelButton* pInstance = new CAngelButton(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CAngelButton"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CAngelButton::Clone(void* pArg)
{
	CAngelButton* pInstance = new CAngelButton(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CAngelButton"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CAngelButton::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}

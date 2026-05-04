#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

/* 지형을 타고 움직이는 개체들의 부모클래스 */
/* 지형의 높이를 구해서 태우는 기능. */

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
class CVIBuffer_Terrain;
END

BEGIN(Client)

class CLandObject abstract : public CGameObject
{
public:
	typedef struct LANDOBJECT_DESC : public CGameObject::GAMEOBJECT_DESC
	{
		CTransform* pTerrainTransform;
		CVIBuffer_Terrain* pTerrainVIBuffer;

		_float4 vPosition = {};
		_float fLeft = { 0.f }, fRight = { 0.f }, fUp = { 0.f }, fDown = {0.f};

		// 톱니바퀴
		_bool isDir = { false };
		_vector vLook = {};
		_uint iHitCnt = { 0 };
	}LANDOBJECT_DESC;

protected:
	CLandObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CLandObject(const CLandObject& rhs);
	virtual ~CLandObject() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_LightDepth() { return S_OK; }

protected:
	CModel*				m_pModelCom = { nullptr };
	CShader*			m_pShaderCom = { nullptr };

	CTransform*			m_pTerrainTransform = { nullptr };
	CVIBuffer_Terrain*	m_pTerrainVIBuffer = { nullptr };

	_float4				m_vPosition = {};

protected:
	HRESULT SetUp_OnTerrain(_float fRevision = 0.f);


public:
	virtual CGameObject* Clone(void* pArg) = 0;
	virtual void Free() override;
};

END
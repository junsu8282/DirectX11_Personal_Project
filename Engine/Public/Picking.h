#pragma once

#include "Base.h"

BEGIN(Engine)

class CPicking final : public CBase
{
private:
	CPicking();
	virtual ~CPicking() = default;

public:
	HRESULT Initialize(HWND hWnd, _uint iWinSizeX, _uint iWinSizeY);
	void Update();
	void Transform_PickingToLocalSpace(class CTransform* pTransform, _Out_ _float3* pRayDir, _Out_ _float3* pRayPos);
	void Transform_PickingToLocalSpace(_float4x4 WorldMaxrixInv, _Out_ _float3* pRayDir, _Out_ _float3* pRayPos);

private:
	class CGameInstance* m_pGameInstance = { nullptr };

	HWND m_hWnd;
	_float3 m_vRayDir = {};
	_float3 m_vRayPos = {};
	_uint m_iWinSizeX = { 0 };
	_uint m_iWinSizeY = { 0 };

public:
	static CPicking* Create(HWND hWnd, _uint iWinSizeX, _uint iWinSizeY);
	virtual void Free() override;
};

END


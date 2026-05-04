#pragma once

#include "Base.h"

BEGIN(Engine)

class ENGINE_DLL CRandom_Device final : public CBase
{
private:
	CRandom_Device();
	virtual ~CRandom_Device() = default;

public:
	HRESULT Initialize();

public:
	_float4 Compute_RandPosition(_float3 vCenter, _float3 vRange);

private:
	random_device				m_RandomDevice;
	mt19937_64					m_RandomNumber;

public:
	static	CRandom_Device* Create();
	virtual void Free() override;
};

END
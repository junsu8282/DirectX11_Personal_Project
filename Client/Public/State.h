#pragma once

#include "Component.h"
#include"Client_Defines.h"


/*
24.01.12 예은 작업
STATE_MAXHP: 최대 체력
STATE_HP: 체력
STATE_CP: 공격력
STATE_AILMENT: 상태 이상 (감전, 화상)
STATE_MONEY: 플레이어-돈/ 몬스터-
STATE_DEAD: 죽음

Client_Defines: #define 참고

STATE_DESC: 정의는 어디서 해주고 clone으로 들어오는가?
이 컴포넌트를 가지는 add_components()함수에서 직접 정의
player참고
=> 	class CState* m_pState_Com = { nullptr }; 생성

Initialize:
=> 체력추가에 대해 pArg가 없는 경우: STATE_DEAD, MONEY, AILMENT를 제외한 모든 것을 1로 초기화




*/

BEGIN(Engine)
class CComponent;
END


BEGIN(Client)

class CState final : public CComponent
{
public:
	enum STATE { STATE_MAXHP, STATE_HP, STATE_ATT, STATE_LEVEL, STATE_EXP, STATE_DEAD, STATE_END };

	typedef struct tagStateDesc 
	{
		_float	fMaxHp = 0.f;
	}STATE_DESC;

public:
	_float	Get_State(STATE eState) { return m_vecState[eState]; }
	void		Set_State(STATE eState, _float fValue) { m_vecState[eState] = fValue; }

private:
	CState(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CState(const CState& rhs);
	virtual ~CState() = default;

public:
	virtual HRESULT Initialize_Prototype();
	virtual HRESULT Initialize(void* pArg) override;

private:
	_float m_vecState[STATE_END] = {};

public:
	static CState* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CComponent* Clone(void* pArg) override;
	virtual void Free() override;
};

END


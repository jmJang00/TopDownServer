#pragma once
#include <JCore/JWindows.h>
#include <JCore/SLog.h>

//#define DEBUG_STATE_MACHINE

template<typename... Args>
static constexpr unsigned int MakeStateMask(Args... states)
{
	return ((1u << static_cast<unsigned int>(states)) | ...);
}

template<typename StateEnum, size_t HistorySize = 8>
class StateMachine
{
private:
    static_assert(sizeof(StateEnum) == sizeof(long), "StateEnum size must be equal to long size for Interlocked functions.");

    StateEnum _state;

#ifndef DEBUG_STATE_MACHINE
    long _cnt = -1;
    struct StateLog {
		StateEnum prev = {};
		StateEnum next = {};
		StateEnum cur = {};
    } _stateHistory[HistorySize];
#endif

public:
    // 생성자에서 초기 상태를 강제합니다.
    StateMachine(StateEnum initialState) : _state(initialState) {}
    ~StateMachine() = default;

    // 복사 및 이동 제한 (멀티스레드 컴포넌트의 안전성을 위해)
    StateMachine(const StateMachine&) = delete;
    StateMachine& operator=(const StateMachine&) = delete;

    StateEnum SetState(StateEnum state) 
	{ 
		return (StateEnum)InterlockedExchange((long*)&_state, (long)state);
	}

    StateEnum GetState() const { return _state; }

	inline unsigned int StateMask(StateEnum state)
	{
		return 1u << static_cast<unsigned int>(state);
	}

	void PrintHistory()
	{
#ifndef DEBUG_STATE_MACHINE
		wchar_t buffer[64];
		wchar_t* bufferPtr = buffer;
		size_t size = 64;
		for (int i = 0; i < HistorySize; i++)
		{
			StateLog& log = _stateHistory[(_cnt - i + HistorySize) % HistorySize];
			StringCchPrintfEx(bufferPtr, size, &bufferPtr, &size, 0, L"%d:%d <- ", 
				(long)log.next, (long)log.prev);
		}
		DLOGA(L"Content", L"State History: %s", buffer);
#endif
	}

	// CAS 기반 원자적 전이 함수 (성공 시 true, 실패 시 false)
	bool Transit(unsigned int expectedMask, StateEnum next, StateEnum& prev)
	{
		while (true)
		{
			StateEnum cur = _state;

			if ((expectedMask & StateMask(cur)) == 0)
			{
				return false; // 허용되지 않은 전이 상태인 경우 실패 리턴
			}

			prev = (StateEnum)InterlockedCompareExchange(
				(long*)&_state,
				(long)next,
				(long)cur);

			if (prev == cur)
			{
#ifndef DEBUG_STATE_MACHINE
				long cnt = InterlockedIncrement(&_cnt);
				size_t idx = cnt % HistorySize;
				_stateHistory[idx] = { prev, next, cur };
#endif
				return true;
			}
		}
	}
};

#define TRANSIT_STATE(obj, comp, out, next, ...) \
    ((obj)->comp.Transit(::MakeStateMask(__VA_ARGS__), (next), (out)))

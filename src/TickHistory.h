#pragma once

template< typename TState, typename TInput, int BUFFER_SIZE>
class TickHistory
{
	static_assert((BUFFER_SIZE& (BUFFER_SIZE - 1)) == 0, "BUFFER_SIZE must be power of two");

public:
    struct Slot
    {
        int tick;
        bool hasInput;
        TInput input;
        bool hasState;
        TState state;
    };

public:

    TickHistory()
    {
        Clear();
    }

	bool AddInput(int currentTick, int inputTick, const TInput& input)
    {
        if (inputTick < currentTick - (BUFFER_SIZE / 2 - 1))
            return false;

        if (inputTick > currentTick + BUFFER_SIZE / 2)
            return false;

        Slot& slot = _slots[Mask(inputTick)];

        ResetIfReused(slot, inputTick);

        slot.hasInput = true;

        slot.input = input;

        if (inputTick > _latestInputTick)
        {
            _latestInputTick = inputTick;
        }

        return true;
    }

	bool ConsumeInput(int tick, TInput& outInput)
    {
        Slot& slot = _slots[Mask(tick)];

        if (slot.tick != tick)
            return false;

        if (!slot.hasInput)
            return false;

        outInput = slot.input;

        // 없어도 됨 틱 체크가 있기 때문에
        // slot.hasInput = false;

        return true;
    }

	void SaveState(int tick, const TState& state)
    {
        Slot& slot = _slots[Mask(tick)];

        ResetIfReused(slot, tick);

        slot.hasState = true;

        slot.state = state;
    }

	bool GetState(int tick, TState& outState) const
    {
        const Slot& slot = _slots[Mask(tick)];

        if (slot.tick != tick)
            return false;

        if (!slot.hasState)
            return false;

        outState = slot.state;

        return true;
    }

	bool GetInput(int tick, TInput& outInput) const
	{
		const Slot& slot = _slots[Mask(tick)];

		if (slot.tick != tick)
			return false;

		if (!slot.hasInput)
			return false;

		outInput = slot.input;

		return true;
	}

	int CollectInputs(int fromTick, int toTick, int* outTicks, TInput* outInputs, int maxCount) const
    {
        int count = 0;

		for (int t = fromTick; t <= toTick; ++t)
        {
            const Slot& slot = _slots[Mask(t)];

            if (slot.tick != t)
                continue;

            if (!slot.hasInput)
                continue;

            if (count >= maxCount)
                break;

            outTicks[count] = t;

            outInputs[count] = slot.input;

            ++count;
        }

        return count;
    }

    void Clear()
    {
        for (int i = 0; i < BUFFER_SIZE; ++i)
        {
            _slots[i].tick = -1;

            _slots[i].hasInput = false;
            _slots[i].hasState = false;
        }
    }

    int GetLatestInputTick() const
    {
        return _latestInputTick;
    }

private:

    inline int Mask(int tick) const
    {
        return tick & (BUFFER_SIZE - 1);
    }

    // 다른 틱이 쓰던 칸이면 예전 입력과 상태를 지운다
    inline void ResetIfReused(Slot& slot, int tick)
    {
        if (slot.tick == tick)
            return;

        slot.tick = tick;
        slot.hasInput = false;
        slot.hasState = false;
    }

private:

    int _latestInputTick = INT_MIN;
    Slot _slots[BUFFER_SIZE];
};

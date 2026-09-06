#pragma once

#include <atomic>

namespace DebugFlag
{
	enum : unsigned int
	{
		None			= 0,
		ForceMatchFail	= 1 << 0,
	};

	inline const char* gFlagStr[] = 
	{
		"None",
		"ForceMatchFail"
	};
}

struct FDebugFlags
{
public:
	static bool IsEnabled(unsigned int flag)
	{
		return (_flags.load(std::memory_order_relaxed) & flag) != 0;
	}

	static void Enable(unsigned int flag)
	{
		_flags.fetch_or(flag, std::memory_order_relaxed);
	}

	static void Disable(unsigned int flag)
	{
		_flags.fetch_and(~flag, std::memory_order_relaxed);
	}

	static void Toggle(unsigned int flag)
	{
		_flags.fetch_xor(flag, std::memory_order_relaxed);
	}

	static unsigned int GetFlags()
	{
		return _flags.load(std::memory_order_relaxed);
	}

	static void SetFlags(unsigned int flags)
	{
		_flags.store(flags, std::memory_order_relaxed);
	}

private:
	inline static std::atomic<unsigned int> _flags = 0;
};

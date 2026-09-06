#pragma once
#include <vector>

namespace Container
{
    template <typename T>
    inline void RemoveSwap(std::vector<T>& vec, size_t index)
    {
        vec[index] = std::move(vec.back());
        vec.pop_back();
    }

	template <typename T, typename Predicate>
	bool RemoveSwapIf(std::vector<T>& vec, Predicate pred)
	{
		auto iter = std::find_if(vec.begin(), vec.end(), pred);

		if (iter == vec.end())
			return false;

		*iter = std::move(vec.back());
		vec.pop_back();
		return true;
	}
}

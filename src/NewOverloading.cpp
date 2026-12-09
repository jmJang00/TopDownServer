#include "pch.h"
#include <JCore/SLog.h>
#include "NewOverloading.h"
#include "VirutalManager.h"
#include <vcruntime_new.h>

#undef debug_new

enum class EMemoryLeakState
{
	NONE,
	NOALLOC,
	ARRAY,
	LEAK,
	ALLOC,
	FREE,
};

const char* gStateString[]
{
	"NONE",
	"NOALLOC",
	"ARRAY",
	"LEAK",
	"ALLOC",
	"FREE",
};


MemoryLeakDetector& MemoryLeakDetector::Instance()
{
	static MemoryLeakDetector* detector = Create();
	return *detector;
}

MemoryLeakDetector::MemoryLeakDetector() 
{ 

}

MemoryLeakDetector::~MemoryLeakDetector()
{
	for (int i = 0; i < _AllocInfo.size(); i++)
	{
		AddLog(_AllocInfo[i], EMemoryLeakState::LEAK);
	}
	_AllocInfo.clear();
}

void MemoryLeakDetector::AddAllocInfo(const char* file, int line, size_t size, bool array, void* ptr)
{
	CCSGuard guard(&_lock);

	AllocInfo info;
	StringCopy(info.filename, file, 128);
	info.size = (int)size;
	info.line = line;
	info.array = array;
	info.ptr = ptr;
	_AllocInfo.push_back(info);
}

bool MemoryLeakDetector::DeleteAllocInfo(bool array, void* ptr) 
{
	CCSGuard guard(&_lock);

	int i;
	for (i = 0; i < _AllocInfo.size(); i++)
	{
		if (_AllocInfo[i].ptr == ptr)
		{
			break;
		}
	}

	AllocInfo* info = nullptr;
	if (i != _AllocInfo.size())
	{
		info = &_AllocInfo[i];
	}
	else
	{
		for (i = 0; i < _AllocInfo.size(); i++)
		{
			// 어레이 짝이 맞는지를 검사
			if (_AllocInfo[i].ptr == (int*)ptr - 1)
			{
				break;
			}
		}

		if (i != _AllocInfo.size())
		{
			info = &_AllocInfo[i];
			if (info->array)
			{
				AddLog(_AllocInfo[i], EMemoryLeakState::ARRAY);
				return false;
			}
			else
			{
				info = nullptr;
			}
		}
	}

	if (info == nullptr)
	{
		//AllocInfo tmpInfo;
		//tmpInfo.ptr = ptr;
		//AddLog(tmpInfo, EMemoryLeakState::NOALLOC);
		//등록되지 않은 것은 검사하지 않는다
		return false;
	}

	_AllocInfo[i] = _AllocInfo.back();
	_AllocInfo.pop_back();
	return true;
}

void MemoryLeakDetector::AddLog(AllocInfo& info, EMemoryLeakState state)
{
	if (info.ptr)
	{
		DLOG(L"Memory", L"%S [0x%p]", gStateString[(int)state], info.ptr);
	}
	else
	{
		DLOG(L"Memory", L"%S [0x%p] [%5d] [%S] : %d", gStateString[(int)state], info.ptr, info.size, info.filename, info.line);
	}
}

void MemoryLeakDetector::StringCopy(char* dst, const char* src, int n)
{
	while (n - 1 > 0 && *src != '\0')
	{
		*dst = *src;
		dst++;
		src++;
		n--;
	}
	*dst = '\0';
}

#ifdef MEMORY_LEAK_DETECT

void* operator new(size_t size, const char* file, int line)
{
	void* p = nullptr;
	if (MemoryLeakDetector::APPLY_VIRTUAL_MANAGER)
	{
		p = VirtualManager::Instance().OverflowCheckAlloc((int)size);
	}
	else
	{ 
		p = malloc(size);
	}

	MemoryLeakDetector::Instance().AddAllocInfo(file, line, size, false, p);

	return p;
}

void* operator new[](size_t size, const char* file, int line)
{
	void* p = nullptr;
	if (MemoryLeakDetector::APPLY_VIRTUAL_MANAGER)
	{
		p = VirtualManager::Instance().OverflowCheckAlloc((int)size);
	}
	else
	{
		p = malloc(size);
	}

	MemoryLeakDetector::Instance().AddAllocInfo(file, line, size, true, p);

	return p;
}

void operator delete(void* p)
{
	MemoryLeakDetector::Instance().DeleteAllocInfo(false, p);

	if (MemoryLeakDetector::APPLY_VIRTUAL_MANAGER)
	{
		VirtualManager::Instance().OverflowCheckFree((char*)p);
	}
	else
	{
		free(p);
	}
}

void operator delete[](void* p)
{
	MemoryLeakDetector::Instance().DeleteAllocInfo(true, p);

	if (MemoryLeakDetector::APPLY_VIRTUAL_MANAGER)
	{
		VirtualManager::Instance().OverflowCheckFree((char*)p);
	}
	else
	{
		free(p);
	}
}

#endif

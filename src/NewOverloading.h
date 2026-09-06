#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <JCore/ScopedLock.h>

struct AllocInfo
{
	void* ptr;
	int size;
	char filename[128];
	int line;
	bool array;
};

//#define MEMORY_LEAK_DETECT

enum class EMemoryLeakState;

class MemoryLeakDetector
{
public:
#ifdef VIRTUAL_MANAGER
	static constexpr bool APPLY_VIRTUAL_MANAGER = true;
#else
	static constexpr bool APPLY_VIRTUAL_MANAGER = false;
#endif

private:
	MemoryLeakDetector();

	~MemoryLeakDetector();

public:
	void AddAllocInfo(const char* file, int line, size_t size, bool array, void* ptr);

	bool DeleteAllocInfo(bool array, void* ptr);

	void AddLog(AllocInfo& info, EMemoryLeakState state);

	void StringCopy(char* dst, const char* src, int n);

	static MemoryLeakDetector& Instance();

	static MemoryLeakDetector* Create()
    {
        void* memory = std::malloc(sizeof(MemoryLeakDetector));
        return new (memory) MemoryLeakDetector();
    }

private:
	CCSLock _lock;
	std::vector<AllocInfo> _AllocInfo;
};

#ifdef MEMORY_LEAK_DETECT

void* operator new(size_t size, const char* file, int line);
void* operator new[](size_t size, const char* file, int line);
void operator delete(void* p);
void operator delete[](void* p);

#define debug_new new(__FILE__, __LINE__)

#endif

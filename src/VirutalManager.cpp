#include "pch.h"
#include "VirutalManager.h"

void VirtualManager::Init()
{

}

VirtualManager& VirtualManager::Instance()
{
	static VirtualManager* manager = Create();
	return *manager;
}

int VirtualManager::FindEmpty(MemoryInfo& mi, int size)
{
	CCSGuard guard(&_lock);

	int prev = -1;
	int count = 0;
	size_t i = 0;

	if (mi.region.size() == 0)
	{
		return 0;
	}

	while (i < mi.region.size())
	{
		RegionInfo& ri = mi.region[i];
		int curr = (int)(ri.ptr - mi.ptr);

		if (prev == -1)
		{
			count = curr;
		}
		else
		{
			count = curr - prev;
		}

		prev = curr + (int)ri.size;

		if (size <= count)
		{
			return (int)i;
		}

		i++;

		if (i == mi.region.size())
		{
			if (size <= mi.ptr + PAGE_SIZE - mi.region[i - 1].ptr)
			{
				return (int)i;
			}
		}
	}

	return -1;
}

VirtualManager::Info VirtualManager::RequestAlloc(list<char*>::iterator& it, int page_cnt, RegionInfo& commit)
{
	assert(page_cnt <= 16);

	int idx = -1;
	MemoryInfo* mi = nullptr;
	while(it != _memList.end())
	{
		idx = FindEmpty(*_memMap[*it], page_cnt);
		if (idx != -1)
		{
			mi = _memMap[*it];
			break;
		}
		it++;
	}

	if (idx == -1)
	{
		commit.info = RESERVE;
		commit.ptr = nullptr;
		commit.size = 16 * PAGE_SIZE;
		return RESERVE;
	}

	commit.info = COMMIT;
	if (idx == 0)
	{
		commit.ptr = mi->ptr;
	}
	else
	{
		commit.ptr = mi->region[idx - 1].ptr + mi->region[idx - 1].size;
	}

	commit.size = page_cnt * PAGE_SIZE;
	mi->region.insert(mi->region.begin(), commit);

	return COMMIT;
}

char* VirtualManager::OverflowCheckAlloc(int size)
{
	CCSGuard guard(&_lock);

	int block_size = (size + 0xFFF) >> 12;

	RegionInfo ri;
	LPVOID commit_memory = nullptr;
	auto it = _memList.begin();

	Info result = RequestAlloc(it, block_size + 1, ri);
	if (result == RESERVE)
	{
		char* ptr = (char*)VirtualAlloc(ri.ptr, ri.size, MEM_RESERVE, PAGE_READWRITE);
		_memList.push_back(ptr);
		MemoryInfo* mi = new MemoryInfo();
		mi->it = _memList.end();
		mi->it--;
		mi->ptr = ptr;
		_memMap[ptr] = mi;
		RequestAlloc(mi->it, block_size + 1, ri);
	}

	commit_memory = (char*)VirtualAlloc(ri.ptr, ri.size, MEM_COMMIT, PAGE_READWRITE);
	if (commit_memory == nullptr)
		return nullptr;

	char* ret = (char*)commit_memory + block_size * PAGE_SIZE;
	DWORD old_protect;
	VirtualProtect(ret, PAGE_SIZE, PAGE_NOACCESS, &old_protect);
	ret -= size;

	return (char*)ret;
}

bool VirtualManager::OverflowCheckFree(char* ptr)
{
	CCSGuard guard(&_lock);

	char* p = (char*)((uintptr_t)ptr & ~0xFFFF);
	MemoryInfo* mi = _memMap[p];
	RegionInfo ri;
	auto it = _memList.begin();
	Info result = RequestFree(it, ptr, ri, *mi);
	if (result == DECOMMIT)
	{
		VirtualFree(ri.ptr, ri.size, MEM_DECOMMIT);
		return true;
	}
	else if (result == RELEASE)
	{
		VirtualFree(ri.ptr, 0, MEM_RELEASE);
		_memList.erase(mi->it);
		_memMap.erase(mi->ptr);
		delete mi;
		return true;
	}
	else
	{
		return false;
	}
}

VirtualManager* VirtualManager::Create()
{
	void* memory = std::malloc(sizeof(VirtualManager));
	return new (memory) VirtualManager();
}

VirtualManager::Info VirtualManager::RequestFree(list<char*>::iterator& it, char* ptr, RegionInfo& mc, MemoryInfo& mi)
{
	size_t i = 0;
	while (i < mi.region.size())
	{
		if (mi.region[i].ptr <= ptr && ptr < mi.region[i].ptr + mi.region[i].size)
			break;
		i++;
	}

	if (i == mi.region.size())
		return FAIL;

	RegionInfo ri = mi.region[i];
	mi.region.erase(mi.region.begin() + i);

	if (mi.region.size() == 0)
	{
		mc.info = RELEASE;
		mc.ptr = mi.ptr;
		mc.size = 0;
		return RELEASE;
	}

	mc.info = DECOMMIT;
	mc.ptr = ri.ptr;
	mc.size = PAGE_SIZE * ri.size;

	return DECOMMIT;
}

//void test()
//{
//	VirtualManager& vm = *VirtualManager::instance();
//	char* ptr1 = vm.OverflowCheckAlloc(3);
//	char* ptr2 = vm.OverflowCheckAlloc(4);
//	for (int i = 0; i < 3; i++)
//	{
//		ptr1[i] = 0;
//		ptr2[i] = 0;
//	}
//	vm.OverflowCheckFree(ptr2, 3);
//	vm.OverflowCheckFree(ptr1, 3);
//}
//
//int main()
//{
//	test();
//	return 0;
//}

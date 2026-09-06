#pragma once
#include <stdio.h>
#include <assert.h>
#include <list>
#include <vector>
#include <map>
#include <iostream>
#include <JCore/JWindows.h>

#define PAGE_SIZE 0x1000
#pragma warning (disable: 6250)

using namespace std;

class VirtualManager
{
public:
	static VirtualManager& Instance();

	char* OverflowCheckAlloc(int size);

	bool OverflowCheckFree(char* ptr);

private:
	static VirtualManager* Create();

	VirtualManager() { Init(); }
	VirtualManager(const VirtualManager& other);

	enum Info
	{
		RESERVE,
		COMMIT,
		RELEASE,
		FAIL,
		DECOMMIT,
	};

	struct RegionInfo
	{
		char* ptr;
		size_t size;
		int info;
	};

	struct MemoryInfo
	{
		char* ptr = nullptr;
		vector<RegionInfo> region;
		list<char*>::iterator it;
	};

	int FindEmpty(MemoryInfo& mi, int size);

	Info RequestAlloc(list<char*>::iterator& it, int page_cnt, RegionInfo& commit);

	Info RequestFree(list<char*>::iterator& it, char* ptr, RegionInfo& mc, MemoryInfo& mi);

	void Init();

	CCSLock _lock;
	list<char*> _memList;
	map<char*, MemoryInfo*> _memMap;
};

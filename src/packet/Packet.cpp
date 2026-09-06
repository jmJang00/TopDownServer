#include "pch.h"
#include "Packet.h"
#include <JCore/CBucketPool.h>
#include <JNet/CPacket.h>
#include <JNet/CPacketView.h>

const wchar_t* gRequestIdStr[] = 
{
    L"101",
    L"103",
    L"104",
    L"500",
    L"501",
    L"502",
    L"600",
    L"601",
    L"602",
    L"606",
    L"610",
    L"701",
    L"702",
    L"703",
    L"704",
    L"721",
    L"722",
    L"723",
    L"725",
    L"727",
    L"900",
    L"901",
    L"1000",
    L"1001",
    L"1004",
    L"1005",
    L"1006",
    L"1012",
    L"1008",
    L"1010",
    L"1101",
    L"1102",
    L"1103",
    L"1105",
    L"1106",
};

const int gRequestIdStrCnt = sizeof(gRequestIdStr) / sizeof(gRequestIdStr[0]);

CPacket& operator<<(CPacket& packet, const Vector2& obj)
{
	packet.PutData((char*)&obj, sizeof(Vector2));
	return packet;
}

CPacket& operator<<(CPacket& packet, const FBufferView<Vector2>& obj)
{
	packet << obj.size;
	packet.PutData((char*)obj.data, sizeof(Vector2) * obj.size);
	return packet;
}

CPacketView& operator>>(CPacketView& packet, Vector2& obj)
{
	packet.GetData((char*)&obj, sizeof(Vector2));
	return packet;
}

CPacketView& operator>>(CPacketView& packet, FBufferView<Vector2>& obj)
{
	packet >> obj.size;
	if (packet.GetLastError() != CPacketView::Default)
	{
		return packet;
	}

	int bytes = sizeof(Vector2) * obj.size;
	if (bytes <= packet.GetBufferSize())
	{
		obj.data = (Vector2*)packet.GetBufferPtr();
		packet.MoveReadPos(bytes);
	}
	else
	{
		packet.SetLastError(CPacketView::ErrorDeserialize);
	}

	return packet;
}
CPacket& operator<<(CPacket& packet, const ItemElem& obj)
{
	packet.PutData((char*)&obj, sizeof(ItemElem));
	return packet;
}

CPacket& operator<<(CPacket& packet, const FBufferView<ItemElem>& obj)
{
	packet << obj.size;
	packet.PutData((char*)obj.data, sizeof(ItemElem) * obj.size);
	return packet;
}

CPacketView& operator>>(CPacketView& packet, ItemElem& obj)
{
	packet.GetData((char*)&obj, sizeof(ItemElem));
	return packet;
}

CPacketView& operator>>(CPacketView& packet, FBufferView<ItemElem>& obj)
{
	packet >> obj.size;
	if (packet.GetLastError() != CPacketView::Default)
	{
		return packet;
	}

	int bytes = sizeof(ItemElem) * obj.size;
	if (bytes <= packet.GetBufferSize())
	{
		obj.data = (ItemElem*)packet.GetBufferPtr();
		packet.MoveReadPos(bytes);
	}
	else
	{
		packet.SetLastError(CPacketView::ErrorDeserialize);
	}

	return packet;
}
CPacket& operator<<(CPacket& packet, const AccountInfo& obj)
{
	packet << obj.id;
	packet << obj.nickname;
	packet << obj.level;
	return packet;
}

CPacket& operator<<(CPacket& packet, const FBufferView<AccountInfo>& obj)
{
	packet << obj.size;
	for (int i = 0; i < obj.size; i++)
	{
		packet << obj.data[i];
	}
	return packet;
}

CPacketView& operator>>(CPacketView& packet, AccountInfo& obj)
{
	packet >> obj.id;
	packet >> obj.nickname;
	packet >> obj.level;
	return packet;
}

CPacketView& operator>>(CPacketView& packet, FBufferView<AccountInfo>& obj)
{
	packet >> obj.size;
	obj.data = (AccountInfo*)packet.GetTempBuffer(sizeof(AccountInfo) * obj.size);
	if (obj.data == nullptr)
	{
		packet.SetLastError(CPacketView::ErrorDeserialize);
		return packet;
	}
	for (int i = 0; i < obj.size; i++)
	{
		packet >> obj.data[i];
	}
	return packet;
}
CPacket& operator<<(CPacket& packet, const ResultInfo& obj)
{
	packet.PutData((char*)&obj, sizeof(ResultInfo));
	return packet;
}

CPacket& operator<<(CPacket& packet, const FBufferView<ResultInfo>& obj)
{
	packet << obj.size;
	packet.PutData((char*)obj.data, sizeof(ResultInfo) * obj.size);
	return packet;
}

CPacketView& operator>>(CPacketView& packet, ResultInfo& obj)
{
	packet.GetData((char*)&obj, sizeof(ResultInfo));
	return packet;
}

CPacketView& operator>>(CPacketView& packet, FBufferView<ResultInfo>& obj)
{
	packet >> obj.size;
	if (packet.GetLastError() != CPacketView::Default)
	{
		return packet;
	}

	int bytes = sizeof(ResultInfo) * obj.size;
	if (bytes <= packet.GetBufferSize())
	{
		obj.data = (ResultInfo*)packet.GetBufferPtr();
		packet.MoveReadPos(bytes);
	}
	else
	{
		packet.SetLastError(CPacketView::ErrorDeserialize);
	}

	return packet;
}

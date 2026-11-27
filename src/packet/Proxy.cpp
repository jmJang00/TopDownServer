#include "pch.h"
#include <JNet/CPacket.h>
#include <JNet/CSession.h>
#include <JNet/CNetServer.h>
#include <JNet/CNetClient.h>
#include <JNet/FBufferView.h>
//#include <JCore/SLog.h>
#include "PacketManager.h"
#include "Proxy.h"
#include "Packet.h"

//#undef DLOGHA()
//#define DLOGHA()

bool Proxy::S_ResLoginGameServer(FSessionId sessionId, bool loginOk, const AccountInfo& account)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_LOGIN_GAME_SERVER;
	*packet << loginOk;
	*packet << account;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResLoginGameServer(FSessionId* sessionIds, size_t cnt, bool loginOk, const AccountInfo& account)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_LOGIN_GAME_SERVER;
	*packet << loginOk;
	*packet << account;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResLoginGameServer(FSessionId sessionId, const S_ResLoginGameServerArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_LOGIN_GAME_SERVER;
	*packet << args->loginOk;
	*packet << args->account;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResLoginGameServer(FSessionId* sessionIds, size_t cnt, const S_ResLoginGameServerArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_LOGIN_GAME_SERVER;
	*packet << args->loginOk;
	*packet << args->account;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResLoginChatServer(FSessionId sessionId, bool loginOk)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_LOGIN_CHAT_SERVER;
	*packet << loginOk;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResLoginChatServer(FSessionId* sessionIds, size_t cnt, bool loginOk)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_LOGIN_CHAT_SERVER;
	*packet << loginOk;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResLoginChatServer(FSessionId sessionId, const S_ResLoginChatServerArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_LOGIN_CHAT_SERVER;
	*packet << args->loginOk;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResLoginChatServer(FSessionId* sessionIds, size_t cnt, const S_ResLoginChatServerArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_LOGIN_CHAT_SERVER;
	*packet << args->loginOk;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfAccountInfo(FSessionId sessionId, const FBufferView<AccountInfo>& account)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_ACCOUNT_INFO;
	*packet << account;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfAccountInfo(FSessionId* sessionIds, size_t cnt, const FBufferView<AccountInfo>& account)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_ACCOUNT_INFO;
	*packet << account;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfAccountInfo(FSessionId sessionId, const S_NtfAccountInfoArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_ACCOUNT_INFO;
	*packet << args->account;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfAccountInfo(FSessionId* sessionIds, size_t cnt, const S_NtfAccountInfoArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_ACCOUNT_INFO;
	*packet << args->account;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfCreateMyCharacter(FSessionId sessionId, int32_t serverTick, uint32_t entityId, uint16_t health, uint16_t weaponId)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CREATE_MY_CHARACTER;
	*packet << serverTick;
	*packet << entityId;
	*packet << health;
	*packet << weaponId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfCreateMyCharacter(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t entityId, uint16_t health, uint16_t weaponId)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CREATE_MY_CHARACTER;
	*packet << serverTick;
	*packet << entityId;
	*packet << health;
	*packet << weaponId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfCreateMyCharacter(FSessionId sessionId, const S_NtfCreateMyCharacterArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CREATE_MY_CHARACTER;
	*packet << args->serverTick;
	*packet << args->entityId;
	*packet << args->health;
	*packet << args->weaponId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfCreateMyCharacter(FSessionId* sessionIds, size_t cnt, const S_NtfCreateMyCharacterArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CREATE_MY_CHARACTER;
	*packet << args->serverTick;
	*packet << args->entityId;
	*packet << args->health;
	*packet << args->weaponId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfCreateOtherCharacter(FSessionId sessionId, int32_t serverTick, uint32_t entityId, uint16_t health, uint16_t weaponId, int32_t accountId, bool isBot)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CREATE_OTHER_CHARACTER;
	*packet << serverTick;
	*packet << entityId;
	*packet << health;
	*packet << weaponId;
	*packet << accountId;
	*packet << isBot;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfCreateOtherCharacter(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t entityId, uint16_t health, uint16_t weaponId, int32_t accountId, bool isBot)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CREATE_OTHER_CHARACTER;
	*packet << serverTick;
	*packet << entityId;
	*packet << health;
	*packet << weaponId;
	*packet << accountId;
	*packet << isBot;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfCreateOtherCharacter(FSessionId sessionId, const S_NtfCreateOtherCharacterArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CREATE_OTHER_CHARACTER;
	*packet << args->serverTick;
	*packet << args->entityId;
	*packet << args->health;
	*packet << args->weaponId;
	*packet << args->accountId;
	*packet << args->isBot;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfCreateOtherCharacter(FSessionId* sessionIds, size_t cnt, const S_NtfCreateOtherCharacterArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CREATE_OTHER_CHARACTER;
	*packet << args->serverTick;
	*packet << args->entityId;
	*packet << args->health;
	*packet << args->weaponId;
	*packet << args->accountId;
	*packet << args->isBot;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_DeleteCharacter(FSessionId sessionId, int32_t serverTick, uint32_t id)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_DELETE_CHARACTER;
	*packet << serverTick;
	*packet << id;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_DeleteCharacter(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t id)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_DELETE_CHARACTER;
	*packet << serverTick;
	*packet << id;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_DeleteCharacter(FSessionId sessionId, const S_DeleteCharacterArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_DELETE_CHARACTER;
	*packet << args->serverTick;
	*packet << args->id;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_DeleteCharacter(FSessionId* sessionIds, size_t cnt, const S_DeleteCharacterArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_DELETE_CHARACTER;
	*packet << args->serverTick;
	*packet << args->id;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_MatchFound(FSessionId sessionId, bool success)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_MATCH_FOUND;
	*packet << success;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_MatchFound(FSessionId* sessionIds, size_t cnt, bool success)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_MATCH_FOUND;
	*packet << success;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_MatchFound(FSessionId sessionId, const S_MatchFoundArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_MATCH_FOUND;
	*packet << args->success;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_MatchFound(FSessionId* sessionIds, size_t cnt, const S_MatchFoundArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_MATCH_FOUND;
	*packet << args->success;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_GameStart(FSessionId sessionId, bool success, int32_t tick)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_GAME_START;
	*packet << success;
	*packet << tick;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_GameStart(FSessionId* sessionIds, size_t cnt, bool success, int32_t tick)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_GAME_START;
	*packet << success;
	*packet << tick;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_GameStart(FSessionId sessionId, const S_GameStartArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_GAME_START;
	*packet << args->success;
	*packet << args->tick;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_GameStart(FSessionId* sessionIds, size_t cnt, const S_GameStartArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_GAME_START;
	*packet << args->success;
	*packet << args->tick;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_GameEnd(FSessionId sessionId, bool win, const FBufferView<ResultInfo>& resultInfo)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_GAME_END;
	*packet << win;
	*packet << resultInfo;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_GameEnd(FSessionId* sessionIds, size_t cnt, bool win, const FBufferView<ResultInfo>& resultInfo)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_GAME_END;
	*packet << win;
	*packet << resultInfo;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_GameEnd(FSessionId sessionId, const S_GameEndArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_GAME_END;
	*packet << args->win;
	*packet << args->resultInfo;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_GameEnd(FSessionId* sessionIds, size_t cnt, const S_GameEndArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_GAME_END;
	*packet << args->win;
	*packet << args->resultInfo;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ReturnToLobby(FSessionId sessionId)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RETURN_TO_LOBBY;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ReturnToLobby(FSessionId* sessionIds, size_t cnt)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RETURN_TO_LOBBY;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ReturnToLobby(FSessionId sessionId, const S_ReturnToLobbyArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RETURN_TO_LOBBY;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ReturnToLobby(FSessionId* sessionIds, size_t cnt, const S_ReturnToLobbyArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RETURN_TO_LOBBY;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfSpectateUser(FSessionId sessionId, int32_t tick, uint32_t entityId)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_SPECTATE_USER;
	*packet << tick;
	*packet << entityId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfSpectateUser(FSessionId* sessionIds, size_t cnt, int32_t tick, uint32_t entityId)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_SPECTATE_USER;
	*packet << tick;
	*packet << entityId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfSpectateUser(FSessionId sessionId, const S_NtfSpectateUserArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_SPECTATE_USER;
	*packet << args->tick;
	*packet << args->entityId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfSpectateUser(FSessionId* sessionIds, size_t cnt, const S_NtfSpectateUserArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_SPECTATE_USER;
	*packet << args->tick;
	*packet << args->entityId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ProjectileShootStart(FSessionId sessionId, int32_t acceptTick, uint32_t id)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_PROJECTILE_SHOOT_START;
	*packet << acceptTick;
	*packet << id;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ProjectileShootStart(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint32_t id)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_PROJECTILE_SHOOT_START;
	*packet << acceptTick;
	*packet << id;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ProjectileShootStart(FSessionId sessionId, const S_ProjectileShootStartArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_PROJECTILE_SHOOT_START;
	*packet << args->acceptTick;
	*packet << args->id;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ProjectileShootStart(FSessionId* sessionIds, size_t cnt, const S_ProjectileShootStartArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_PROJECTILE_SHOOT_START;
	*packet << args->acceptTick;
	*packet << args->id;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_SpawnProjectile(FSessionId sessionId, int32_t acceptTick, uint32_t id, const Vector2& spawnPos, const Vector2& targetPos)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_SPAWN_PROJECTILE;
	*packet << acceptTick;
	*packet << id;
	*packet << spawnPos;
	*packet << targetPos;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_SpawnProjectile(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint32_t id, const Vector2& spawnPos, const Vector2& targetPos)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_SPAWN_PROJECTILE;
	*packet << acceptTick;
	*packet << id;
	*packet << spawnPos;
	*packet << targetPos;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_SpawnProjectile(FSessionId sessionId, const S_SpawnProjectileArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_SPAWN_PROJECTILE;
	*packet << args->acceptTick;
	*packet << args->id;
	*packet << args->spawnPos;
	*packet << args->targetPos;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_SpawnProjectile(FSessionId* sessionIds, size_t cnt, const S_SpawnProjectileArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_SPAWN_PROJECTILE;
	*packet << args->acceptTick;
	*packet << args->id;
	*packet << args->spawnPos;
	*packet << args->targetPos;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_DespawnProjectile(FSessionId sessionId, int32_t acceptTick, uint32_t id)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_DESPAWN_PROJECTILE;
	*packet << acceptTick;
	*packet << id;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_DespawnProjectile(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint32_t id)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_DESPAWN_PROJECTILE;
	*packet << acceptTick;
	*packet << id;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_DespawnProjectile(FSessionId sessionId, const S_DespawnProjectileArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_DESPAWN_PROJECTILE;
	*packet << args->acceptTick;
	*packet << args->id;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_DespawnProjectile(FSessionId* sessionIds, size_t cnt, const S_DespawnProjectileArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_DESPAWN_PROJECTILE;
	*packet << args->acceptTick;
	*packet << args->id;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ProjectileHit(FSessionId sessionId, int32_t acceptTick, uint16_t damage, uint32_t bulletId, uint32_t collisionId)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_PROJECTILE_HIT;
	*packet << acceptTick;
	*packet << damage;
	*packet << bulletId;
	*packet << collisionId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ProjectileHit(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint16_t damage, uint32_t bulletId, uint32_t collisionId)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_PROJECTILE_HIT;
	*packet << acceptTick;
	*packet << damage;
	*packet << bulletId;
	*packet << collisionId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ProjectileHit(FSessionId sessionId, const S_ProjectileHitArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_PROJECTILE_HIT;
	*packet << args->acceptTick;
	*packet << args->damage;
	*packet << args->bulletId;
	*packet << args->collisionId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ProjectileHit(FSessionId* sessionIds, size_t cnt, const S_ProjectileHitArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_PROJECTILE_HIT;
	*packet << args->acceptTick;
	*packet << args->damage;
	*packet << args->bulletId;
	*packet << args->collisionId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_HitscanShootStart(FSessionId sessionId, int32_t acceptTick, uint32_t entityId, const Vector2& start, const Vector2& end)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_HITSCAN_SHOOT_START;
	*packet << acceptTick;
	*packet << entityId;
	*packet << start;
	*packet << end;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_HitscanShootStart(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint32_t entityId, const Vector2& start, const Vector2& end)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_HITSCAN_SHOOT_START;
	*packet << acceptTick;
	*packet << entityId;
	*packet << start;
	*packet << end;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_HitscanShootStart(FSessionId sessionId, const S_HitscanShootStartArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_HITSCAN_SHOOT_START;
	*packet << args->acceptTick;
	*packet << args->entityId;
	*packet << args->start;
	*packet << args->end;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_HitscanShootStart(FSessionId* sessionIds, size_t cnt, const S_HitscanShootStartArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_HITSCAN_SHOOT_START;
	*packet << args->acceptTick;
	*packet << args->entityId;
	*packet << args->start;
	*packet << args->end;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfHitscanShootStart(FSessionId sessionId, int32_t accpetTick, uint32_t accountId)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_HITSCAN_SHOOT_START;
	*packet << accpetTick;
	*packet << accountId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfHitscanShootStart(FSessionId* sessionIds, size_t cnt, int32_t accpetTick, uint32_t accountId)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_HITSCAN_SHOOT_START;
	*packet << accpetTick;
	*packet << accountId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfHitscanShootStart(FSessionId sessionId, const S_NtfHitscanShootStartArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_HITSCAN_SHOOT_START;
	*packet << args->accpetTick;
	*packet << args->accountId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfHitscanShootStart(FSessionId* sessionIds, size_t cnt, const S_NtfHitscanShootStartArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_HITSCAN_SHOOT_START;
	*packet << args->accpetTick;
	*packet << args->accountId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfHitscanShootState(FSessionId sessionId, int32_t serverTick, uint32_t accountId, uint64_t bulletMaskLow, uint64_t bulletMaskHigh, int32_t baseTick)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_HITSCAN_SHOOT_STATE;
	*packet << serverTick;
	*packet << accountId;
	*packet << bulletMaskLow;
	*packet << bulletMaskHigh;
	*packet << baseTick;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfHitscanShootState(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t accountId, uint64_t bulletMaskLow, uint64_t bulletMaskHigh, int32_t baseTick)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_HITSCAN_SHOOT_STATE;
	*packet << serverTick;
	*packet << accountId;
	*packet << bulletMaskLow;
	*packet << bulletMaskHigh;
	*packet << baseTick;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfHitscanShootState(FSessionId sessionId, const S_NtfHitscanShootStateArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_HITSCAN_SHOOT_STATE;
	*packet << args->serverTick;
	*packet << args->accountId;
	*packet << args->bulletMaskLow;
	*packet << args->bulletMaskHigh;
	*packet << args->baseTick;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfHitscanShootState(FSessionId* sessionIds, size_t cnt, const S_NtfHitscanShootStateArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_HITSCAN_SHOOT_STATE;
	*packet << args->serverTick;
	*packet << args->accountId;
	*packet << args->bulletMaskLow;
	*packet << args->bulletMaskHigh;
	*packet << args->baseTick;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_HitscanHit(FSessionId sessionId, int32_t serverTick, uint16_t damage, uint32_t shooterId, uint32_t targetId)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_HITSCAN_HIT;
	*packet << serverTick;
	*packet << damage;
	*packet << shooterId;
	*packet << targetId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_HitscanHit(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint16_t damage, uint32_t shooterId, uint32_t targetId)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_HITSCAN_HIT;
	*packet << serverTick;
	*packet << damage;
	*packet << shooterId;
	*packet << targetId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_HitscanHit(FSessionId sessionId, const S_HitscanHitArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_HITSCAN_HIT;
	*packet << args->serverTick;
	*packet << args->damage;
	*packet << args->shooterId;
	*packet << args->targetId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_HitscanHit(FSessionId* sessionIds, size_t cnt, const S_HitscanHitArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_HITSCAN_HIT;
	*packet << args->serverTick;
	*packet << args->damage;
	*packet << args->shooterId;
	*packet << args->targetId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfUpdateBullet(FSessionId sessionId, int32_t serverTick, uint16_t bulletCount)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_UPDATE_BULLET;
	*packet << serverTick;
	*packet << bulletCount;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfUpdateBullet(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint16_t bulletCount)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_UPDATE_BULLET;
	*packet << serverTick;
	*packet << bulletCount;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfUpdateBullet(FSessionId sessionId, const S_NtfUpdateBulletArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_UPDATE_BULLET;
	*packet << args->serverTick;
	*packet << args->bulletCount;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfUpdateBullet(FSessionId* sessionIds, size_t cnt, const S_NtfUpdateBulletArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_UPDATE_BULLET;
	*packet << args->serverTick;
	*packet << args->bulletCount;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfSpawnItemPicker(FSessionId sessionId, int32_t serverTick, uint32_t entityId, uint32_t itemType, float targetX, float targetY)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_SPAWN_ITEM_PICKER;
	*packet << serverTick;
	*packet << entityId;
	*packet << itemType;
	*packet << targetX;
	*packet << targetY;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfSpawnItemPicker(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t entityId, uint32_t itemType, float targetX, float targetY)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_SPAWN_ITEM_PICKER;
	*packet << serverTick;
	*packet << entityId;
	*packet << itemType;
	*packet << targetX;
	*packet << targetY;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfSpawnItemPicker(FSessionId sessionId, const S_NtfSpawnItemPickerArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_SPAWN_ITEM_PICKER;
	*packet << args->serverTick;
	*packet << args->entityId;
	*packet << args->itemType;
	*packet << args->targetX;
	*packet << args->targetY;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfSpawnItemPicker(FSessionId* sessionIds, size_t cnt, const S_NtfSpawnItemPickerArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_SPAWN_ITEM_PICKER;
	*packet << args->serverTick;
	*packet << args->entityId;
	*packet << args->itemType;
	*packet << args->targetX;
	*packet << args->targetY;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfDespawnItemPicker(FSessionId sessionId, int32_t serverTick, uint32_t entityId, uint32_t itemType, bool isObtained, uint32_t obtainEntityId)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_DESPAWN_ITEM_PICKER;
	*packet << serverTick;
	*packet << entityId;
	*packet << itemType;
	*packet << isObtained;
	*packet << obtainEntityId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfDespawnItemPicker(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t entityId, uint32_t itemType, bool isObtained, uint32_t obtainEntityId)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_DESPAWN_ITEM_PICKER;
	*packet << serverTick;
	*packet << entityId;
	*packet << itemType;
	*packet << isObtained;
	*packet << obtainEntityId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfDespawnItemPicker(FSessionId sessionId, const S_NtfDespawnItemPickerArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_DESPAWN_ITEM_PICKER;
	*packet << args->serverTick;
	*packet << args->entityId;
	*packet << args->itemType;
	*packet << args->isObtained;
	*packet << args->obtainEntityId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfDespawnItemPicker(FSessionId* sessionIds, size_t cnt, const S_NtfDespawnItemPickerArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_DESPAWN_ITEM_PICKER;
	*packet << args->serverTick;
	*packet << args->entityId;
	*packet << args->itemType;
	*packet << args->isObtained;
	*packet << args->obtainEntityId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfCreateChest(FSessionId sessionId, int32_t serverTick, uint32_t entityId, const Vector2& target)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CREATE_CHEST;
	*packet << serverTick;
	*packet << entityId;
	*packet << target;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfCreateChest(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t entityId, const Vector2& target)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CREATE_CHEST;
	*packet << serverTick;
	*packet << entityId;
	*packet << target;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfCreateChest(FSessionId sessionId, const S_NtfCreateChestArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CREATE_CHEST;
	*packet << args->serverTick;
	*packet << args->entityId;
	*packet << args->target;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfCreateChest(FSessionId* sessionIds, size_t cnt, const S_NtfCreateChestArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CREATE_CHEST;
	*packet << args->serverTick;
	*packet << args->entityId;
	*packet << args->target;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfDestroyChest(FSessionId sessionId, int32_t serverTick, uint32_t entityId)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_DESTROY_CHEST;
	*packet << serverTick;
	*packet << entityId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfDestroyChest(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t entityId)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_DESTROY_CHEST;
	*packet << serverTick;
	*packet << entityId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfDestroyChest(FSessionId sessionId, const S_NtfDestroyChestArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_DESTROY_CHEST;
	*packet << args->serverTick;
	*packet << args->entityId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfDestroyChest(FSessionId* sessionIds, size_t cnt, const S_NtfDestroyChestArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_DESTROY_CHEST;
	*packet << args->serverTick;
	*packet << args->entityId;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_OpenChest(FSessionId sessionId, int32_t serverTick, uint32_t chestId, uint16_t resultCode)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_OPEN_CHEST;
	*packet << serverTick;
	*packet << chestId;
	*packet << resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_OpenChest(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t chestId, uint16_t resultCode)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_OPEN_CHEST;
	*packet << serverTick;
	*packet << chestId;
	*packet << resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_OpenChest(FSessionId sessionId, const S_OpenChestArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_OPEN_CHEST;
	*packet << args->serverTick;
	*packet << args->chestId;
	*packet << args->resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_OpenChest(FSessionId* sessionIds, size_t cnt, const S_OpenChestArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_OPEN_CHEST;
	*packet << args->serverTick;
	*packet << args->chestId;
	*packet << args->resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_CloseChest(FSessionId sessionId, int32_t clientTick, uint32_t chestId, uint16_t resultCode)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_CLOSE_CHEST;
	*packet << clientTick;
	*packet << chestId;
	*packet << resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_CloseChest(FSessionId* sessionIds, size_t cnt, int32_t clientTick, uint32_t chestId, uint16_t resultCode)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_CLOSE_CHEST;
	*packet << clientTick;
	*packet << chestId;
	*packet << resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_CloseChest(FSessionId sessionId, const S_CloseChestArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_CLOSE_CHEST;
	*packet << args->clientTick;
	*packet << args->chestId;
	*packet << args->resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_CloseChest(FSessionId* sessionIds, size_t cnt, const S_CloseChestArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_CLOSE_CHEST;
	*packet << args->clientTick;
	*packet << args->chestId;
	*packet << args->resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfChestInfo(FSessionId sessionId, int32_t serverTick, uint32_t chestId, const FBufferView<ItemElem>& itemLists)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CHEST_INFO;
	*packet << serverTick;
	*packet << chestId;
	*packet << itemLists;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfChestInfo(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint32_t chestId, const FBufferView<ItemElem>& itemLists)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CHEST_INFO;
	*packet << serverTick;
	*packet << chestId;
	*packet << itemLists;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfChestInfo(FSessionId sessionId, const S_NtfChestInfoArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CHEST_INFO;
	*packet << args->serverTick;
	*packet << args->chestId;
	*packet << args->itemLists;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_NtfChestInfo(FSessionId* sessionIds, size_t cnt, const S_NtfChestInfoArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_NTF_CHEST_INFO;
	*packet << args->serverTick;
	*packet << args->chestId;
	*packet << args->itemLists;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResInventoryInfo(FSessionId sessionId, int32_t serverTick, const FBufferView<ItemElem>& itemLists)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_INVENTORY_INFO;
	*packet << serverTick;
	*packet << itemLists;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResInventoryInfo(FSessionId* sessionIds, size_t cnt, int32_t serverTick, const FBufferView<ItemElem>& itemLists)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_INVENTORY_INFO;
	*packet << serverTick;
	*packet << itemLists;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResInventoryInfo(FSessionId sessionId, const S_ResInventoryInfoArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_INVENTORY_INFO;
	*packet << args->serverTick;
	*packet << args->itemLists;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResInventoryInfo(FSessionId* sessionIds, size_t cnt, const S_ResInventoryInfoArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_INVENTORY_INFO;
	*packet << args->serverTick;
	*packet << args->itemLists;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResInventoryToChest(FSessionId sessionId, int32_t serverTick, uint16_t resultCode)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_INVENTORY_TO_CHEST;
	*packet << serverTick;
	*packet << resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResInventoryToChest(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint16_t resultCode)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_INVENTORY_TO_CHEST;
	*packet << serverTick;
	*packet << resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResInventoryToChest(FSessionId sessionId, const S_ResInventoryToChestArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_INVENTORY_TO_CHEST;
	*packet << args->serverTick;
	*packet << args->resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResInventoryToChest(FSessionId* sessionIds, size_t cnt, const S_ResInventoryToChestArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_INVENTORY_TO_CHEST;
	*packet << args->serverTick;
	*packet << args->resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResChestToInventory(FSessionId sessionId, int32_t serverTick, uint16_t resultCode)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_CHEST_TO_INVENTORY;
	*packet << serverTick;
	*packet << resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResChestToInventory(FSessionId* sessionIds, size_t cnt, int32_t serverTick, uint16_t resultCode)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_CHEST_TO_INVENTORY;
	*packet << serverTick;
	*packet << resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResChestToInventory(FSessionId sessionId, const S_ResChestToInventoryArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_CHEST_TO_INVENTORY;
	*packet << args->serverTick;
	*packet << args->resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_ResChestToInventory(FSessionId* sessionIds, size_t cnt, const S_ResChestToInventoryArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_RES_CHEST_TO_INVENTORY;
	*packet << args->serverTick;
	*packet << args->resultCode;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_MoveStart(FSessionId sessionId, int32_t acceptTick, uint32_t id, const Vector2& target)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_MOVE_START;
	*packet << acceptTick;
	*packet << id;
	*packet << target;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeaderEx) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_MoveStart(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint32_t id, const Vector2& target)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_MOVE_START;
	*packet << acceptTick;
	*packet << id;
	*packet << target;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_MoveStart(FSessionId sessionId, const S_MoveStartArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_MOVE_START;
	*packet << args->acceptTick;
	*packet << args->id;
	*packet << args->target;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_MoveStart(FSessionId* sessionIds, size_t cnt, const S_MoveStartArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_MOVE_START;
	*packet << args->acceptTick;
	*packet << args->id;
	*packet << args->target;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}

	if (packet->Encoding())
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeaderEx) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}
	else
	{
		DLOGHA(L"Packet", L"Multi Send", (unsigned char*)packet->GetBufferPtr() + sizeof(FHeader) + sizeof(PacketType), packet->GetBufferSize() - sizeof(FHeader) - sizeof(PacketType));
	}

	CPacket::Free(packet);

	return true;
}

bool Proxy::S_MoveState(FSessionId sessionId, int32_t currentTick, uint32_t id, const Vector2& pos, const Vector2& target)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_MOVE_STATE;
	*packet << currentTick;
	*packet << id;
	*packet << pos;
	*packet << target;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_MoveState(FSessionId* sessionIds, size_t cnt, int32_t currentTick, uint32_t id, const Vector2& pos, const Vector2& target)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_MOVE_STATE;
	*packet << currentTick;
	*packet << id;
	*packet << pos;
	*packet << target;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_MoveState(FSessionId sessionId, const S_MoveStateArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_MOVE_STATE;
	*packet << args->currentTick;
	*packet << args->id;
	*packet << args->pos;
	*packet << args->target;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_MoveState(FSessionId* sessionIds, size_t cnt, const S_MoveStateArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_MOVE_STATE;
	*packet << args->currentTick;
	*packet << args->id;
	*packet << args->pos;
	*packet << args->target;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_TickSync(FSessionId sessionId, int32_t serverTick)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_TICK_SYNC;
	*packet << serverTick;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_TickSync(FSessionId* sessionIds, size_t cnt, int32_t serverTick)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_TICK_SYNC;
	*packet << serverTick;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_TickSync(FSessionId sessionId, const S_TickSyncArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_TICK_SYNC;
	*packet << args->serverTick;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_TickSync(FSessionId* sessionIds, size_t cnt, const S_TickSyncArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_TICK_SYNC;
	*packet << args->serverTick;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_RotateStart(FSessionId sessionId, int32_t acceptTick, uint32_t id, float targetAngle)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_ROTATE_START;
	*packet << acceptTick;
	*packet << id;
	*packet << targetAngle;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_RotateStart(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint32_t id, float targetAngle)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_ROTATE_START;
	*packet << acceptTick;
	*packet << id;
	*packet << targetAngle;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_RotateStart(FSessionId sessionId, const S_RotateStartArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_ROTATE_START;
	*packet << args->acceptTick;
	*packet << args->id;
	*packet << args->targetAngle;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_RotateStart(FSessionId* sessionIds, size_t cnt, const S_RotateStartArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_ROTATE_START;
	*packet << args->acceptTick;
	*packet << args->id;
	*packet << args->targetAngle;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_RotateState(FSessionId sessionId, int32_t acceptTick, uint32_t id, float currentAngle, float targetAngle)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_ROTATE_STATE;
	*packet << acceptTick;
	*packet << id;
	*packet << currentAngle;
	*packet << targetAngle;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_RotateState(FSessionId* sessionIds, size_t cnt, int32_t acceptTick, uint32_t id, float currentAngle, float targetAngle)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_ROTATE_STATE;
	*packet << acceptTick;
	*packet << id;
	*packet << currentAngle;
	*packet << targetAngle;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_RotateState(FSessionId sessionId, const S_RotateStateArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_ROTATE_STATE;
	*packet << args->acceptTick;
	*packet << args->id;
	*packet << args->currentAngle;
	*packet << args->targetAngle;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	_server->SendPacket(sessionId, packet->GetPacketBuffer());


	CPacket::Free(packet);

	return true;
}

bool Proxy::S_RotateState(FSessionId* sessionIds, size_t cnt, const S_RotateStateArgs* args)
{
	CPacket* packet = CPacket::Alloc(false);

	*packet << (unsigned short)PacketType::S_ROTATE_STATE;
	*packet << args->acceptTick;
	*packet << args->id;
	*packet << args->currentAngle;
	*packet << args->targetAngle;

	if (packet->GetLastError() != CPacket::Default)
	{
		CPacket::Free(packet);
		DLOGA(L"Packet", L"Make Packet Fail");
		return false;
	}

	packet->Commit();

	for (size_t i = 0; i < cnt; i++)
	{
		_server->SendPacket(sessionIds[i], packet->GetPacketBuffer());
	}


	CPacket::Free(packet);

	return true;
}


bool Proxy::Send(FSessionId* sessionIds, size_t cnt, const MessageArgs* args)
{
	switch (args->protocol)
	{
	case PacketType::S_RES_LOGIN_GAME_SERVER:
	{
		return S_ResLoginGameServer(sessionIds, cnt, (const S_ResLoginGameServerArgs*)args);
	}
	case PacketType::S_RES_LOGIN_CHAT_SERVER:
	{
		return S_ResLoginChatServer(sessionIds, cnt, (const S_ResLoginChatServerArgs*)args);
	}
	case PacketType::S_NTF_ACCOUNT_INFO:
	{
		return S_NtfAccountInfo(sessionIds, cnt, (const S_NtfAccountInfoArgs*)args);
	}
	case PacketType::S_NTF_CREATE_MY_CHARACTER:
	{
		return S_NtfCreateMyCharacter(sessionIds, cnt, (const S_NtfCreateMyCharacterArgs*)args);
	}
	case PacketType::S_NTF_CREATE_OTHER_CHARACTER:
	{
		return S_NtfCreateOtherCharacter(sessionIds, cnt, (const S_NtfCreateOtherCharacterArgs*)args);
	}
	case PacketType::S_DELETE_CHARACTER:
	{
		return S_DeleteCharacter(sessionIds, cnt, (const S_DeleteCharacterArgs*)args);
	}
	case PacketType::S_MATCH_FOUND:
	{
		return S_MatchFound(sessionIds, cnt, (const S_MatchFoundArgs*)args);
	}
	case PacketType::S_GAME_START:
	{
		return S_GameStart(sessionIds, cnt, (const S_GameStartArgs*)args);
	}
	case PacketType::S_GAME_END:
	{
		return S_GameEnd(sessionIds, cnt, (const S_GameEndArgs*)args);
	}
	case PacketType::S_RETURN_TO_LOBBY:
	{
		return S_ReturnToLobby(sessionIds, cnt, (const S_ReturnToLobbyArgs*)args);
	}
	case PacketType::S_NTF_SPECTATE_USER:
	{
		return S_NtfSpectateUser(sessionIds, cnt, (const S_NtfSpectateUserArgs*)args);
	}
	case PacketType::S_PROJECTILE_SHOOT_START:
	{
		return S_ProjectileShootStart(sessionIds, cnt, (const S_ProjectileShootStartArgs*)args);
	}
	case PacketType::S_SPAWN_PROJECTILE:
	{
		return S_SpawnProjectile(sessionIds, cnt, (const S_SpawnProjectileArgs*)args);
	}
	case PacketType::S_DESPAWN_PROJECTILE:
	{
		return S_DespawnProjectile(sessionIds, cnt, (const S_DespawnProjectileArgs*)args);
	}
	case PacketType::S_PROJECTILE_HIT:
	{
		return S_ProjectileHit(sessionIds, cnt, (const S_ProjectileHitArgs*)args);
	}
	case PacketType::S_HITSCAN_SHOOT_START:
	{
		return S_HitscanShootStart(sessionIds, cnt, (const S_HitscanShootStartArgs*)args);
	}
	case PacketType::S_NTF_HITSCAN_SHOOT_START:
	{
		return S_NtfHitscanShootStart(sessionIds, cnt, (const S_NtfHitscanShootStartArgs*)args);
	}
	case PacketType::S_NTF_HITSCAN_SHOOT_STATE:
	{
		return S_NtfHitscanShootState(sessionIds, cnt, (const S_NtfHitscanShootStateArgs*)args);
	}
	case PacketType::S_HITSCAN_HIT:
	{
		return S_HitscanHit(sessionIds, cnt, (const S_HitscanHitArgs*)args);
	}
	case PacketType::S_NTF_UPDATE_BULLET:
	{
		return S_NtfUpdateBullet(sessionIds, cnt, (const S_NtfUpdateBulletArgs*)args);
	}
	case PacketType::S_NTF_SPAWN_ITEM_PICKER:
	{
		return S_NtfSpawnItemPicker(sessionIds, cnt, (const S_NtfSpawnItemPickerArgs*)args);
	}
	case PacketType::S_NTF_DESPAWN_ITEM_PICKER:
	{
		return S_NtfDespawnItemPicker(sessionIds, cnt, (const S_NtfDespawnItemPickerArgs*)args);
	}
	case PacketType::S_NTF_CREATE_CHEST:
	{
		return S_NtfCreateChest(sessionIds, cnt, (const S_NtfCreateChestArgs*)args);
	}
	case PacketType::S_NTF_DESTROY_CHEST:
	{
		return S_NtfDestroyChest(sessionIds, cnt, (const S_NtfDestroyChestArgs*)args);
	}
	case PacketType::S_OPEN_CHEST:
	{
		return S_OpenChest(sessionIds, cnt, (const S_OpenChestArgs*)args);
	}
	case PacketType::S_CLOSE_CHEST:
	{
		return S_CloseChest(sessionIds, cnt, (const S_CloseChestArgs*)args);
	}
	case PacketType::S_NTF_CHEST_INFO:
	{
		return S_NtfChestInfo(sessionIds, cnt, (const S_NtfChestInfoArgs*)args);
	}
	case PacketType::S_RES_INVENTORY_INFO:
	{
		return S_ResInventoryInfo(sessionIds, cnt, (const S_ResInventoryInfoArgs*)args);
	}
	case PacketType::S_RES_INVENTORY_TO_CHEST:
	{
		return S_ResInventoryToChest(sessionIds, cnt, (const S_ResInventoryToChestArgs*)args);
	}
	case PacketType::S_RES_CHEST_TO_INVENTORY:
	{
		return S_ResChestToInventory(sessionIds, cnt, (const S_ResChestToInventoryArgs*)args);
	}
	case PacketType::S_MOVE_START:
	{
		return S_MoveStart(sessionIds, cnt, (const S_MoveStartArgs*)args);
	}
	case PacketType::S_MOVE_STATE:
	{
		return S_MoveState(sessionIds, cnt, (const S_MoveStateArgs*)args);
	}
	case PacketType::S_TICK_SYNC:
	{
		return S_TickSync(sessionIds, cnt, (const S_TickSyncArgs*)args);
	}
	case PacketType::S_ROTATE_START:
	{
		return S_RotateStart(sessionIds, cnt, (const S_RotateStartArgs*)args);
	}
	case PacketType::S_ROTATE_STATE:
	{
		return S_RotateState(sessionIds, cnt, (const S_RotateStateArgs*)args);
	}
	default:
		return false;
	}
}

bool Proxy::Send(FSessionId sessionId, const MessageArgs* args)
{
	switch (args->protocol)
	{
	case PacketType::S_RES_LOGIN_GAME_SERVER:
	{
		return S_ResLoginGameServer(sessionId, (const S_ResLoginGameServerArgs*)args);
	}
	case PacketType::S_RES_LOGIN_CHAT_SERVER:
	{
		return S_ResLoginChatServer(sessionId, (const S_ResLoginChatServerArgs*)args);
	}
	case PacketType::S_NTF_ACCOUNT_INFO:
	{
		return S_NtfAccountInfo(sessionId, (const S_NtfAccountInfoArgs*)args);
	}
	case PacketType::S_NTF_CREATE_MY_CHARACTER:
	{
		return S_NtfCreateMyCharacter(sessionId, (const S_NtfCreateMyCharacterArgs*)args);
	}
	case PacketType::S_NTF_CREATE_OTHER_CHARACTER:
	{
		return S_NtfCreateOtherCharacter(sessionId, (const S_NtfCreateOtherCharacterArgs*)args);
	}
	case PacketType::S_DELETE_CHARACTER:
	{
		return S_DeleteCharacter(sessionId, (const S_DeleteCharacterArgs*)args);
	}
	case PacketType::S_MATCH_FOUND:
	{
		return S_MatchFound(sessionId, (const S_MatchFoundArgs*)args);
	}
	case PacketType::S_GAME_START:
	{
		return S_GameStart(sessionId, (const S_GameStartArgs*)args);
	}
	case PacketType::S_GAME_END:
	{
		return S_GameEnd(sessionId, (const S_GameEndArgs*)args);
	}
	case PacketType::S_RETURN_TO_LOBBY:
	{
		return S_ReturnToLobby(sessionId, (const S_ReturnToLobbyArgs*)args);
	}
	case PacketType::S_NTF_SPECTATE_USER:
	{
		return S_NtfSpectateUser(sessionId, (const S_NtfSpectateUserArgs*)args);
	}
	case PacketType::S_PROJECTILE_SHOOT_START:
	{
		return S_ProjectileShootStart(sessionId, (const S_ProjectileShootStartArgs*)args);
	}
	case PacketType::S_SPAWN_PROJECTILE:
	{
		return S_SpawnProjectile(sessionId, (const S_SpawnProjectileArgs*)args);
	}
	case PacketType::S_DESPAWN_PROJECTILE:
	{
		return S_DespawnProjectile(sessionId, (const S_DespawnProjectileArgs*)args);
	}
	case PacketType::S_PROJECTILE_HIT:
	{
		return S_ProjectileHit(sessionId, (const S_ProjectileHitArgs*)args);
	}
	case PacketType::S_HITSCAN_SHOOT_START:
	{
		return S_HitscanShootStart(sessionId, (const S_HitscanShootStartArgs*)args);
	}
	case PacketType::S_NTF_HITSCAN_SHOOT_START:
	{
		return S_NtfHitscanShootStart(sessionId, (const S_NtfHitscanShootStartArgs*)args);
	}
	case PacketType::S_NTF_HITSCAN_SHOOT_STATE:
	{
		return S_NtfHitscanShootState(sessionId, (const S_NtfHitscanShootStateArgs*)args);
	}
	case PacketType::S_HITSCAN_HIT:
	{
		return S_HitscanHit(sessionId, (const S_HitscanHitArgs*)args);
	}
	case PacketType::S_NTF_UPDATE_BULLET:
	{
		return S_NtfUpdateBullet(sessionId, (const S_NtfUpdateBulletArgs*)args);
	}
	case PacketType::S_NTF_SPAWN_ITEM_PICKER:
	{
		return S_NtfSpawnItemPicker(sessionId, (const S_NtfSpawnItemPickerArgs*)args);
	}
	case PacketType::S_NTF_DESPAWN_ITEM_PICKER:
	{
		return S_NtfDespawnItemPicker(sessionId, (const S_NtfDespawnItemPickerArgs*)args);
	}
	case PacketType::S_NTF_CREATE_CHEST:
	{
		return S_NtfCreateChest(sessionId, (const S_NtfCreateChestArgs*)args);
	}
	case PacketType::S_NTF_DESTROY_CHEST:
	{
		return S_NtfDestroyChest(sessionId, (const S_NtfDestroyChestArgs*)args);
	}
	case PacketType::S_OPEN_CHEST:
	{
		return S_OpenChest(sessionId, (const S_OpenChestArgs*)args);
	}
	case PacketType::S_CLOSE_CHEST:
	{
		return S_CloseChest(sessionId, (const S_CloseChestArgs*)args);
	}
	case PacketType::S_NTF_CHEST_INFO:
	{
		return S_NtfChestInfo(sessionId, (const S_NtfChestInfoArgs*)args);
	}
	case PacketType::S_RES_INVENTORY_INFO:
	{
		return S_ResInventoryInfo(sessionId, (const S_ResInventoryInfoArgs*)args);
	}
	case PacketType::S_RES_INVENTORY_TO_CHEST:
	{
		return S_ResInventoryToChest(sessionId, (const S_ResInventoryToChestArgs*)args);
	}
	case PacketType::S_RES_CHEST_TO_INVENTORY:
	{
		return S_ResChestToInventory(sessionId, (const S_ResChestToInventoryArgs*)args);
	}
	case PacketType::S_MOVE_START:
	{
		return S_MoveStart(sessionId, (const S_MoveStartArgs*)args);
	}
	case PacketType::S_MOVE_STATE:
	{
		return S_MoveState(sessionId, (const S_MoveStateArgs*)args);
	}
	case PacketType::S_TICK_SYNC:
	{
		return S_TickSync(sessionId, (const S_TickSyncArgs*)args);
	}
	case PacketType::S_ROTATE_START:
	{
		return S_RotateStart(sessionId, (const S_RotateStartArgs*)args);
	}
	case PacketType::S_ROTATE_STATE:
	{
		return S_RotateState(sessionId, (const S_RotateStateArgs*)args);
	}
	default:
		return false;
	}
}


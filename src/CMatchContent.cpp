#include "pch.h"
#include <algorithm>
#include <JCore/DebugTypeRegistry.h>
#include <JNet/CPacketView.h>
#include <JNet/CContentManager.h>
#include "CMatchContent.h"
#include "CTopDownServer.h"
#include "AccountManager.h"
#include "Stub.h"
#include "PacketManager.h"
#include "Player.h"
#include "CGameContent.h"
#include "DebugFlag.h"
#include "Proxy.h"
#include "Vector.h"

CMatchContent::CMatchContent(CTopDownServer* server, Proxy* proxy, int frameMs)
	: CContent(server, frameMs)
	, _server(server)
	, _pool("GameContent", false)
    , _matchGameCnt(0)
    , _createdMatchTotal(0)
    , _proxy(proxy)
    , _frameMs(frameMs)
{
	class PH_MatchContent : public Stub
	{
	public:
		PH_MatchContent(CMatchContent* content, CTopDownServer* server)
		{
			_content = content;
            _server = server;
		}

        int C_MatchStart(FSessionId sessionId) override
        {
            Player* player = (Player*)_server->GetPlayer(sessionId);
            if (player == nullptr)
                return PH_FAIL1;

            EMatchState prev;
            if (!TRANSIT_STATE(player, matchState, prev, EMatchState::REJOINING_MATCH_PENDING, 
                EMatchState::REJOINING))
            {
                return PH_FAIL2;
            }

            return PH_SUCCESS;
        }

		int C_MatchCancel(FSessionId sessionId) override
		{
            Player* player = (Player*)_server->GetPlayer(sessionId);
            if (player == nullptr)
                return PH_FAIL1;

            EMatchState prev;
            if (TRANSIT_STATE(player, matchState, prev, EMatchState::MATCH_CANCELED,
                EMatchState::MATCH_PENDING))
            {
				if (!_server->ContentMng()->MoveTo(sessionId, FContentHandle::NONE))
				{
					return PH_FAIL2;
				}

				_content->Cancel(player);
            }
            else if (TRANSIT_STATE(player, matchState, prev, EMatchState::REJOINING,
                EMatchState::REJOINING_MATCH_PENDING))
            {
                // Do Nothing
            }

			return PH_SUCCESS;
		}

	private:
		CMatchContent* _content;
        CTopDownServer* _server;
	};

    _packetMng = new PacketManager();
	_packetMng->Attach(new PH_MatchContent(this, _server));
    _currentTick = 0;

    // 미리 꼭 확보해야 함
    // 재할당이 일어나서 포인터를 잃어버릴 수 있음
    _playingGames.reserve(1000);
}

CMatchContent::~CMatchContent()
{
    delete _packetMng;
}

void CMatchContent::OnRegister()
{
}

void CMatchContent::OnUnregister()
{
}

void CMatchContent::OnTick(int deltaTime)
{
    _currentTick++;

    RejoinGame(_reservedPlayers);

    for (int i = 0; i < MAX_MATCH_PER_UPDATE; ++i)
	{
		if (!FindMatch(MATCHING_NUM, _selected))
			break;

        CGameContent* game = AllocGame();
        StartGame(game, _selected);
	}
}

void CMatchContent::OnRecv(FSessionId sessionId, CPacketView* packet)
{
	unsigned short type;
	*packet >> type;

	if (!_packetMng->PacketProc((PacketType)type, packet, sessionId))
	{
		DLOGA(AppLog::Content, L"Match Invalid packet type %d", type);
		_server->Disconnect(sessionId);
	}
}

void CMatchContent::OnPendingRecv(FSessionId sessionId, CPacketView* packet)
{
	unsigned short type;
	*packet >> type;

	DLOGA(AppLog::Content, L"Match Pending packet type %d", type);

	if (!_packetMng->PacketProc((PacketType)type, packet, sessionId))
	{
		DLOGA(AppLog::Content, L"Match Invalid packet type %d", type);
		_server->Disconnect(sessionId);
	}
}

void CMatchContent::OnEnter(FSessionId sessionId, void* userData)
{
    DLOGA(AppLog::Content, L"Match Content Player Enter, sessionId:%016llX", sessionId.total);

    Player* player = (Player*)userData;

	DLOGA(AppLog::Content, L"Match Content Player Addref, accountNo:%d", 
        player->accountNo);

    if (!player->AddRef())
    {
        CRASH(true);
    }

    if (player->matchState.GetState() == EMatchState::REJOINING)
    {
        _reservedPlayers.push_back(player);
        return;
    }

    Enqueue(player, player->GetMMR(), _currentTick);
}

void CMatchContent::OnLeave(FSessionId sessionId, void*& userData)
{
    Player* player = (Player*)userData;

    DLOGA(AppLog::Content, L"Match Content Player Leave, sessionId:%016llX", sessionId.total);

	Cancel(player);

	EMatchState prev;
    if (TRANSIT_STATE(player, matchState, prev, EMatchState::IN_LOBBY, 
        EMatchState::MATCH_CANCELED))
    {
		_proxy->S_MatchFound(sessionId, false);
    }

	DLOGA(AppLog::Content, L"Match Content Player Release, accountNo:%d", player->accountNo);
    if (player->Release())
    {
        DLOGA(AppLog::Content, L"Player Release On Match Content, accountNo:%d", 
            player->accountNo);
    }
}

void CMatchContent::OnUpdateBegin()
{
    SMPL_PRO_BEGIN(GAME_PROFILE_MATCH_CONTENT);
}

void CMatchContent::OnUpdateEnd()
{
    SMPL_PRO_END(GAME_PROFILE_MATCH_CONTENT);
}

void CMatchContent::OnCollectExternal()
{
    for (auto game : _playingGames)
    {
        game->OnCollectExternal();
    }
}

void CMatchContent::OnPrintExternal(CMonitorTable* table)
{
    table->PrintColumnStr(1, L"match >");
    table->PrintColumnFormat(1, L"%d", _matchGameCnt);
    table->PrintColumnStr(1, L"created >");
    table->PrintColumnFormat(1, L"%d", _createdMatchTotal);
    table->PrintColumnStr(1, L"current >");
    table->PrintColumnFormat(1, L"%d", _players.size());
    table->PrintLineFeed();
    // TODO: 볼 게임을 선택할 수 있는 기능
    if (_playingGames.size() > 0)
    {
        _playingGames[0]->OnPrintExternal(table);
    }
    for (auto game : _playingGames)
    {
        game->OnCollectExternal();
    }
}

void CMatchContent::RejoinGame(std::vector<Player*>& players)
{
    if (_reservedPlayers.size() == 0)
        return;

    // 밑의 break 문 때문에 순서를 바꾸면 안 됨
	for (Player* player : _reservedPlayers)
	{
		for (int i = 0; i < _playingGames.size(); i++)
		{
			CGameContent* game = _playingGames[i];

            if (game->GetHandle() != player->GetLastContent())
            {
                continue;
            }

            RoomState state = game->GetState();
			if ((state != RoomState::Closing && state != RoomState::Finished))
            {
				if (!_server->ContentMng()->MoveTo(player->GetSessionId(), 
                    (FContentHandle)player->matchInfo.lastContent))
				{
					ELOGA(AppLog::Content, L"Failed to move the player to previous game. "
                        "Content may be disappeared, or session disconnected");
					player->SetContent(FContentHandle::NONE);
					_server->Disconnect(player->GetSessionId());
				}
                else
                {
                    SLOGA(AppLog::Content, L"Successfully move the player to previous game.");
                }
            }
            else
            {
                EMatchState prev;
                if (TRANSIT_STATE(player, matchState, prev, EMatchState::IN_LOBBY, 
                    EMatchState::REJOINING) || 
                    TRANSIT_STATE(player, matchState, prev, EMatchState::MATCH_CANCELED, 
                    EMatchState::REJOINING_MATCH_PENDING))
                {
					// 이전 컨텐츠 기억을 지운다
					player->SetContent(FContentHandle::NONE);
					// 로비로 돌려보낸다
					if (!_server->ContentMng()->MoveTo(player->GetSessionId(), FContentHandle::NONE))
					{
						ELOGA(AppLog::Content, L"Failed to move the player to lobby.");
						_server->Disconnect(player->GetSessionId());
					}
					else
					{
						SLOGA(AppLog::Content, L"Successfully move the player to lobby.");
					}
                }
                else
                {
					DLOGA(L"Content", L"Not Expected State");
					player->matchState.PrintHistory();
					_server->Disconnect(player->GetSessionId());
                }
            }

            break;
        }
    }

    _reservedPlayers.clear();
}

bool CMatchContent::Enqueue(Player* player, int mmr, uint64_t enterTick)
{
    uint64_t playerId = player->accountNo;
    if (_players.find(playerId) != _players.end())
        return false;

    auto iter = _waiting.emplace(
        mmr,
        MatchRequest{
            player,
            mmr,
            enterTick
        });

    _players[playerId] = iter;

    return true;
}

bool CMatchContent::Cancel(Player* player)
{
    auto iter = _players.find(player->accountNo);

    if (iter == _players.end())
        return false;

    _waiting.erase(iter->second);
    _players.erase(iter);

    return true;
}

bool CMatchContent::FindMatch(int matchPlayerCount, std::vector<MatchRequest>& outPlayers)
{
    outPlayers.clear();

    if (_waiting.size() < matchPlayerCount)
        return false;

    auto oldest = _waiting.begin();

    for (auto it = _waiting.begin(); it != _waiting.end(); ++it) 
    {
        if (it->second.enterTick < oldest->second.enterTick)
        {
            oldest = it;
        }
    }

    int mmrRange = CalcMmrRange(_currentTick, oldest->second.enterTick);

    int minMmr = oldest->second.mmr - mmrRange;
    int maxMmr = oldest->second.mmr + mmrRange;

    auto begin = _waiting.lower_bound(minMmr);
    auto end = _waiting.upper_bound(maxMmr);

	outPlayers.push_back(oldest->second);

	for (auto it = begin; it != end; ++it)
    {
        if (it == oldest)
        {
            continue;
        }

        MatchRequest& request = it->second;

		outPlayers.push_back(it->second);

		if ((int)outPlayers.size() == matchPlayerCount)
        {
            break;
        }
    }

    return outPlayers.size() == matchPlayerCount;
}

void CMatchContent::StartGame(CGameContent* game, std::vector<MatchRequest>& players)
{
    AccountInfo info;
    for (auto& request : players)
    {
        Player* player = _server->GameAccountMng()->FindByAccountNo(request.player->accountNo);
        game->RegisterPlayerInfo(player);
    }

    _server->ContentMng()->Register(game);
	_matchGameCnt++;
    _createdMatchTotal++;

	_playingGames.push_back(game);

    int cnt = 0;
    for (auto& request : players)
    {
        Player* player = _server->GameAccountMng()->FindByAccountNo(request.player->accountNo);
        // 핸들을 등록한 뒤에 지정해줘야 Invalid가 안 나옴
		player->SetContent(game->GetHandle());

		if (!_server->ContentMng()->MoveTo(player->GetSessionId(), game->GetHandle()))
		{
			DLOGA(AppLog::Content, L"Match Content Move Failed, "
				"accountNo:%d", player->accountNo);
		}
    }

    // 이 후에 바로 또 매칭 후보를 잡기 때문에 여기서 제거해줘야 똑같은 게임을 생성하지 않음
    for (const auto& iter : players)
    {
        Cancel(iter.player);
    }
}

void CMatchContent::EndGameExternal(CGameContent* game)
{
    bool success = RequestExternal([this, game]()
    {
        Container::RemoveSwapIf(_playingGames, [game](CGameContent* content)
        {
            return content == game;
        });
        _server->ContentMng()->Unregister(game->GetHandle());
        game->ClearPlayerInfo();
        FreeGame(game);
        _matchGameCnt--;
    });

    CRASH(success == false);
}

int CMatchContent::CalcMmrRange(uint64_t currentTick, uint64_t enterTick)
{
    uint64_t waitTick = currentTick - enterTick;
    uint64_t waitSec = waitTick * _frameMs;

    if (waitSec < 5)
        return 10;

    if (waitSec < 10)
        return 20;

    if (waitSec < 20)
        return 30;

    return 50;
}

#include "ScriptMgr.h"
#include "Player.h"
#include "Config.h"
#include "Log.h"
#include "Chat.h"

class SeasonalLeaderboards_PlayerScript : public PlayerScript
{
public:
    SeasonalLeaderboards_PlayerScript() : PlayerScript("SeasonalLeaderboards_PlayerScript") { }

    void OnCreatureKill(Player* killer, Creature* killed) override
    {
        if (!sConfigMgr->GetOption<bool>("SeasonalLeaderboards.Enable", true)) return;
        // AddScore(killer, "KILLS", 1); // placeholder - full scoring system can be expanded later
    }

    void OnQuestComplete(Player* player, uint32 /*quest_id*/) override
    {
        if (!sConfigMgr->GetOption<bool>("SeasonalLeaderboards.Enable", true)) return;
        // AddScore(player, "QUESTS", 1);
    }
};

class SeasonalLeaderboards_WorldScript : public WorldScript
{
public:
    SeasonalLeaderboards_WorldScript() : WorldScript("SeasonalLeaderboards_WorldScript") { }

    void OnStartup() override
    {
        TC_LOG_INFO("server.loading", ">> mod-seasonal-leaderboards loaded - Server-wide seasonal competitions enabled!");
    }
};

class SeasonalLeaderboards_CommandScript : public CommandScript
{
public:
    SeasonalLeaderboards_CommandScript() : CommandScript("SeasonalLeaderboards_CommandScript") { }

    std::vector<ChatCommand> GetCommands() const override
    {
        static std::vector<ChatCommand> commandTable =
        {
            { "season", rbac::RBAC_PERM_COMMAND_GM, false, nullptr, "", {
                { "list",  rbac::RBAC_PERM_COMMAND_GM, false, &HandleSeasonList, "" },
                { "show",  rbac::RBAC_PERM_COMMAND_GM, false, &HandleLeaderboardShow, "" },
            }},
        };
        return commandTable;
    }

    // Command handlers can be expanded later if needed
    static bool HandleSeasonList(ChatHandler* handler, const char* /*args*/) { handler->SendSysMessage("Seasonal leaderboards module loaded."); return true; }
    static bool HandleLeaderboardShow(ChatHandler* handler, const char* /*args*/) { handler->SendSysMessage("Leaderboard command placeholder."); return true; }
};

void AddSeasonalLeaderboardsScripts()
{
    new SeasonalLeaderboards_PlayerScript();
    new SeasonalLeaderboards_WorldScript();
    new SeasonalLeaderboards_CommandScript();
}
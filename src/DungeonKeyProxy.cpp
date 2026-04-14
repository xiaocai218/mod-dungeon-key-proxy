#include "AllGameObjectScript.h"
#include "Config.h"
#include "GameObject.h"
#include "Group.h"
#include "Log.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"

#include <unordered_map>

namespace
{
    class DungeonKeyProxyMgr
    {
    public:
        static DungeonKeyProxyMgr& Instance()
        {
            static DungeonKeyProxyMgr instance;
            return instance;
        }

        void Reload()
        {
            _enabled = sConfigMgr->GetOption<bool>("DungeonKeyProxy.Enable", true);
            _debug = sConfigMgr->GetOption<bool>("DungeonKeyProxy.Debug", false);
            LOG_INFO("module", "mod-dungeon-key-proxy loaded (enabled={}, debug={})", _enabled, _debug);
        }

        bool IsEnabled() const
        {
            return _enabled;
        }

        bool IsDebug() const
        {
            return _debug;
        }

        bool TryGetRequiredKey(uint32 doorEntry, uint32& keyItemId) const
        {
            // v2 whitelist: only entries verified in current world SQL snapshot.
            static std::unordered_map<uint32, uint32> const kDoorToKey = {
                { 90566, 6893 },   // Gnomeregan Workshop Door -> Workshop Key
                { 90858, 6893 },   // Gnomeregan Workshop Door -> Workshop Key
                { 174626, 13704 }, // Scholomance Door -> Skeleton Key
                { 175167, 13873 }, // Viewing Room Door -> Viewing Room Key
                { 177217, 18268 }, // DM North Gordok Inner Door -> Gordok Inner Door Key
                { 177676, 18249 }, // Dire Maul Door -> Crescent Key
                { 181813, 11140 }, // BRD Prison Cell Door -> Prison Cell Key
                { 181814, 11140 }, // BRD Prison Cell Door -> Prison Cell Key
                { 181815, 11140 }, // BRD Prison Cell Door -> Prison Cell Key
                { 181816, 11140 }, // BRD Prison Cell Door -> Prison Cell Key
                { 181817, 11140 }, // BRD Prison Cell Door -> Prison Cell Key
                { 181818, 11140 }, // BRD Prison Cell Door -> Prison Cell Key
                { 181820, 11140 }, // BRD Prison Cell Door -> Prison Cell Key
                { 181821, 11140 }, // BRD Prison Cell Door -> Prison Cell Key
                { 188685, 12382 }, // Stratholme Festival Lane Gate -> Key to the City
                { 188687, 12382 }  // Stratholme Festival Lane Gate -> Key to the City
            };

            auto const itr = kDoorToKey.find(doorEntry);
            if (itr == kDoorToKey.end())
                return false;

            keyItemId = itr->second;
            return true;
        }

        bool GroupHasKey(Player* player, uint32 keyItemId) const
        {
            if (!player)
                return false;

            if (player->HasItemCount(keyItemId, 1, false))
                return true;

            Group* group = player->GetGroup();
            if (!group)
                return false;

            for (GroupReference* ref = group->GetFirstMember(); ref != nullptr; ref = ref->next())
            {
                Player* member = ref->GetSource();
                if (!member || !member->GetSession())
                    continue;

                if (member->HasItemCount(keyItemId, 1, false))
                    return true;
            }

            return false;
        }

    private:
        bool _enabled = true;
        bool _debug = false;
    };
}

class DungeonKeyProxyWorldScript : public WorldScript
{
public:
    DungeonKeyProxyWorldScript() : WorldScript("DungeonKeyProxyWorldScript") { }

    void OnAfterConfigLoad(bool /*reload*/) override
    {
        DungeonKeyProxyMgr::Instance().Reload();
    }
};

class DungeonKeyProxyAllGoScript : public AllGameObjectScript
{
public:
    DungeonKeyProxyAllGoScript() : AllGameObjectScript("DungeonKeyProxyAllGoScript") { }

    bool CanGameObjectGossipHello(Player* player, GameObject* go) override
    {
        DungeonKeyProxyMgr& mgr = DungeonKeyProxyMgr::Instance();
        if (!mgr.IsEnabled() || !player || !go)
            return false;

        uint32 keyItemId = 0;
        if (!mgr.TryGetRequiredKey(go->GetEntry(), keyItemId))
            return false;

        if (!player->GetMap() || !player->GetMap()->IsDungeon())
            return false;

        if (!player->GetGroup())
            return false;

        if (go->GetGoType() != GAMEOBJECT_TYPE_DOOR)
            return false;

        if (go->GetGoState() != GO_STATE_READY)
            return true;

        if (!mgr.GroupHasKey(player, keyItemId))
            return false;

        go->UseDoorOrButton(0, false, player);

        if (mgr.IsDebug())
        {
            LOG_INFO("module", "mod-dungeon-key-proxy opened door entry {} for player {} by shared key {}",
                go->GetEntry(), player->GetName(), keyItemId);
        }

        return true;
    }
};

void AddDungeonKeyProxyScripts()
{
    new DungeonKeyProxyWorldScript();
    new DungeonKeyProxyAllGoScript();
}

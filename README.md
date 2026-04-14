# mod-dungeon-key-proxy

## Purpose
Allow configured dungeon doors to open when any online group member has the required key item.

## Config
- `DungeonKeyProxy.Enable = 1`
- `DungeonKeyProxy.Debug = 0`

## Door-Key Whitelist (v2)
- `90566` / `90858` (Gnomeregan Workshop Door) -> `6893` Workshop Key
- `174626` (Scholomance Door) -> `13704` Skeleton Key
- `175167` (Viewing Room Door) -> `13873` Viewing Room Key
- `177217` (Dire Maul North Gordok Inner Door) -> `18268` Gordok Inner Door Key
- `177676` (Dire Maul Door) -> `18249` Crescent Key
- `181813` / `181814` / `181815` / `181816` / `181817` / `181818` / `181820` / `181821` (BRD Prison Cell Door) -> `11140` Prison Cell Key
- `188685` / `188687` (Stratholme Festival Lane Gate) -> `12382` Key to the City

## Notes
- Uses `AllGameObjectScript` hook so it works even when a GO already has `ScriptName` (e.g. SmartGameObjectAI entries).
- Current whitelist targets door entries verified from current `gameobject_template` snapshot.
- Zul'Farrak `Executioner's Key` is confirmed as in-instance drop, but the key interaction is cage/event-object flow and is not included in this door-only v2 whitelist.

## Change Log
- 2026-04-14: Initial implementation created.
- 2026-04-14: Expanded whitelist for Gnomeregan/BRD/Scholomance/Stratholme/Dire Maul using `AllGameObjectScript`.

## Fault Record
- 2026-04-14: First execution script failed due to CRLF line endings (`sort\r` not found).
  - Fix: converted `/tmp/setup_mod_dungeon_key_proxy.sh` to LF via `sed -i 's/\r$//'` and reran.
- 2026-04-14: acore-snapshot-create.sh 与当前 systemd 运行模型冲突（脚本按 tmux 停服校验 world/playerbot 端口失败），上线改为 systemd 兼容流程（先二进制备份，再编译重启）。
- 2026-04-14: 编译被历史文件 CRLF 阻塞（mod-npc-enchanter/include.sh、conf/conf.sh.dist），已统一转 LF。
- 2026-04-14: AllGameObjectScript 钩子名修正为 CanGameObjectGossipHello，修复编译错误。

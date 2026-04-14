UPDATE `gameobject_template`
SET `ScriptName` = 'go_dungeon_key_proxy'
WHERE `entry` IN (90566, 90858, 174626, 175167, 181813, 181814, 181815, 181816, 181817, 181818, 181820, 181821, 188685, 188687)
  AND (`ScriptName` = '' OR `ScriptName` = 'go_dungeon_key_proxy');

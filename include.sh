#!/usr/bin/env bash

MOD_DUNGEON_KEY_PROXY_ROOT="$( cd "$( dirname "${BASH_SOURCE[0]}" )/" && pwd )"

source "$MOD_DUNGEON_KEY_PROXY_ROOT/conf/conf.sh.dist"

if [ -f "$MOD_DUNGEON_KEY_PROXY_ROOT/conf/conf.sh" ]; then
    source "$MOD_DUNGEON_KEY_PROXY_ROOT/conf/conf.sh"
fi

#!/bin/bash
# Upstream keeps this helper only on its build machines; the watcher in
# build-iso.sh uses it to throttle a build while a game runs. On CI (and
# everywhere else) there is no game to wait for.
game_running() { return 1; }

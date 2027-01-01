#!/bin/bash
# Builds the Onyz OS ISO into ./out using the builder container.
# --incremental reuses the last build (see build/incremental.sh).
# ONYZ_CACHE names the volume or directory kept between builds.
# ONYZ_WORK names the scratch volume: one per worktree, so a build never
# wipes another worktree's work.
#
# --packages builds only the packages this checkout changed from main
# (committed or not), never all of them by accident: a full package build
# takes every core for many minutes, and with several sessions at once it froze
# the PC. ONYZ_ONLY="a b" names them instead; ONYZ_ALL=1 builds everything
# (publishing with --full, and CI).
# Patched Debian rebuilds and the compiler cache are shared by every build on
# the PC (onyz-rebuilds, onyz-ccache), so a new worktree starts warm.
# ONYZ_REBUILDS names another volume or directory for the rebuilds (CI's).
# ONYZ_REBUILDS_FROM=https://deb.onyz.io first fills it with the rebuilds
# already published there (tools/fetch-rebuilds.sh), so they aren't compiled;
# --fetch-rebuilds does only that and reports what a build would compile.
# ONYZ_BUILD_MEMORY caps one build (10g by default): a build that needs more
# fails on its own instead of freezing every other build and VM.
#
# Builds on one PC take turns; ONYZ_BUILD_SLOTS lets that many run at once
# (one by default). ONYZ_PUBLISH=1 marks a publish, which has a slot of its
# own and so never waits behind a development build.
set -euo pipefail
cd "$(dirname "$0")"
. tools/game-lib.sh

# A worktree made from Windows records its git directory as a Windows path
# (gitdir: C:/...), which git under WSL cannot follow. Without git the patch
# counts below come out empty and the build misses the rebuild cache and
# compiles LibreOffice and the patched KDE libraries again for an hour.
if ! git rev-parse --git-dir >/dev/null 2>&1 && [ -f .git ] && command -v wslpath >/dev/null; then
    gitdir=$(sed -n 's/^gitdir: //p' .git | tr -d '\r')
    GIT_DIR=$(wslpath -u "$gitdir") GIT_WORK_TREE=$PWD
    export GIT_DIR GIT_WORK_TREE
fi
git rev-parse --git-dir >/dev/null 2>&1 || { echo "git cannot read this checkout, so the build would miss the rebuild cache." >&2; exit 1; }

if [ "${1:-}" = --packages ] && [ -z "${ONYZ_ONLY+set}" ] && [ "${ONYZ_ALL:-}" != 1 ]; then
    base=$(git merge-base HEAD origin/main 2>/dev/null || git merge-base HEAD main)
    # branding/ is copied into onyz-branding when it builds, and Settings'
    # list of pages into onyz-help.
    ONYZ_ONLY=$({ git diff --name-only "$base" -- packages branding; git ls-files --others --exclude-standard -- packages branding; } |
        awk -F/ '$NF == "Pages.js" { print "onyz-help" } $1 == "branding" { print "onyz-branding"; next } NF > 2 { print $2 }' | sort -u | tr '\n' ' ')
    ONYZ_ONLY=${ONYZ_ONLY% }
    export ONYZ_ONLY
    if [ -z "$ONYZ_ONLY" ]; then
        echo "No Onyz OS package differs from main here, so there is nothing to build."
        echo "Name packages with ONYZ_ONLY=\"onyz-mail ...\", or set ONYZ_ALL=1 for every package."
        exit 0
    fi
    echo "Building only what changed from main: $ONYZ_ONLY"
fi
if [ "${ONYZ_ALL:-}" = 1 ]; then unset ONYZ_ONLY; fi

# One cache for every build on this PC: the Debian packages Onyz OS patches
# (Calamares, KDE libraries) take many minutes to compile and are kept there by
# recipe, so a cache per worktree compiled them again for every agent. A path
# (CI's directory) is still honoured.
cache=${ONYZ_CACHE:-onyz-cache}
case "$cache" in
    /*|./*|[A-Za-z]:*) ;;
    *) [ "$cache" = onyz-cache ] || echo "Using the shared onyz-cache volume, not $cache"; cache=onyz-cache ;;
esac

docker build -t onyz-builder build
mkdir -p out

# How many commits changed each set of patches Onyz OS applies to a Debian
# package, for the +wildosN version of the rebuild (onyz_suffix in
# build/build.sh). Counted here because the builder has no git.
patch_counts=
for dir in build/patches/*/; do
    n=$(git rev-list --count HEAD -- "$dir") || { echo "Could not count the commits in $dir" >&2; exit 1; }
    patch_counts="$patch_counts $(basename "$dir")=$n"
done

# A volume name passes as it is; a directory is mounted by its full path.
rebuilds=${ONYZ_REBUILDS:-onyz-rebuilds}
case "$rebuilds" in
    /*|./*) mkdir -p "$rebuilds" && rebuilds=$(cd "$rebuilds" && pwd) ;;
esac
if [ "${1:-}" = --fetch-rebuilds ] || [ -n "${ONYZ_REBUILDS_FROM:-}" ]; then
    docker run --rm \
        -e ONYZ_PATCH_COUNTS="$patch_counts" \
        -e ONYZ_REBUILDS_FROM \
        -e ONYZ_REBUILDS_PRUNE \
        -e GITHUB_ACTIONS \
        -v "$PWD":/src:ro \
        -v "$rebuilds":/rebuilds \
        onyz-builder bash /src/tools/fetch-rebuilds.sh
    if [ "${1:-}" = --fetch-rebuilds ]; then exit 0; fi
fi

# Never --privileged: that hands the container this PC's own devices, screens
# and disks included, and the right to restart it. Compiling needs nothing.
# An image needs to mount things inside its own root filesystem, which is
# what SYS_ADMIN is for; its /dev is still the container's own.
rights=()
if [ "${1:-}" != --packages ]; then
    rights=(--cap-add SYS_ADMIN --security-opt apparmor=unconfined)
fi
# A game started while this builds gets the processor: nice doesn't reach a
# container, so the build is held to a few cores until the game closes.
name=onyz-build-$$
cores=$(nproc)
(
    slow=
    while sleep 5; do
        if game_running; then
            [ -n "$slow" ] || { docker update --cpus 3 "$name" >/dev/null 2>&1 && slow=1; }
        elif [ -n "$slow" ]; then
            docker update --cpus "$cores" "$name" >/dev/null 2>&1 && slow=
        fi
    done
) &
watcher=$!
trap 'kill "$watcher" 2>/dev/null || true' EXIT
# What tells Telegram which app Messages is. It is kept off this repository;
# a build without it makes a package that says Telegram is unavailable.
if [ -z "${ONYZ_CHAT_API_ID:-}" ] && [ -r "$HOME/.secrets/onyz-telegram.env" ]; then
    set -a; . "$HOME/.secrets/onyz-telegram.env"; set +a
fi
export ONYZ_CHAT_API_ID ONYZ_CHAT_API_HASH
docker run --rm --name "$name" ${rights[@]+"${rights[@]}"} \
    --memory "${ONYZ_BUILD_MEMORY:-10g}" --memory-swap "${ONYZ_BUILD_MEMORY:-10g}" \
    -e ONYZ_REVISION="${ONYZ_REVISION:-}" \
    -e ONYZ_PATCH_COUNTS="$patch_counts" \
    -e ONYZ_ONLY \
    -e ONYZ_CHAT_API_ID \
    -e ONYZ_CHAT_API_HASH \
    -e ONYZ_PUBLISH \
    -e ONYZ_PACKAGES_FROM \
    -e ONYZ_PACKAGES_CHANNEL \
    -e ONYZ_BUILD_SLOTS     -e ONYZ_UPDATES_KEY \
    -e ONYZ_CHECKOUT="$PWD" \
    -v "$PWD":/src:ro \
    -v "$PWD/out":/out \
    -v "${ONYZ_WORK:-onyz-work}":/work \
    -v "$cache":/cache \
    -v "$rebuilds":/rebuilds \
    -v onyz-ccache:/ccache \
    onyz-builder bash /src/build/build.sh "$@"

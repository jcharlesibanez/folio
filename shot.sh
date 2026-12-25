#!/usr/bin/env bash
# dev helper: [PDF=path] ./shot.sh spec...   Each spec renders in its own process, one at a time, since each needs a lot of graphics memory.
export QT_FORCE_STDERR_LOGGING=1
export here=$(dirname "$(readlink -f "$0")")
export PDF=${PDF:-$HOME/Projects/living-music/web/static/pdf/conchordal_technote.pdf}
# ONE=1: all specs in one process, carrying on from each other (much quicker)
if [[ $ONE ]]; then
	args=(); for a in "$@"; do args+=(--shot "$a"); done
	"$here/run.sh" --warmup "${WARM:-1500}" "${args[@]}" "$PDF" 2>&1 | grep -vE "^  |^Input|host portal|FFmpeg version|^gpu"
	exit
fi
printf '%s\0' "$@" | xargs -0 -P 1 -I{} bash -c '"$here/run.sh" --warmup "${WARM:-1500}" --shot "$1" "$PDF" 2>&1 | grep -vE "^  |^Input|host portal|FFmpeg version|^gpu"' _ {}

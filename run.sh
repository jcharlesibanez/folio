#!/usr/bin/env bash
# Starts Folio, using the unpacked Quick 3D in .deps when the system package is not installed.
# Typed into a terminal, it closes that terminal once the desk is on screen.
here=$(dirname "$(readlink -f "$0")")
if [[ ! -e /usr/lib/libQt6Quick3D.so.6 ]]; then
	export LD_LIBRARY_PATH=$here/.deps/root/usr/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
	export QML_IMPORT_PATH=$here/.deps/root/usr/lib/qt6/qml${QML_IMPORT_PATH:+:$QML_IMPORT_PATH}
fi

# Only a shell somebody is typing in: it leads its session and sits on this terminal. Not scripts, not ssh, not --options.
read -r sid comm < <(ps -o sid=,comm= -p $PPID)
if [[ ! -t 0 || ! -t 2 || $1 == -* || -n $SSH_CONNECTION || $sid != "$PPID" || ! $comm =~ ^-?(bash|zsh|fish)$ ]]; then
	exec "$here/folio" "$@"
fi

# In a session of its own, Folio lives on without the terminal. It says "ready" once it has drawn the desk.
read -r word < <(FOLIO_READY=1 exec setsid "$here/folio" "$@" </dev/null)
[[ $word == ready ]] || { wait $!; exit; }                     # something went wrong: leave the message readable

busy=$(ps -o pid=,comm= --ppid $PPID | awk -v me=$$ '$1 != me { print $2 }' | sort -u | paste -sd' ')
if [[ -n $busy ]]; then
	echo "folio: left this terminal open, still running in it: $busy" >&2
	exit
fi
kill -HUP $PPID

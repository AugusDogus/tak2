#!/bin/sh
# tak2 [OPTIONS]: starts Tak 2 (installed or staged by build.sh; the game's files lie beside this script).
#   --disc PATH/TO/Tak2.iso   use this disc image from now on (when the old one was moved or deleted)
#   --verbose                 write the log to the terminal instead of the log file
#   --fullscreen, --no-fmv    start in full screen; skip the movies
# Other options go to the game (runtime/README.md). Settings: ~/.config/tak2/tak2.conf. Memory card, save states and the log: ~/.local/share/tak2.
app=$(dirname "$(readlink -f "$0")")
data=${XDG_DATA_HOME:-$HOME/.local/share}/tak2
conf=${XDG_CONFIG_HOME:-$HOME/.config}/tak2/tak2.conf
say() { echo "tak2: $*" >&2; }

verbose=
for o in "$@"; do   # --verbose is this script's own option, the others go on to the game
    shift
    case "$o" in
        -h|--help) sed -n '2,/^[^#]/s/^# \{0,1\}//p' "$0"; exit 0;;
        --verbose) verbose=1;;
        *) set -- "$@" "$o";;
    esac
done
for f in tak2-game main.dol env/funcs.tsv; do
    [ -e "$app/$f" ] || { say "$app/$f is missing. Run build.sh again."; exit 1; }
done
mkdir -p "$data/card" "$data/states" "$(dirname "$conf")" || { say "cannot create the folders for saves and settings ($data, $(dirname "$conf"))."; exit 1; }

# two games on one memory card would overwrite each other's saves
exec 9> "$data/lock"
if command -v flock > /dev/null && ! flock -n 9; then say "the game is already running."; exit 1; fi

# the game skips its movies when no ffmpeg can decode them ("movies = off" in the settings turns them off for good)
movies=
ff=${TAK2_FFMPEG:-$(command -v ffmpeg)}
if [ -z "$ff" ] || ! "$ff" -hide_banner -decoders 2> /dev/null < /dev/null | grep -q binkvideo; then
    say "no ffmpeg with the Bink decoder found: the movies are skipped."; movies=--no-fmv
fi

[ -t 2 ] && export TAK2_NO_BOX=1   # started from a terminal: errors are shown there, not in a message window
export TAK2_STATE_DIR="$data/states" TAK2_LOG_FILE="$data/tak2.log"
set -- --config "$conf" --dol "$app/main.dol" --env "$app/env" --iso "$app/game.iso" --window --card --card-dir "$data/card" $movies "$@"
[ -n "$verbose" ] && exec "$app/tak2-game" "$@"
"$app/tak2-game" "$@" > "$TAK2_LOG_FILE" 2>&1 &
game=$!
trap 'kill -TERM $game 2> /dev/null' INT TERM HUP
wait $game; code=$?
while kill -0 $game 2> /dev/null; do wait $game; code=$?; done   # a signal ends the first wait before the game has closed
[ $code = 0 ] && exit 0
grep '^tak2: ' "$TAK2_LOG_FILE" >&2 || say "the game ended with an error (code $code). Log: $TAK2_LOG_FILE"
exit $code

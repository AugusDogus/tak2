# routes.sh: route_cmd NAME sets CMD (game arguments), HARD (watchdog seconds) and FASTENV for one verify route. Sourced by verify_states3.sh.
route_cmd() {
  n=$1; S=${VERIFY_STATE_SECS:-420}; HARD=$((S + 300)); FASTENV=""
  MM="--seconds $S --frames 30000 --verify-overrides --no-card --load-state build/port/states/main_menu.t2state"
  case $n in
    tape) CMD="--card --seconds ${VERIFY_TAPE_SECS:-2700} --frames 24120 --verify-overrides --replay docs/port/tapes/session_run1.t2rec"; HARD=$((${VERIFY_TAPE_SECS:-2700} + 900)) ;;
    tape2) CMD="--card --seconds ${VERIFY_TAPE_SECS:-2700} --frames 30000 --verify-overrides --replay build/port/session_run2.t2rec"; HARD=$((${VERIFY_TAPE_SECS:-2700} + 900)) ;;
    tape3) CMD="--card --seconds ${VERIFY_TAPE_SECS:-2700} --frames 7400 --verify-overrides --replay docs/port/tapes/gate_route_qclock.t2rec"; FASTENV="TAK2_QUERY_CLOCK=1"; HARD=$((${VERIFY_TAPE_SECS:-2700} + 900)) ;;   # the gate route (opening to the first dream world), recorded with the query clock
    tape4) CMD="--card --seconds ${VERIFY_TAPE_SECS:-2700} --frames 15000 --verify-overrides --replay build/port/routetape_long/route15000.t2rec"; FASTENV="TAK2_QUERY_CLOCK=1"; HARD=$((${VERIFY_TAPE_SECS:-2700} + 900)) ;;   # the long gate route (allon's opening input)
    dream_start|first_world) CMD="--seconds $S --frames 20000 --verify-overrides --load-state build/port/states/$n.t2state --press 3200:A:4 --press 3600:A:4" ;;
    menu_extras*) CMD="$MM --press 1500:DOWN:4 --press 1800:A:4"; FASTENV="TAK2_FUZZ=${n#menu_extras}:2400" ;;
    menu_dinky*) CMD="$MM --press 1500:DOWN:4 --press 1650:DOWN:4 --press 1900:A:4"; FASTENV="TAK2_FUZZ=${n#menu_dinky}:2500" ;;
    menu_options*) CMD="$MM --press 1500:DOWN:4 --press 1650:DOWN:4 --press 1800:RIGHT:4 --press 2000:A:4"; FASTENV="TAK2_FUZZ=${n#menu_options}:2600" ;;
    menu_fuzz*) CMD="$MM"; FASTENV="TAK2_FUZZ=${n#menu_fuzz}:1450" ;;
    L_*) CMD="--seconds $S --frames 9000 --fast-clock --verify-overrides --load-state build/port/states/$n.t2state"; FASTENV="TAK2_FUZZ=${VERIFY_FUZZ_SEED:-3}:3320 TAK2_FAST_CLOCK=1" ;;
    *) return 1 ;;
  esac
  return 0
}

#!/usr/bin/env python3
# release_notes.py CANDIDATE_DIR RESULT_JSON GATE_TXT: writes build/port/stable/RELEASE.md from a passed gate run: what was tested, every warning as a
# known issue, what was not tested, where saves live, save-state status.
import sys, json, subprocess, hashlib, time
cand, resj, gatetxt = sys.argv[1:4]
res = json.load(open(resj))
commit = subprocess.run(['git', 'rev-parse', '--short', 'HEAD'], capture_output=True, text=True).stdout.strip()
sha = hashlib.sha1(open(cand + '/tak2', 'rb').read()).hexdigest()[:12]
nov = sum(1 for l in open(cand + '/runtime/overrides_enabled.txt') if l.strip())
cfgs = list(res.keys())
print('# Release %s' % time.strftime('%Y-%m-%d %H:%M'))
print()
print('commit %s, binary sha1 %s, %d native overrides in the shipped list (NOT enabled: the gate and the launcher run with overrides OFF)' % (commit, sha, nov))
print()
print('## What was tested')
print('Configuration: %s = 4:3 picture, memory card ON (an empty card folder), native overrides OFF, real-clock pacing, human-speed inputs, boot through the first dream world, then a save state round trip and a memory-card save (%d frames).' % (', '.join(cfgs), 17000))
print('Audio measured through the real output device (muted). Movies decoded by the bundled ffmpeg.')
print()
print('## Blocking checks (all must pass to publish)')
print('| check | result | measured |'); print('|---|---|---|')
warn = []
BLOCKING = ['no_halt', 'title_music', 'logo_fmvs', 'intro_fmv', 'intro_picture', 'logo_pictures', 'tutorial_voice', 'tutorial_enemies', 'tutorial_fight', 'cutscenes_full', 'control_returned', 'ax_rate', 'audio_ring', 'picture_clean', 'state_roundtrip', 'card_roundtrip']
for cfg in cfgs:
    for k in BLOCKING:
        v = res[cfg].get(k, {'ok': False, 'text': 'not measured', 'blocking': True})
        print('| %s | %s | %s |' % (k, 'PASS' if v['ok'] else 'FAIL', v['text'].replace('|', '/')))
    for k, v in res[cfg].items():
        if not v['blocking'] and not v['ok']: warn.append((k, v['text']))
print()
print('## Known issues')
card = [res[cfg].get('card_roundtrip', {'ok': False, 'text': 'not measured'}) for cfg in cfgs]
if card and not card[0]['ok']: print('- **saving to memory card: not working yet**: the game writes the save (Pause > Save Game > slot > Yes reaches CARDCreate/CARDWrite) but the card image is not flushed to disk, so nothing survives the run (card_roundtrip %s). Published on the user\'s decision; the card is the next job.' % card[0]['text'])
if warn:
    for k, t in warn: print('- **%s**: %s' % (k, t.replace('|', '/')))
else: print('- none')
print()
print('## Not tested')
print('- 16:9 picture (widescreen composites, transitions), memory card OFF, native overrides ON (known halt at 801BA0F0 with the full list), anything after the first dream world, the Dinky Games, Options, Extras.')
print('- Sound was measured, not heard: ring under/overruns, AX rate and dialogue waveform matches are the evidence.')
print()
print('## Saves')
print('- Memory card: the game saves through the SDK CARD calls to a card folder. Default location when the launcher passes no --card-dir: ~/Library/Application Support/Tak2/card (macOS) or ~/.local/share/tak2/card; it survives rebuilding or moving the launcher. card_roundtrip in the table is the proof that a save written by one run is loaded by a fresh launch.')
print('- Save states: F5 saves the current slot, F8 loads it, F6/F7 select the slot (1-8); an on-screen message confirms. Files: ~/Library/Application Support/Tak2/states/slotN.t2s (macOS) or ~/.local/share/tak2/states. state_roundtrip in the table is the proof (save in the first dream world, play, load: same position/level/picture, audio still playing, 30 s clean; plus a fresh launch from the file). Load does not restore the music stream position (the game restarts it at the next cue).')
print('- Picture: windowed play renders at the window\'s full resolution with 4x MSAA and 16x anisotropic filtering (`--scale N` sets the internal resolution to N x 640x480 instead, `--msaa`/`--aniso` override the rest). F9 or Cmd+G flips between that enhanced picture and the original look (640x480 internal, the game\'s own texture filtering) for a quick comparison; MSAA stays as launched. Offscreen test runs use MSAA 1 and the game\'s own texture filtering.')
print()
print('## History')
print('- The hint-hiding (fn_800557AC) hack tried for a false-alarm banner check was reverted; banner_gone was removed from the gate and no game or runtime behaviour was changed for it.')
print('- Audio: AX runs on the wall clock (ticks delivered inside long frames like the AI DMA interrupt); the EFB persists between frames as on hardware; each dialogue line is verified by waveform correlation with its .dsp file; the movie player got Aurora GXInit (its TEV/texture state used to land in register 0, so the intro rendered white after the dream level).')
print()
print('## Gate output')
print('```'); print(open(gatetxt).read().rstrip()); print('```')

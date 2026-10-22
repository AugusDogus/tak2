#!/usr/bin/env python3
# voice_match.py WAV DSP T0 [T1] : does the dialogue line DSP (Nintendo DSP-ADPCM, as on the disc) play in the recording WAV between T0 and T1 seconds?
# Prints the best normalised cross-correlation of 5-band log-energy envelopes (20 ms frames) and the lag at which it occurs. A line that plays
# scores ~0.6-0.9 over the game's music; one that never plays scores below ~0.3. Used by release_gate.py (tutorial_voice, cutscene_audio).
import sys, struct, wave
import numpy as np

def decode_dsp(path):
    b = open(path, 'rb').read()
    n, nib, rate = struct.unpack('>III', b[:12])
    coef = struct.unpack('>16h', b[0x1c:0x3c])
    import os
    if os.environ.get('VM_COEF'): coef = struct.unpack('>16h', open(os.environ['VM_COEF'], 'rb').read()[0x1c:0x3c])   # decode with another line's coefficients (stale-coefficient test)
    out = np.zeros(n + 14, np.int32); h1 = h2 = 0; k = 0
    d = b[0x60:]
    for f in range(0, len(d) - 7, 8):
        if k >= n: break
        hdr = d[f]; scale = 1 << (hdr & 0xf); c1 = coef[2 * (hdr >> 4)]; c2 = coef[2 * (hdr >> 4) + 1]
        for i in range(14):
            v = d[f + 1 + (i >> 1)]; nb = (v >> 4) if (i & 1) == 0 else (v & 0xf)
            if nb >= 8: nb -= 16
            s = (((nb * scale) << 11) + 1024 + c1 * h1 + c2 * h2) >> 11
            s = max(-32768, min(32767, s)); out[k] = s; k += 1; h2 = h1; h1 = s
    y = out[:n].astype(np.float32)
    # trim the silent lead-in/out (hello.dsp starts with 9 s of silence): keep from the first to the last 10 ms frame above 1% of the peak
    e = np.abs(y); pk = e.max() + 1e-6; h = max(rate // 100, 1); nf = len(y) // h
    fe = e[:nf * h].reshape(nf, h).max(1); on = np.nonzero(fe > 0.01 * pk)[0]
    if len(on): y = y[max(on[0] - 5, 0) * h:min(on[-1] + 6, nf) * h]
    return y, rate

BANDS = [(300, 600), (600, 1000), (1000, 1500), (1500, 2200), (2200, 3400)]
def envelope(x, sr, hop=0.010, win=0.020):
    h = int(sr * hop); w = int(sr * win); nfr = max((len(x) - w) // h, 1)
    fr = np.fft.rfftfreq(w, 1.0 / sr); hw = np.hanning(w)
    sel = [(fr >= lo) & (fr < hi) for lo, hi in BANDS]
    e = np.zeros((nfr, len(BANDS)), np.float32)
    for i in range(nfr):
        p = np.abs(np.fft.rfft(x[i * h:i * h + w] * hw)) ** 2
        for j, s in enumerate(sel): e[i, j] = np.log(p[s].sum() + 1e3)
    e -= e.mean(1, keepdims=True)   # spectral shape per frame (level independent)
    e -= e.mean(0, keepdims=True)
    return e

def match(wav, dsp, t0, t1=None, head=None):
    w = wave.open(wav, 'rb'); sr = w.getframerate(); ch = w.getnchannels(); n = w.getnframes()
    ref, rr = decode_dsp(dsp)
    if head: ref = ref[:int(head * rr)]   # only the first HEAD seconds of the line (was it cut short?)
    dur = len(ref) / rr
    if t1 is None: t1 = t0 + 30
    a0 = int(max(t0, 0) * sr); a1 = min(int((t1 + dur) * sr), n)
    w.setpos(a0); x = np.frombuffer(w.readframes(a1 - a0), np.int16).reshape(-1, ch).mean(1).astype(np.float32)
    er = envelope(ref, rr); ex = envelope(x, sr)
    if len(ex) <= len(er): return 0.0, 0.0, 0.0, dur
    er_n = er / (np.linalg.norm(er) + 1e-6)
    best = (0.0, 0.0)
    L = len(er)
    # sliding normalised correlation, 10 ms steps
    norms = np.sqrt(np.convolve((ex ** 2).sum(1), np.ones(L), 'valid')) + 1e-6
    corr = np.zeros(len(ex) - L + 1, np.float32)
    for j in range(er.shape[1]): corr += np.correlate(ex[:, j], er_n[:, j], 'valid')
    corr /= norms
    i = int(np.argmax(corr)); best = (float(corr[i]), t0 + i * 0.010)
    # waveform level over the whole window: the game plays the line's samples through AX (resampled to 32 kHz), so a true play gives a sharp
    # peak of the band-passed, normalised cross-correlation (0.9-1.0 seen; music alone stays below 0.15). FFT correlation, running-energy normalised.
    def bp(sig, rate_):
        f = np.fft.rfft(sig); fr = np.fft.rfftfreq(len(sig), 1.0 / rate_); f[(fr < 300) | (fr > 3400)] = 0; return np.fft.irfft(f, len(sig)).astype(np.float32)
    refr = np.interp(np.arange(0, len(ref) / rr, 1.0 / sr), np.arange(len(ref)) / rr, ref).astype(np.float32)
    refb = bp(refr, sr); refb /= np.linalg.norm(refb) + 1e-6
    seg = bp(x, sr); L = len(refb); wbest = (0.0, best[1])
    if len(seg) > L:
        N = 1 << int(np.ceil(np.log2(len(seg) + L)))
        cc = np.fft.irfft(np.fft.rfft(seg, N) * np.conj(np.fft.rfft(refb, N)), N)[:len(seg) - L + 1]
        cs = np.concatenate(([0.0], np.cumsum(seg.astype(np.float64) ** 2))); nn = np.sqrt(np.maximum(cs[L:] - cs[:len(seg) - L + 1], 0)) + 1e-6
        cc = cc / nn; k = int(np.argmax(cc)); wbest = (float(cc[k]), t0 + k / sr)
    return best[0], wbest[0], wbest[1], dur

if __name__ == '__main__':
    wav, dsp, t0 = sys.argv[1], sys.argv[2], float(sys.argv[3]); t1 = float(sys.argv[4]) if len(sys.argv) > 4 and sys.argv[4] != '-' else None
    head = float(sys.argv[5]) if len(sys.argv) > 5 else None
    c, cw, at, dur = match(wav, dsp, t0, t1, head)
    print('%s: envelope ncc %.2f, waveform ncc %.2f at %.3f s (line %.1f s long, window from %.1f s)' % (dsp.split('/')[-1], c, cw, at, dur, t0))

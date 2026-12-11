// RCAudioFx: page-level chiptune bitcrusher for the web client (NOT 2008 engine code, nothing here exists in the
// original client). It is not a dynamics compressor: the slider decimates the sample rate, drives the signal toward
// a pulse/square wave and reduces bit depth, the way retro consoles (Game Boy / NES) chewed up samples.
// The browser FMOD layer (BrowserFmodCompat.cpp) connects every channel to one WebAudio destination, so a script
// processor inserted in front of that destination processes all game audio (and the Dreamscape player).
(function () {
  'use strict';
  const S = { value: 0, chains: new Map() };   // AudioContext -> ScriptProcessorNode

  // Three stages in series: sample-rate reduction (sample-and-hold decimation), a soft pulse/square waveshape
  // (tanh drive), and resolution reduction (quantize to 2^bits levels). 0 = off (fully transparent), 100 =
  // retro-console sample quality taken to its extreme. The squared curve maps the slider to 16->1 bits (just 2
  // levels at the top; quiet audio may quantize away there, which is acceptable at the extreme end), full rate
  // -> 1/32 rate and drive 1->12, so the drive stage still pushes low-bit signals to the rails before quantization.
  // The shaped signal is blended in by the same squared curve so low/mid settings stay near the dry signal.
  const params = (v) => {
    const e = Math.pow(Math.max(0, Math.min(100, +v || 0)) / 100, 2);
    return { e, rate: Math.pow(1 / 32, e), bits: 16 - 15 * e, drive: 1 + 11 * e };
  };

  function processor(ctx) {
    const node = ctx.createScriptProcessor(4096, 2, 2);
    const st = { held: [0, 0], phase: 1 };   // phase starts full so the first sample latches immediately
    node.onaudioprocess = (e) => {
      const inp = e.inputBuffer, out = e.outputBuffer, n = inp.length;
      const inCh = Math.min(inp.numberOfChannels, 2), outCh = out.numberOfChannels;
      const src = [], dst = [];
      for (let ch = 0; ch < inCh; ch++) src.push(inp.getChannelData(ch));
      for (let ch = 0; ch < outCh; ch++) dst.push(out.getChannelData(ch));
      if (!(+S.value > 0)) {   // 0 = off: copy the input untouched, keeping held/phase fresh for when it engages
        for (let ch = 0; ch < outCh; ch++) dst[ch].set(src[ch < inCh ? ch : 0]);
        for (let ch = 0; ch < inCh; ch++) st.held[ch] = src[ch][n - 1];
        st.phase = 1;
        return;
      }
      const p = params(S.value), steps = Math.pow(2, p.bits), top = Math.tanh(p.drive);
      for (let i = 0; i < n; i++) {
        st.phase += p.rate;   // sample-and-hold: latch the input once per 1/rate samples, hold it in between
        if (st.phase >= 1) { st.phase -= 1; for (let ch = 0; ch < inCh; ch++) st.held[ch] = src[ch][i]; }
        for (let ch = 0; ch < outCh; ch++) {
          const h = ch < inCh ? st.held[ch] : st.held[0];
          const driven = Math.tanh(p.drive * h) / top;   // unity-peak square shaping, blended in by e
          const shaped = Math.max(-1, Math.min(1, h + p.e * (driven - h)));
          dst[ch][i] = Math.round((shaped + 1) / 2 * (steps - 1)) / (steps - 1) * 2 - 1;   // bit-depth reduction
        }
      }
    };
    return node;
  }

  if (typeof AudioNode !== 'undefined') {
    const nativeConnect = AudioNode.prototype.connect;
    AudioNode.prototype.connect = function (dest, ...rest) {
      // Anything that reaches a WebAudio destination goes through that context's crusher instead: the engine's FMOD
      // channels and the Dreamscape player both do this, so the slider affects all of them.
      if (dest && dest.context && this.context === dest.context && dest === dest.context.destination) {
        const ctx = this.context;
        let chain = S.chains.get(ctx);
        if (!chain) {
          chain = processor(ctx);
          nativeConnect.call(chain, ctx.destination);
          S.chains.set(ctx, chain);
        }
        if (this !== chain) dest = chain;
      }
      return nativeConnect.call(this, dest, ...rest);
    };
  }

  // Dreamscape player: one looped <audio> element at 20% volume, routed through the crusher (Settings > Experimental
  // graphics > JPEG > Play Dreamscape). It reuses the game's WebAudio context when the FMOD layer made one.
  const DREAM = { el: null, src: null, ctx: null };
  const gameCtx = () => (window.__mod && window.__mod.rbxfm && window.__mod.rbxfm.ctx)
    || (window.Module && window.Module.rbxfm && window.Module.rbxfm.ctx) || null;
  function toggleDreamscape() {
    if (!DREAM.el) {
      DREAM.el = new Audio('dreamscape.mp3');
      DREAM.el.loop = true;
      DREAM.el.preload = 'auto';
      DREAM.el.volume = 0.2;
    }
    const el = DREAM.el;
    if (!el.paused) { el.pause(); return false; }
    try {
      const ctx = gameCtx() || (DREAM.ctx = DREAM.ctx || new (window.AudioContext || window.webkitAudioContext)());
      if (!DREAM.src) { DREAM.src = ctx.createMediaElementSource(el); DREAM.src.connect(ctx.destination); }
      if (ctx.state === 'suspended') ctx.resume();
    } catch (e) { /* routing failed: still play the song directly */ }
    el.play();
    return true;
  }

  window.RCAudioFx = { configure(v) { S.value = +v || 0; }, toggleDreamscape };
})();

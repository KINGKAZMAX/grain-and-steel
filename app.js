// GRAIN & STEEL v4 — Epoch 2089
// 8192x6144 Continental Mega-Worlds, 512x288 Panoramic Viewport, 10x10 Refined CJK Font,
// School/City/Village/Oasis, Living Humans & Traffic, Rain/Snow/Storm Lightning,
// 18-Part Jet/Tank Transformation, Red Alert Right Sidebar w/ Click-on-Radar Quick-Jump, 6-Nation BGM!
(() => {
  const canvas = document.getElementById('game');
  const ctx = canvas.getContext('2d', { alpha: false, desynchronized: true });
  const loadEl = document.getElementById('loading');
  const loadStatus = document.getElementById('load-status');
  const audioBanner = document.getElementById('audio-banner');
  const topbar = document.getElementById('topbar');
  const selMap = document.getElementById('tb-map');
  const selMech = document.getElementById('tb-mech');
  const deckMaps = document.getElementById('deck-maps');
  const deckMechs = document.getElementById('deck-mechs');

  const isTouchDevice = ('ontouchstart' in window) || (navigator.maxTouchPoints > 0) || window.matchMedia('(pointer: coarse)').matches;
  if (isTouchDevice) document.body.classList.add('touch-on');

  const UI_TEXT = {
    0: { // Traditional Chinese (LANG_ZH)
      title: '麥浪鐵甲 · GRAIN & STEEL — 紀元2089紅警全景變形機甲戰',
      menu: '選單',
      langBtn: '繁/EN',
      xform: ['變形', '戰機', '坦克'],
      wth: ['晴朗', '降雨', '降雪', '雷暴'],
      tod: ['晴日', '黃昏', '夜戰'],
      ai: 'AI',
      sfx: '音效',
      bgm: '配樂',
      touch: '觸控',
      shot: '截圖',
      fs: '全螢幕',
      hint: 'WASD 移動 · 左鍵開火 · 右鍵副武 · F 變形(戰機/坦克) · V 雨雪雷暴 · T 晝夜 · 1-6 機甲 · L 繁/英 · 點擊右側紅警雷達可瞬間空降各區',
      audioBanner: '🔊 點擊螢幕任意位置開啟即時合成雨雪雷鳴、變形音效與六國配樂',
      move: '移動', fire: '主炮', msl: '副武', fly: '懸停', xformLbl: '變形', pd: '近防',
      maps: ['1 星野城鄉學園', '2 東境麥海農村', '3 北歐斷橋學鎮', '4 新太霓虹雷暴', '5 沙海烈日綠洲', '6 赤紅暴雪鋼城'],
      mapsShort: ['星野學園', '東境農村', '北歐雨橋', '新太雷暴', '沙海綠洲', '赤紅暴雪'],
      deckMapHdr: '六大大陸級戰區（8192×6144）',
      deckMechHdr: '六國可變形機甲（戰機 / 坦克）',
      deckTip: '點擊右側雷達瞬間空降各區 · 點擊圖示一鍵變形/切天氣',
      mechs: [
        '1 東境·蒼穹07[戰機]',
        '2 北歐·鐵砧IV[坦克]',
        '3 新太·赤隼IX[戰機]',
        '4 沙海·烈陽V[戰機]',
        '5 歐盟·聖騎12[坦克]',
        '6 赤紅·雷錘8[坦克]'
      ],
      mechsShort: ['蒼穹07', '鐵砧IV', '赤隼IX', '烈陽V', '聖騎12', '雷錘8']
    },
    1: { // English (LANG_EN)
      title: 'GRAIN & STEEL — Epoch 2089 Red Alert Voxel Transform Mech War',
      menu: 'MENU',
      langBtn: 'EN/繁',
      xform: ['XFORM', 'JET', 'TANK'],
      wth: ['CLEAR', 'RAIN', 'SNOW', 'STORM'],
      tod: ['DAY', 'DUSK', 'NIGHT'],
      ai: 'AI',
      sfx: 'SFX',
      bgm: 'BGM',
      touch: 'TOUCH',
      shot: 'SHOT',
      fs: 'FULL',
      hint: 'WASD Move · LMB Fire · RMB Alt · F Transform (Jet/Tank) · V Weather · T Day/Night · 1-6 Mechs · L ZH/EN · Click Radar to Quick-Jump!',
      audioBanner: '🔊 Tap anywhere to enable Real-Time Rain/Thunder/Transform SFX & 6-Nation BGM',
      move: 'MOVE', fire: 'FIRE', msl: 'ALT', fly: 'FLY', xformLbl: 'XFORM', pd: 'PD',
      maps: ['1 Grand City/School', '2 Eastern Village', '3 Nordic Rain Town', '4 Pacific Storm', '5 Sunsea Oasis', '6 Foundry Blizzard'],
      mapsShort: ['Grand', 'Eastern', 'Nordic', 'Pacific', 'Sunsea', 'Foundry'],
      deckMapHdr: '6 CONTINENTAL THEATERS (8192x6144)',
      deckMechHdr: '6 TRANSFORMING MECHS (JET / TANK)',
      deckTip: 'Tap Radar to jump anywhere on 8192x6144 map · Tap icons to Transform',
      mechs: [
        '1 VANGUARD [JET]',
        '2 ANVIL-IV [TANK]',
        '3 KESTREL [JET]',
        '4 SOLARIS [JET]',
        '5 PALADIN [TANK]',
        '6 KILN-8 [TANK]'
      ],
      mechsShort: ['VANG-07', 'ANVL-IV', 'KEST-IX', 'SOLAR-V', 'PAL-12', 'KILN-8']
    }
  };

  let mod = null;
  let fbImgData = null;
  let W = 512, H = 288;
  let audioCtx = null;
  let audioStarted = false;
  let hudHidden = false;
  let lastLangRendered = -1;

  // Input state
  const keys = Object.create(null);
  let aimSX = 150, aimSY = 108;
  let mouseL = 0, mouseR = 0;
  let joyX = 0, joyY = 0;
  let tFire = 0, tMsl = 0, tFly = 0;
  let pendingDash = 0, pendingPD = 0, pendingXform = 0;

  function unlockAudio() {
    if (!mod) return;
    if (!audioCtx) {
      const AC = window.AudioContext || window.webkitAudioContext;
      if (!AC) return;
      audioCtx = new AC({ latencyHint: 'interactive' });
      if (mod._web_set_audio_sr) mod._web_set_audio_sr(audioCtx.sampleRate);
      const bufSize = isTouchDevice ? 2048 : 1024;
      const proc = audioCtx.createScriptProcessor(bufSize, 0, 2);
      proc.onaudioprocess = (ev) => {
        const outL = ev.outputBuffer.getChannelData(0);
        const outR = ev.outputBuffer.getChannelData(1);
        const n = outL.length;
        if (!mod || !audioStarted) {
          outL.fill(0); outR.fill(0);
          return;
        }
        const ptr = mod._web_render_audio(n);
        const f32 = mod.HEAPF32;
        const base = ptr >> 2;
        for (let i = 0; i < n; i++) {
          outL[i] = f32[base + i * 2];
          outR[i] = f32[base + i * 2 + 1];
        }
      };
      proc.connect(audioCtx.destination);
      audioStarted = true;
    }
    if (audioCtx && audioCtx.state === 'suspended') audioCtx.resume().catch(() => {});
    audioBanner.classList.add('hidden');
  }

  function clientToCanvas(clientX, clientY) {
    const r = canvas.getBoundingClientRect();
    const sx = ((clientX - r.left) / Math.max(1, r.width)) * W;
    const sy = ((clientY - r.top) / Math.max(1, r.height)) * H;
    return [Math.max(0, Math.min(W - 1, sx)), Math.max(0, Math.min(H - 1, sy))];
  }

  function rebuildSelectOptions(lang) {
    const dict = UI_TEXT[lang] || UI_TEXT[0];
    selMap.innerHTML = '';
    dict.maps.forEach((label, idx) => {
      const opt = document.createElement('option');
      opt.value = String(idx);
      opt.textContent = label;
      selMap.appendChild(opt);
    });
    selMech.innerHTML = '';
    dict.mechs.forEach((label, idx) => {
      const opt = document.createElement('option');
      opt.value = String(idx);
      opt.textContent = label;
      selMech.appendChild(opt);
    });
    if (deckMaps) {
      deckMaps.innerHTML = '';
      dict.mapsShort.forEach((label, idx) => {
        const b = document.createElement('button');
        b.className = 'deck-pill';
        b.dataset.idx = String(idx);
        b.textContent = label;
        b.addEventListener('click', (e) => {
          e.stopPropagation(); unlockAudio();
          if (mod) { mod._web_cmd(17, idx); syncToolbarUI(); }
        });
        deckMaps.appendChild(b);
      });
    }
    if (deckMechs) {
      deckMechs.innerHTML = '';
      dict.mechsShort.forEach((label, idx) => {
        const b = document.createElement('button');
        b.className = 'deck-pill';
        b.dataset.idx = String(idx);
        b.textContent = label;
        b.addEventListener('click', (e) => {
          e.stopPropagation(); unlockAudio();
          if (mod) { mod._web_cmd(2, idx); syncToolbarUI(); }
        });
        deckMechs.appendChild(b);
      });
    }
    const mh = document.getElementById('deck-map-hdr'); if (mh) mh.textContent = dict.deckMapHdr;
    const ch = document.getElementById('deck-mech-hdr'); if (ch) ch.textContent = dict.deckMechHdr;
    const dt = document.getElementById('deck-tip'); if (dt) dt.textContent = dict.deckTip;
  }

  function syncToolbarUI() {
    if (!mod) return;
    const lang = mod._web_get_lang ? mod._web_get_lang() : 0;
    const dict = UI_TEXT[lang] || UI_TEXT[0];

    if (lang !== lastLangRendered) {
      lastLangRendered = lang;
      document.documentElement.lang = lang === 0 ? 'zh-Hant' : 'en';
      document.title = dict.title;
      rebuildSelectOptions(lang);
      document.getElementById('tb-menu').textContent = dict.menu;
      document.getElementById('tb-lang').textContent = dict.langBtn;
      document.getElementById('tb-ai').textContent = dict.ai;
      document.getElementById('tb-sfx').textContent = dict.sfx;
      document.getElementById('tb-bgm').textContent = dict.bgm;
      document.getElementById('tb-touch').textContent = dict.touch;
      document.getElementById('tb-shot').textContent = dict.shot;
      document.getElementById('tb-fs').textContent = dict.fs;
      document.getElementById('desktop-hint').textContent = dict.hint;
      audioBanner.textContent = dict.audioBanner;
      document.getElementById('lbl-move').textContent = dict.move;
      document.getElementById('lbl-fire').textContent = dict.fire;
      document.getElementById('lbl-msl').textContent = dict.msl;
      document.getElementById('lbl-fly').textContent = dict.fly;
      document.getElementById('lbl-xform').textContent = dict.xformLbl;
      document.getElementById('lbl-pd').textContent = dict.pd;
    }

    const ch = mod._web_get_chassis();
    if (selMech.value !== String(ch)) selMech.value = String(ch);
    if (deckMechs) {
      for (const b of deckMechs.children) b.classList.toggle('active', b.dataset.idx === String(ch));
    }

    const mp = mod._web_get_map ? mod._web_get_map() : 0;
    if (selMap.value !== String(mp)) selMap.value = String(mp);
    if (deckMaps) {
      for (const b of deckMaps.children) b.classList.toggle('active', b.dataset.idx === String(mp));
    }

    const tod = mod._web_get_tod();
    document.getElementById('tb-tod').textContent = dict.tod[tod] || dict.tod[0];

    const wth = mod._web_get_weather ? mod._web_get_weather() : 0;
    const wthBtn = document.getElementById('tb-wth');
    wthBtn.textContent = dict.wth[wth] || dict.wth[0];
    wthBtn.classList.toggle('active', wth > 0);

    const am = mod._web_get_altmode ? mod._web_get_altmode() : 0;
    const xfBtn = document.getElementById('tb-xform');
    xfBtn.textContent = dict.xform[am] || dict.xform[0];
    xfBtn.classList.toggle('active', am > 0);

    document.getElementById('tb-ai').classList.toggle('active', !!mod._web_get_ai());
    document.getElementById('tb-bgm').classList.toggle('active', !!mod._web_get_music());
    document.getElementById('tb-sfx').classList.toggle('active', !mod._web_get_muted());
    document.getElementById('tb-touch').classList.toggle('active', document.body.classList.contains('touch-on'));
  }

  function saveCrispScreenshot() {
    const off = document.createElement('canvas');
    off.width = W * 4; off.height = H * 4;
    const octx = off.getContext('2d');
    octx.imageSmoothingEnabled = false;
    octx.drawImage(canvas, 0, 0, off.width, off.height);
    const a = document.createElement('a');
    a.download = `grain_and_steel_${Date.now()}.png`;
    a.href = off.toDataURL('image/png');
    a.click();
  }

  // ---- Toolbar buttons & selects
  function bindBtn(id, fn) {
    const el = document.getElementById(id);
    if (!el) return;
    el.addEventListener('click', (e) => { e.stopPropagation(); unlockAudio(); fn(); syncToolbarUI(); });
  }
  bindBtn('tb-menu',  () => mod._web_cmd(11, 0));
  bindBtn('tb-xform', () => mod._web_cmd(20, 0));
  bindBtn('tb-wth',   () => mod._web_cmd(19, -1));
  bindBtn('tb-tod',   () => mod._web_cmd(3, 0));
  bindBtn('tb-lang',  () => mod._web_cmd(18, 0));
  bindBtn('tb-ai',    () => mod._web_cmd(5, 0));
  bindBtn('tb-sfx',   () => mod._web_cmd(7, 0));
  bindBtn('tb-bgm',   () => mod._web_cmd(6, 0));
  bindBtn('tb-touch', () => document.body.classList.toggle('touch-on'));
  bindBtn('tb-shot',  () => saveCrispScreenshot());
  bindBtn('tb-fs', () => {
    const el = document.documentElement;
    if (!document.fullscreenElement) (el.requestFullscreen || el.webkitRequestFullscreen || (() => {})).call(el);
    else (document.exitFullscreen || document.webkitExitFullscreen || (() => {})).call(document);
  });
  selMap.addEventListener('change', (e) => {
    e.stopPropagation(); unlockAudio();
    if (mod) { mod._web_cmd(17, parseInt(selMap.value, 10) || 0); syncToolbarUI(); }
    selMap.blur();
  });
  selMech.addEventListener('change', (e) => {
    e.stopPropagation(); unlockAudio();
    if (mod) { mod._web_cmd(2, parseInt(selMech.value, 10) || 0); syncToolbarUI(); }
    selMech.blur();
  });
  audioBanner.addEventListener('click', unlockAudio);

  // ---- Desktop Mouse & Canvas Touch (supports BOTH battlefield aiming AND Red Alert Sidebar direct clicks!)
  canvas.addEventListener('contextmenu', (e) => e.preventDefault());
  canvas.addEventListener('mousedown', (e) => {
    unlockAudio();
    const [sx, sy] = clientToCanvas(e.clientX, e.clientY);
    aimSX = sx; aimSY = sy;
    if (e.button === 0) {
      const st = mod ? mod._web_get_state() : 0;
      if (st === 0 || st === 3 || st === 4) {
        mod._web_cmd(12, ((sx | 0) << 16) | (sy | 0));
        syncToolbarUI();
      } else if (st === 1 && mod._web_click_sidebar && mod._web_click_sidebar(sx | 0, sy | 0)) {
        syncToolbarUI();
      } else {
        mouseL = 1;
      }
    } else if (e.button === 2) {
      mouseR = 1;
    }
  });
  window.addEventListener('mousemove', (e) => {
    const [sx, sy] = clientToCanvas(e.clientX, e.clientY);
    aimSX = sx; aimSY = sy;
  });
  window.addEventListener('mouseup', (e) => {
    if (e.button === 0) mouseL = 0;
    if (e.button === 2) mouseR = 0;
  });

  let aimTouchId = null;
  canvas.addEventListener('touchstart', (e) => {
    e.preventDefault();
    unlockAudio();
    for (const t of e.changedTouches) {
      const [sx, sy] = clientToCanvas(t.clientX, t.clientY);
      aimSX = sx; aimSY = sy;
      const st = mod ? mod._web_get_state() : 0;
      if (st === 0 || st === 3 || st === 4) {
        mod._web_cmd(12, ((sx | 0) << 16) | (sy | 0));
        syncToolbarUI();
      } else if (st === 1 && mod._web_click_sidebar && mod._web_click_sidebar(sx | 0, sy | 0)) {
        syncToolbarUI();
      } else if (aimTouchId === null) {
        aimTouchId = t.identifier;
        mouseL = 1;
      }
    }
  }, { passive: false });
  canvas.addEventListener('touchmove', (e) => {
    e.preventDefault();
    for (const t of e.changedTouches) {
      if (t.identifier === aimTouchId) {
        const [sx, sy] = clientToCanvas(t.clientX, t.clientY);
        aimSX = sx; aimSY = sy;
      }
    }
  }, { passive: false });
  function endAimTouch(e) {
    for (const t of e.changedTouches) {
      if (t.identifier === aimTouchId) { aimTouchId = null; mouseL = 0; }
    }
  }
  canvas.addEventListener('touchend', endAimTouch, { passive: false });
  canvas.addEventListener('touchcancel', endAimTouch, { passive: false });

  // ---- Desktop Keyboard Controls
  window.addEventListener('keydown', (e) => {
    if (['Space', 'ArrowUp', 'ArrowDown', 'ArrowLeft', 'ArrowRight', 'Tab'].includes(e.code)) e.preventDefault();
    unlockAudio();
    const first = !keys[e.code];
    keys[e.code] = true;
    if (!first || !mod) return;

    const st = mod._web_get_state();
    if (e.code >= 'Digit1' && e.code <= 'Digit6') {
      mod._web_cmd(2, parseInt(e.code.slice(5), 10) - 1);
      syncToolbarUI();
    } else if (e.code === 'KeyL') { mod._web_cmd(18, 0); syncToolbarUI(); }
    else if (e.code === 'KeyT')   { mod._web_cmd(3, 0); syncToolbarUI(); }
    else if (e.code === 'KeyV')   { mod._web_cmd(19, -1); syncToolbarUI(); }
    else if (e.code === 'KeyF' && st === 1) { pendingXform = 1; syncToolbarUI(); }
    else if (e.code === 'KeyO' || (e.code === 'KeyA' && e.altKey)) { mod._web_cmd(5, 0); syncToolbarUI(); }
    else if (e.code === 'KeyB')   { mod._web_cmd(6, 0); syncToolbarUI(); }
    else if (e.code === 'KeyH')   { hudHidden = !hudHidden; topbar.classList.toggle('hidden', hudHidden); mod._web_cmd(8, 0); }
    else if (e.code === 'F12')    { saveCrispScreenshot(); }
    else if (e.code >= 'F1' && e.code <= 'F6') { e.preventDefault(); mod._web_cmd(17, parseInt(e.code.slice(1), 10) - 1); syncToolbarUI(); }
    else if (st === 0) {
      if (e.code === 'ArrowUp' || e.code === 'KeyW') mod._web_cmd(15, -1);
      else if (e.code === 'ArrowDown' || e.code === 'KeyS') mod._web_cmd(15, 1);
      else if (e.code === 'Enter' || e.code === 'Space') { mod._web_cmd(16, 0); syncToolbarUI(); }
    } else if (st === 1) {
      if (e.code === 'ShiftLeft' || e.code === 'ShiftRight') pendingDash = 1;
      else if (e.code === 'KeyE' || e.code === 'KeyQ') pendingPD = 1;
      else if (e.code === 'Escape' || e.code === 'KeyP') mod._web_cmd(9, 0);
      else if (e.code === 'KeyG') mod._web_cmd(14, 0);
    } else if (st === 2) {
      if (e.code === 'Escape' || e.code === 'KeyP') mod._web_cmd(9, 0);
      else if (e.code === 'KeyR') mod._web_cmd(10, 0);
      else if (e.code === 'KeyM') { mod._web_cmd(11, 0); syncToolbarUI(); }
    } else if (st === 3 || st === 4) {
      if (e.code === 'Enter') { mod._web_cmd(13, 0); syncToolbarUI(); }
      else if (e.code === 'KeyR') mod._web_cmd(10, 0);
      else if (e.code === 'KeyM' || e.code === 'Escape') { mod._web_cmd(11, 0); syncToolbarUI(); }
    }
  });
  window.addEventListener('keyup', (e) => { keys[e.code] = false; });

  // ---- Mobile Left Virtual Joystick
  const joyMove = document.getElementById('joy-move');
  const joyKnob = document.getElementById('joy-move-knob');
  let joyTouchId = null, joyCenterX = 0, joyCenterY = 0;

  function updateJoy(cx, cy) {
    const maxR = 44;
    let dx = cx - joyCenterX, dy = cy - joyCenterY;
    const dist = Math.hypot(dx, dy);
    if (dist > maxR) { dx = (dx / dist) * maxR; dy = (dy / dist) * maxR; }
    joyKnob.style.transform = `translate(${dx.toFixed(1)}px, ${dy.toFixed(1)}px)`;
    const nx = dx / maxR, ny = dy / maxR, dead = 0.14;
    joyX = Math.abs(nx) < dead ? 0 : nx;
    joyY = Math.abs(ny) < dead ? 0 : ny;
  }
  joyMove.addEventListener('touchstart', (e) => {
    e.preventDefault(); e.stopPropagation(); unlockAudio();
    const r = joyMove.getBoundingClientRect();
    joyCenterX = r.left + r.width * 0.5; joyCenterY = r.top + r.height * 0.5;
    const t = e.changedTouches[0]; joyTouchId = t.identifier;
    updateJoy(t.clientX, t.clientY);
  }, { passive: false });
  joyMove.addEventListener('touchmove', (e) => {
    e.preventDefault(); e.stopPropagation();
    for (const t of e.changedTouches) if (t.identifier === joyTouchId) updateJoy(t.clientX, t.clientY);
  }, { passive: false });
  function endJoy(e) {
    for (const t of e.changedTouches) if (t.identifier === joyTouchId) {
      joyTouchId = null; joyX = 0; joyY = 0; joyKnob.style.transform = 'translate(0px, 0px)';
    }
  }
  joyMove.addEventListener('touchend', endJoy, { passive: false });
  joyMove.addEventListener('touchcancel', endJoy, { passive: false });

  function bindHoldTouch(id, onChange) {
    const el = document.getElementById(id);
    if (!el) return;
    const down = (e) => { e.preventDefault(); e.stopPropagation(); unlockAudio(); el.classList.add('pressed'); onChange(1); };
    const up   = (e) => { e.preventDefault(); e.stopPropagation(); el.classList.remove('pressed'); onChange(0); };
    el.addEventListener('touchstart', down, { passive: false });
    el.addEventListener('touchend', up, { passive: false });
    el.addEventListener('touchcancel', up, { passive: false });
    el.addEventListener('mousedown', down);
    el.addEventListener('mouseup', up);
    el.addEventListener('mouseleave', up);
  }
  bindHoldTouch('btn-fire',  (v) => { tFire = v; });
  bindHoldTouch('btn-msl',   (v) => { tMsl = v; });
  bindHoldTouch('btn-fly',   (v) => { tFly = v; });
  bindHoldTouch('btn-xform', (v) => { if (v) pendingXform = 1; });
  bindHoldTouch('btn-pd',    (v) => { if (v) pendingPD = 1; });

  async function boot() {
    try {
      loadStatus.textContent = '正在載入純 C11 編譯的 WebAssembly 體素核心...';
      mod = await createGrainAndSteel();
      loadStatus.textContent = '正在建構 8192×6144 大陸級全景世界、變形機甲、校園交通與天氣系統...';
      mod._web_init(isTouchDevice ? 1 : 0, 48000);
      W = mod._web_get_width();
      H = mod._web_get_height();
      canvas.width = W; canvas.height = H;
      fbImgData = ctx.createImageData(W, H);
      syncToolbarUI();
      loadEl.classList.add('done');

      let prev = performance.now();
      let fpsSmooth = 60.0;
      let frameCount = 0;

      function tick(now) {
        const dt = Math.min(0.065, Math.max(0.001, (now - prev) * 0.001));
        prev = now;
        fpsSmooth = fpsSmooth * 0.92 + Math.min(99, 1.0 / dt) * 0.08;

        let kbX = (keys['KeyD'] || keys['ArrowRight'] ? 1 : 0) - (keys['KeyA'] || keys['ArrowLeft'] ? 1 : 0);
        let kbY = (keys['KeyS'] || keys['ArrowDown']  ? 1 : 0) - (keys['KeyW'] || keys['ArrowUp']   ? 1 : 0);
        const mx = Math.abs(joyX) > 0.01 ? joyX : kbX;
        const my = Math.abs(joyY) > 0.01 ? joyY : kbY;

        if (isTouchDevice && aimTouchId === null && (Math.abs(joyX) > 0.2 || Math.abs(joyY) > 0.2)) {
          aimSX = W * 0.38 + joyX * 85;
          aimSY = H * 0.50 + joyY * 60;
        }

        mod._web_set_input(
          mx, my,
          (mouseL || tFire) ? 1 : 0,
          (mouseR || tMsl) ? 1 : 0,
          (keys['Space'] || tFly) ? 1 : 0,
          pendingDash,
          pendingPD,
          pendingXform,
          aimSX, aimSY
        );
        pendingDash = 0; pendingPD = 0; pendingXform = 0;

        mod._web_step_and_render(dt, fpsSmooth);

        const fbPtr = mod._web_get_fb_ptr();
        fbImgData.data.set(mod.HEAPU8.subarray(fbPtr, fbPtr + W * H * 4));
        ctx.putImageData(fbImgData, 0, 0);

        if ((frameCount++ & 31) === 0) {
          syncToolbarUI();
          window.__GS_DEBUG = {
            fps: Math.round(fpsSmooth), w: W, h: H,
            state: mod._web_get_state(), lang: mod._web_get_lang(),
            map: mod._web_get_map(), chassis: mod._web_get_chassis(),
            weather: mod._web_get_weather(), altmode: mod._web_get_altmode(),
            px: mod._web_get_px ? mod._web_get_px() : 0,
            py: mod._web_get_py ? mod._web_get_py() : 0,
            frames: frameCount
          };
        }
        requestAnimationFrame(tick);
      }
      requestAnimationFrame(tick);
    } catch (err) {
      console.error(err);
      loadStatus.textContent = '載入失敗：' + err.message;
    }
  }
  boot();
})();

// The main page with its disk list, on the real editor. Needs Node 22+.
//   node ui_face_test.mjs <UiHost.exe> <disk image> [port] [folder for screenshots]
import { spawn } from 'node:child_process';
import { mkdtempSync, rmSync, existsSync } from 'node:fs';
import { tmpdir } from 'node:os'; import { join } from 'node:path';
const [exe, disk, port = '9386', shots] = process.argv.slice(2);
const sleep = ms => new Promise(r => setTimeout(r, ms));
const own = mkdtempSync(join(tmpdir(), 'uimpc-'));
process.on('exit', () => { try { rmSync(own, { recursive: true, force: true }); } catch {} });
const host = spawn(exe, ['110'], { env: { ...process.env, TEMP: own, TMP: own, MPC3060_TEST_DATA: join(own, 'data'), WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS: `--remote-debugging-port=${port}` } });
const out = []; host.stdout.on('data', d => { for (const l of String(d).split(/\r?\n/)) if (l) out.push(l); });
const began = Date.now(), exited = new Promise(r => host.on('exit', (code, sig) => { console.log(`  (plugin window ended after ${((Date.now() - began) / 1000).toFixed(0)} s, code ${code ?? sig}, last: ${out.at(-1)})`); r(); }));
let fails = 0; const check = (ok, what, got) => { console.log((ok ? '  PASS  ' : '  FAIL  ') + what + (ok ? '' : '   <- ' + JSON.stringify(got))); if (!ok) { fails++; if (ws) js(`JSON.stringify([Math.round(performance.now()), window.seenEvents])`).then(e => console.log('        events: ' + e)); } };
const until = async (f, ms = 6000) => { for (let t = 0; t < ms; t += 100) { if (await f()) return true; await sleep(100); } return false; };
const say = l => host.stdin.write(l + '\n');
let ws, id = 0; const waiting = new Map(), errors = [];
const send = (method, params) => new Promise(r => { waiting.set(++id, r); ws.send(JSON.stringify({ id, method, params })); });
const js = async e => { const r = await send('Runtime.evaluate', { expression: e, returnByValue: true, awaitPromise: true }); if (r.exceptionDetails) console.log('  (page: ' + (r.exceptionDetails.exception?.description ?? r.exceptionDetails.text).split('\n')[0] + ')'); return r.result?.value; };
await until(async () => { try { const t = (await (await fetch(`http://127.0.0.1:${port}/json`)).json()).find(x => x.type === 'page'); if (!t) return false;
  ws = new WebSocket(t.webSocketDebuggerUrl); await new Promise((r, x) => { ws.onopen = r; ws.onerror = x; }); return true; } catch { return false; } }, 15000);
if (!ws) { console.log('no page'); host.kill(); process.exit(1); }
ws.onmessage = m => { const d = JSON.parse(m.data); if (d.error) console.log('  (protocol: ' + JSON.stringify(d.error) + ')'); if (d.method === 'Runtime.exceptionThrown') errors.push(d.params.exceptionDetails.exception?.description ?? d.params.exceptionDetails.text); waiting.get(d.id)?.(d.result ?? {}); waiting.delete(d.id); };
await send('Runtime.enable', {});
await until(() => js(`!!document.getElementById('disk-list')`)); await sleep(1500);
const box = i => js(`(() => { const r = (${i.startsWith('.') || i.startsWith('#') ? `document.querySelector('${i}')` : i}).getBoundingClientRect(); return { x: r.left, y: r.top, w: r.width, h: r.height }; })()`);
const mouse = (type, x, y, button = 'left', clickCount = 1) => send('Input.dispatchMouseEvent', { type, x, y, button: type === 'mouseMoved' && !button ? 'none' : button, buttons: type === 'mouseReleased' ? 0 : button === 'left' ? 1 : button === 'right' ? 2 : 0, clickCount });
const click = async (sel, button = 'left', count = 1) => { const b = await box(sel), x = b.x + b.w / 2, y = b.y + b.h / 2; for (let n = 1; n <= count; n++) { await mouse('mousePressed', x, y, button, n); await mouse('mouseReleased', x, y, button, n); } await sleep(150); };
const drag = async (sel, fx, fy, tx, ty) => { const b = await box(sel), X = f => b.x + b.w * f, Y = f => b.y + b.h * f; await mouse('mousePressed', X(fx), Y(fy)); for (let k = 1; k <= 5; k++) await mouse('mouseMoved', X(fx + (tx - fx) * k / 5), Y(fy + (ty - fy) * k / 5)); await mouse('mouseReleased', X(tx), Y(ty)); await sleep(350); };
const engine = (cmd, args = {}) => js(`new Promise(r => { const f = window.__JUCE__.getNativeFunction ? window.__JUCE__.getNativeFunction('seq') : (c, a) => window.__juce__.invoke('seq', c, a); f('${cmd}', ${JSON.stringify(args)}).then(v => r(JSON.stringify(v))); })`).then(t => t && JSON.parse(t));
const text = s => js(`document.getElementById('${s}').textContent`);
const seen = s => js(`getComputedStyle(document.getElementById('${s}')).visibility === 'visible'`);
const shot = async n => { if (!shots) return; const f = join(shots, n + '.png'); say('shot ' + f); await until(() => existsSync(f), 3000); await sleep(200); };

const snap = () => js(`(window.__JUCE__.getNativeFunction || ((n) => () => window.__juce__.invoke(n)))('getSnapshot')().then(s => JSON.stringify(s))`).then(JSON.parse);
const rows = kind => js(`document.querySelectorAll('.disk-row.is-${kind}').length`);
check(await engine('libState').then(s => s?.ok && !s.sources.some(x => x.kind === 'disk')), 'the page reaches the engine, and the test has its own library');
const all = ['ctl-tuning', 'ctl-resonance', 'cv-waveform', 'disk-list', 'disk-mount', 'ctl-pool-load', 'ctl-nam-load', 'ctl-nam-bypass', 'ctl-refsys-chip', 'ctl-matrix_amount', 'ctl-engine_mode', 'ctl-pad-01'];
check((await Promise.all(all.map(seen))).every(Boolean), 'wave, knobs, disks, NAM and pads are all on the page');
await shot('mpc-empty');
const outside = await js(`(() => { const plate = document.querySelector('.apc-plate').getBoundingClientRect(), all = [...document.querySelectorAll('.apc-cell')].filter(n => getComputedStyle(n).visibility === 'visible' && !n.classList.contains('apc-section') && !(n.classList.contains('apc-ctl-label') && !n.textContent.trim() && !n.children.length));
  const r = all.map(n => [n.id, n.getBoundingClientRect()]), bad = [];
  r.forEach(([a, p], i) => { if (p.right > plate.right + 1 || p.bottom > plate.bottom + 1) bad.push(a + ' outside'); r.slice(i + 1).forEach(([b, q]) => { const w = Math.min(p.right, q.right) - Math.max(p.left, q.left), h = Math.min(p.bottom, q.bottom) - Math.max(p.top, q.top); if (w > 1.5 && h > 1.5) bad.push(a + ' over ' + b); }); });
  document.querySelectorAll('.apc-chip, .apc-ctl-label').forEach(n => { if (n.scrollWidth > n.clientWidth + 1) bad.push((n.id || n.textContent) + ' text cut'); }); return bad; })()`);
check(outside && outside.length === 0, 'nothing overlaps, sticks out or is cut off', outside);

// What the page saw, printed with a failure.
await js(`(() => { window.seenEvents = []; const t0 = performance.now(); for (const e of ['mousedown', 'mouseup', 'click', 'blur', 'focus', 'visibilitychange']) window.addEventListener(e, x => { seenEvents.push(Math.round(performance.now() - t0) + ' ' + e + ':' + (x.target.id || x.target.className || x.target.nodeName || 'window') + (x.clientX !== undefined ? '@' + x.clientX + ',' + x.clientY : '')); if (seenEvents.length > 14) seenEvents.shift(); }, true); })()`);
const small = await box('#cv-waveform'); await click('#ctl-seq-chip');
check((await text('ctl-seq-chip')).startsWith('■') && small.h > 150, 'NAM MATRIX opens over the whole screen', small); await shot('mpc-matrix'); await click('#ctl-seq-chip');

const wave = () => js(`(() => { const c = document.getElementById('wave-canvas'), d = c.getContext('2d').getImageData(0, 0, c.width, c.height).data; let n = 0; for (let i = 0; i < d.length; i += 4) if (d[i] > 110 && d[i + 1] > 110 && d[i + 2] > 110) n++; return n; })()`);
const blank = await wave();
await engine('libAddDisk', { path: disk });
check(await until(async () => await rows('disk') === 1), 'a mounted disk appears in the list by itself');
await click('.disk-row.is-disk');
check(await until(async () => await rows('sample') > 1, 10000), 'click: what is on it');
await js(`document.querySelector('.disk-row.is-sample').scrollIntoView({ block: 'center' })`); await sleep(100);
await click('.disk-row.is-sample');
check(await js(`document.querySelectorAll('.disk-row.is-on').length === 1`) && (await text('disk-topad')) === '→ PAD 01', 'click a sample: chosen');
check(await until(async () => (await engine('libState')).previewing === true, 1500), '  and heard');
check(!(await snap()).padLoaded[0], '  and not loaded yet');
await click('.disk-row.is-sample', 'left', 2);
check(await until(async () => (await snap()).padLoaded[0]), 'double-click loads it onto pad 1');
const name = await js(`document.querySelector('.disk-row.is-on .disk-name').textContent`);
check(await until(async () => (await js(`document.querySelector('#ctl-pad-01 .apc-pad-name').textContent`)).toUpperCase() === name.trim().toUpperCase()), 'the pad shows its name', name);
check(await until(async () => await wave() > blank + 2000, 3000), 'the wave is drawn by itself', [blank, await wave()]);
await shot('mpc-loaded');
await click('#ctl-pad-03'); check(await until(async () => (await text('disk-topad')) === '→ PAD 03'), 'clicking a pad aims → PAD at it', await text('disk-topad'));
await click('#disk-topad'); check(await until(async () => (await snap()).padLoaded[2]), '→ PAD loads onto it', [(await snap()).padLoaded.slice(0, 5), await text('ctl-pool-status'), await text('disk-topad'), await js(`document.querySelectorAll('.disk-row.is-on').length`), await js(`document.getElementById('disk-topad').disabled`)]);
await js(`(() => { const row = document.querySelectorAll('.disk-row.is-sample')[1], pad = document.getElementById('ctl-pad-05'), dt = new DataTransfer();
  row.dispatchEvent(new DragEvent('dragstart', { bubbles: true, dataTransfer: dt })); pad.dispatchEvent(new DragEvent('dragover', { bubbles: true, cancelable: true, dataTransfer: dt })); pad.dispatchEvent(new DragEvent('drop', { bubbles: true, cancelable: true, dataTransfer: dt })); row.dispatchEvent(new DragEvent('dragend', { bubbles: true })); })()`);
check(await until(async () => (await snap()).padLoaded[4]), 'a sample dragged onto pad 5 loads there');
await click('#ctl-pad-03'); check(await until(async () => await wave() > blank + 2000, 3000), 'pad 3 shows its own wave'); await click('#ctl-pad-03', 'right'); check(await until(async () => !(await snap()).padLoaded[2]), 'right-click clears pad 3'); check(await until(async () => await wave() < blank + 2000, 3000), '  and its wave');
await js(`(() => { const f = document.getElementById('disk-find'); f.focus(); f.value = 'zzzz'; f.dispatchEvent(new Event('input')); })()`);
check(await js(`document.querySelectorAll('.disk-row').length === 0 && !!document.querySelector('.disk-note')`), 'FIND: nothing by that name');
await js(`document.getElementById('disk-find').dispatchEvent(new KeyboardEvent('keydown', { key: 'Escape' }))`);
check(await rows('sample') > 1, '  Escape shows everything again');
if (await rows('program')) {
  await click('#ctl-pad-01'); await js(`document.querySelector('.disk-row.is-program').scrollIntoView({ block: 'center' })`); await click('.disk-row.is-program');
  check((await text('disk-topad')) === '→ KIT 01', 'a program: → KIT'); const had = (await snap()).padLoaded.filter(Boolean).length;
  await click('#disk-topad'); check(await until(async () => /KIT FROM PAD/.test(await js(`document.body.textContent`)) && (await engine('libState')).pending === 0), '  loads as a kit', had);
  await sleep(500); await shot('mpc-kit');
}
await click('#ctl-libwin-chip'); check(await until(() => js(`document.visibilityState === 'hidden'`)), 'LIBRARY opens in this window'); await sleep(900);
say('click PADS'); check(await until(() => js(`document.visibilityState === 'visible'`)), 'PADS comes back');
await sleep(500); await click('#ctl-nam-bypass'); check(await until(async () => await js(`document.getElementById('ctl-nam-bypass').classList.contains('is-on')`) && /BYPASSED/.test(await text('ctl-nam-status'))), 'BYPASS (clears the model) lights up');
await click('#disk-back'); check(await until(async () => await rows('disk') === 1), '◀ DISKS: the list of disks');
await click('.disk-row.is-disk'); await until(async () => await rows('sample') > 1); await js(`document.querySelector('.disk-row.is-sample').click()`);
// Slow replies: snapshots arrive 120 ms late, as in a busy DAW.
await js(`(() => { const b = window.__JUCE__.backend, snaps = new Set(), emit = b.emitEvent.bind(b), back = b.emitByBackend.bind(b); window.lateN = 0;
  b.emitEvent = (e, o) => { if (e === '__juce__invoke' && o.name === 'getSnapshot') snaps.add(o.resultId); return emit(e, o); };
  b.emitByBackend = (e, s) => { let o = s; try { o = typeof s === 'string' ? JSON.parse(s) : s; } catch {} if (e === '__juce__complete' && o && snaps.delete(o.promiseId)) { window.lateN++; setTimeout(() => back(e, s), 120); } else back(e, s); }; })()`); await sleep(600);
const r = await js(`(async () => { const sl = ms => new Promise(r => setTimeout(r, ms)), wrong = []; let n = 0;
  for (let k = 0; k < 48; k++) { const p = k % 2 ? 1 : 3, pad = document.getElementById('ctl-pad-0' + p), b = pad.getBoundingClientRect();
    const o = { bubbles: true, cancelable: true, button: 0, buttons: 1, clientX: b.x + 20, clientY: b.y + 50, pointerId: 1 };
    pad.dispatchEvent(new PointerEvent('pointerdown', o)); pad.dispatchEvent(new MouseEvent('mousedown', o)); window.dispatchEvent(new PointerEvent('pointerup', o)); window.dispatchEvent(new MouseEvent('mouseup', o)); pad.dispatchEvent(new MouseEvent('click', o));
    await sl(k * 7 % 90); document.getElementById('disk-topad').click(); let m; for (let w = 0; w < 60 && !(m = /→ PAD 0(\\d)$/.exec(document.getElementById('ctl-pool-status').textContent)); w++) await sl(10);
    n++; if (!m || +m[1] !== p) wrong.push([p, m && m[1], k * 7 % 90]); await sl(20); } return JSON.stringify([n, wrong]); })()`);
check(JSON.parse(r)[0] === 48 && JSON.parse(r)[1].length === 0 && await js('window.lateN') > 10, 'busy computer: pad, then → PAD, always the pad just clicked', r);
check(errors.length === 0, 'no script errors', errors);
say('quit'); await Promise.race([exited, sleep(9000)]);
check(out.at(-1) === 'closed cleanly', 'closes cleanly', out.at(-1));
console.log(fails ? `${fails} FAILED` : 'ALL PASSED'); host.kill(); process.exit(fails ? 1 : 0);

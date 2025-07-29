'use strict';

// Longest consecutive run of [100, 4, 200, 1, 3, 2]. The set is drawn as chips with no order.
// We scan each value, dim the non-starts (predecessor present) immediately, and only a run
// start expands: the run from 1 grows 1 -> 2 -> 3 -> 4 in --ok with a length badge.
registerAnim('p08-runs', (ctx) => {
  const INPUT = [100, 4, 200, 1, 3, 2];
  const SET = new Set(INPUT);

  const W = 620, H = 228;
  const CW = 74, CH = 44, GAP = 14, CY = 70;      // chip box + row top
  const SX = (W - (INPUT.length * CW + (INPUT.length - 1) * GAP)) / 2;
  const chipCX = (i) => SX + i * (CW + GAP) + CW / 2;
  const MID = CY + CH / 2;

  const LBL = 'font:10px ui-monospace,monospace';
  const VAL = 'font:600 17px ui-monospace,monospace';
  const PILL = 'font:600 12px ui-monospace,monospace';

  // run the real algorithm, one snapshot per line executed
  function buildStates() {
    const states = [];
    let best = 0;
    let skipped = [];   // non-starts, dimmed until a run absorbs them
    let runDone = [];    // values already finalized inside a counted run
    const snap = (o) => states.push(Object.assign(
      { scan: null, probe: null, run: [], length: null, best,
        skipped: skipped.slice(), runDone: runDone.slice(), winner: false }, o));

    snap({ line: 3, caption: 'dump all six values into a hash set. duplicates would collapse, membership is now O(1). the set has no order.' });
    snap({ line: 4, caption: 'best run length starts at 0.' });
    snap({ line: 5, caption: 'walk the set. for each value ask one thing: is it the start of a run?' });

    for (const n of INPUT) {
      if (SET.has(n - 1)) {
        const counted = runDone.includes(n);
        if (!counted) skipped.push(n);
        snap({ scan: n, probe: { val: n - 1, hit: true }, line: 6,
          caption: counted
            ? ('scan ' + n + '. is ' + (n - 1) + ' in the set? yes. ' + n + ' was already counted inside a run, skip, no extra work.')
            : ('scan ' + n + '. is ' + (n - 1) + ' in the set? yes. so ' + n + ' sits mid-run, skip it, no walk from here.') });
        continue;
      }
      snap({ scan: n, probe: { val: n - 1, hit: false }, line: 6,
        caption: 'scan ' + n + '. is ' + (n - 1) + ' in the set? no. so ' + n + ' is a run start, expand from it.' });
      const run = [n];
      let length = 1;
      snap({ scan: n, run: run.slice(), length, line: 7,
        caption: 'length = 1, the run is [' + n + '] for now.' });
      for (;;) {
        const q = n + length;
        const hit = SET.has(q);
        const cap = hit
          ? ('is ' + q + ' in the set? yes. ' + (skipped.includes(q) ? 'the value we skipped earlier, counted now. ' : '') + 'length = ' + (length + 1) + '.')
          : ('is ' + q + ' in the set? no. the run ends at length ' + length + '.');
        snap({ scan: n, run: run.slice(), length, probe: { val: q, hit }, line: 8, caption: cap });
        if (!hit) break;
        run.push(q);
        length += 1;
        skipped = skipped.filter((x) => x !== q);
      }
      const prevBest = best;
      best = Math.max(best, length);
      snap({ scan: n, run: run.slice(), length, line: 9,
        caption: 'best = max(' + prevBest + ', ' + length + ') = ' + best + '.' + (best === prevBest ? ' no change.' : '') });
      runDone = runDone.concat(run);
    }

    snap({ line: 11, run: [1, 2, 3, 4], length: 4, winner: true,
      caption: 'return best = 4. the longest run is 1 -> 2 -> 3 -> 4, reconstructed from scattered chips by O(1) probes.' });
    return states;
  }

  // chip appearance, highest-priority status wins
  function chipStyle(v, s) {
    const isHit = s.probe && s.probe.hit && s.probe.val === v;
    const inRun = s.run.includes(v);
    const inDone = s.runDone.includes(v);
    const isScan = s.scan === v;
    const isSkip = s.skipped.includes(v);
    if (inRun) return { fill: 'var(--ok)', stroke: 'var(--ok)', text: 'var(--panel)', w: 2.5, op: 1, done: false };
    if (isHit) return { fill: 'var(--accent)', stroke: 'var(--accent)', text: 'var(--panel)', w: 2.5, op: 1, done: false };
    if (inDone) return { fill: 'var(--panel)', stroke: 'var(--ok)', text: 'var(--ink)', w: 1.5, op: 1, done: true };
    if (isScan) return { fill: 'var(--panel)', stroke: 'var(--accent)', text: 'var(--ink)', w: 2.5, op: 1, done: false };
    if (isSkip) return { fill: 'var(--panel)', stroke: 'var(--line)', text: 'var(--muted)', w: 1, op: 0.4, done: false };
    return { fill: 'var(--panel)', stroke: 'var(--line)', text: 'var(--ink)', w: 1, op: 1, done: false };
  }

  function render(s) {
    const kids = [];

    // legend
    const legend = [['scan', 'var(--accent)'], ['run / counted', 'var(--ok)'], ['skipped', 'var(--muted)']];
    let lx = 14;
    legend.forEach(([txt, col]) => {
      kids.push(svg('rect', { x: lx, y: 15, width: 12, height: 12, rx: 3, style: 'fill:' + col }));
      kids.push(svg('text', { x: lx + 18, y: 25, style: LBL + ';fill:var(--muted)' }, txt));
      lx += txt.length * 6.2 + 46;
    });

    // best badge, top right
    kids.push(svg('text', { x: W - 14, y: 25, 'text-anchor': 'end',
      style: 'font:700 13px ui-monospace,monospace;fill:' + (s.best > 0 ? 'var(--ok)' : 'var(--muted)') },
      'best = ' + s.best));

    // membership-probe pill, the O(1) set lookup made visible
    if (s.probe) {
      const col = s.probe.hit ? 'var(--ok)' : 'var(--bad)';
      const txt = 'set.contains(' + s.probe.val + ') = ' + (s.probe.hit ? 'true' : 'false');
      const pw = txt.length * 7.4 + 20;
      kids.push(svg('rect', { x: W / 2 - pw / 2, y: 40, width: pw, height: 22, rx: 11,
        style: 'fill:var(--panel);stroke:' + col + ';stroke-width:1.5' }));
      kids.push(svg('text', { x: W / 2, y: 55, 'text-anchor': 'middle', style: PILL + ';fill:' + col }, txt));
    }

    // the hash set, drawn as chips
    INPUT.forEach((v, i) => {
      const st = chipStyle(v, s);
      const cx = chipCX(i);
      kids.push(svg('rect', { x: cx - CW / 2, y: CY, width: CW, height: CH, rx: 9,
        style: 'fill:' + st.fill + ';stroke:' + st.stroke + ';stroke-width:' + st.w + ';opacity:' + st.op }));
      kids.push(svg('text', { x: cx, y: MID, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: VAL + ';fill:' + st.text + ';opacity:' + st.op }, v));
      if (st.done) {
        kids.push(svg('text', { x: cx + CW / 2 - 11, y: CY + 14, 'text-anchor': 'middle',
          style: 'font:700 11px ui-monospace,monospace;fill:var(--ok)' }, '✓'));
      }
    });
    kids.push(svg('text', { x: SX, y: CY + CH + 20, style: LBL + ';fill:var(--muted)' }, 'hash set'));

    // the growing run track
    if (s.run.length) {
      const RW = 46, RH = 38, RG = 8, RY = 168;
      const total = s.run.length * RW + (s.run.length - 1) * RG;
      const rsx = W / 2 - total / 2;
      kids.push(svg('text', { x: rsx, y: RY - 8, style: LBL + ';fill:var(--muted)' },
        s.winner ? 'longest run' : 'run so far'));
      s.run.forEach((val, j) => {
        const cx = rsx + j * (RW + RG) + RW / 2;
        if (j > 0) {
          kids.push(svg('line', { x1: cx - RW / 2 - RG, y1: RY + RH / 2, x2: cx - RW / 2, y2: RY + RH / 2,
            style: 'stroke:var(--ok);stroke-width:2' }));
        }
        kids.push(svg('rect', { x: cx - RW / 2, y: RY, width: RW, height: RH, rx: 8,
          style: 'fill:var(--ok);stroke:var(--ok);stroke-width:2' }));
        kids.push(svg('text', { x: cx, y: RY + RH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
          style: 'font:600 16px ui-monospace,monospace;fill:var(--panel)' }, val));
      });
      kids.push(svg('text', { x: W - 14, y: RY + RH / 2 + 5, 'text-anchor': 'end',
        style: 'font:700 13px ui-monospace,monospace;fill:var(--accent)' }, 'length = ' + s.length));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});

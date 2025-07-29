'use strict';

// House robber as a rolling pair over houses [2,7,9,3,1]. Two strips under the row of
// houses: take[i] (rob house i) and skip[i] (leave it). The cell being written is
// --accent, its single source cell (prev skip for take, the winner of the prev pair for
// skip) is outlined, settled cells mute. An arrow carries the source into the write cell.
registerAnim('p50-rob', (ctx) => {
  // run the real algorithm, one snapshot per executed line
  function buildStates(VALS) {
    const N = VALS.length;
    const take = new Array(N).fill(null);   // take[i] = best if house i is robbed
    const skip = new Array(N).fill(null);   // skip[i] = best if house i is skipped
    let curTake = 0, curSkip = 0;           // the rolling pair, before house i
    const states = [];
    const snap = (o) => states.push(Object.assign({
      take: take.slice(), skip: skip.slice(), curTake, curSkip,
      prevTake: null, prevSkip: null, writing: null, src: null, i: null,
    }, o));

    snap({ line: 4, phase: 'init',
      caption: 'take = 0, the best loot if the current house is robbed. no house yet, so it starts empty.' });
    snap({ line: 5, phase: 'init',
      caption: 'skip = 0, the best if the current house is left alone. the pair (take, skip) rolls across the row.' });

    for (let i = 0; i < N; ++i) {
      const v = VALS[i];
      const pt = curTake, ps = curSkip;            // become prev_take, prev_skip
      const prevSlot = i;                          // previous column sits at slot i

      snap({ line: 7, phase: 'temp1', i, prevTake: pt, prevSkip: null,
        src: { row: 'take', slot: prevSlot },
        caption: 'house ' + i + ', value ' + v + '. copy prev_take = ' + pt + ' from the column behind before anything changes.' });

      snap({ line: 8, phase: 'temp2', i, prevTake: pt, prevSkip: ps,
        src: { row: 'skip', slot: prevSlot },
        caption: 'copy prev_skip = ' + ps + '. the old pair is now frozen in temps, safe from the two updates.' });

      const newTake = ps + v;
      take[i] = newTake;
      curTake = newTake;
      snap({ line: 9, phase: 'take', i, prevTake: pt, prevSkip: ps, writing: 'take',
        src: { row: 'skip', slot: prevSlot },
        caption: (i === 0
          ? 'nothing precedes house 0, so take = prev_skip + value = 0 + ' + v + ' = ' + newTake + '.'
          : 'rob house ' + i + ': that bans house ' + (i - 1) + ', so build on prev_skip. take = ' + ps + ' + ' + v + ' = ' + newTake + '.') });

      const newSkip = Math.max(pt, ps);
      skip[i] = newSkip;
      curSkip = newSkip;
      snap({ line: 10, phase: 'skip', i, prevTake: pt, prevSkip: ps, writing: 'skip',
        src: { row: pt >= ps ? 'take' : 'skip', slot: prevSlot },
        caption: 'skip house ' + i + ': keep the better of the old pair. skip = max(' + pt + ', ' + ps + ') = ' + newSkip + '.' });
    }

    const ans = Math.max(curTake, curSkip);
    snap({ line: 12, phase: 'return',
      answerCell: { row: curTake >= curSkip ? 'take' : 'skip', slot: N },
      answer: ans,
      caption: 'return max(take, skip) = max(' + curTake + ', ' + curSkip + ') = ' + ans + ', the most you can steal.' });
    return states;
  }

  const DEFAULT = [2, 7, 9, 3, 1];

  // ---- geometry (recomputed per render so controls can change the house count) ----
  const W = 680, H = 300;
  const LEFTLBL = 92, RIGHTPAD = 18, CGAP = 8;
  const HY = 78, HH = 32;                 // house value row
  const TY = 132, RH = 42;                // take strip
  const SY = 186;                         // skip strip
  const FORM_Y = H - 12;

  const LEG = 'font:11px ui-monospace,monospace';
  const VAL = 'font:600 18px ui-monospace,monospace';
  const RLBL = 'font:600 11px ui-monospace,monospace';
  const IDX = 'font:11px ui-monospace,monospace';
  const TMP = 'font:600 12px ui-monospace,monospace';
  const FORM = 'font:13px ui-monospace,monospace';

  function render(s) {
    const N = s.take.length;
    const NCOL = N + 1;                    // slot 0 = base pair, slots 1..N = houses
    const avail = W - LEFTLBL - RIGHTPAD;
    const CW = Math.min(64, (avail - CGAP * (NCOL - 1)) / NCOL);
    const X0 = LEFTLBL;
    const colLeft = (slot) => X0 + slot * (CW + CGAP);
    const colCtr = (slot) => colLeft(slot) + CW / 2;
    const kids = [];

    // value in a strip cell: base column is a constant 0, house columns read the arrays
    const cellVal = (row, slot) => {
      if (slot === 0) return 0;
      const i = slot - 1;
      return row === 'take' ? s.take[i] : s.skip[i];
    };
    const rowY = (row) => (row === 'take' ? TY : SY);
    const isSrc = (row, slot) => s.src && s.src.row === row && s.src.slot === slot;
    const isWrite = (row, slot) => s.writing === row && s.i != null && slot === s.i + 1;
    const isAnswer = (row, slot) => s.answerCell && s.answerCell.row === row && s.answerCell.slot === slot;
    const curCol = s.i != null ? s.i + 1 : -1;

    // ---- legend ----
    const leg = [['writing', 'var(--accent)'], ['source', 'var(--accent)'],
      ['settled', 'var(--muted)'], ['answer', 'var(--ok)']];
    let lx = 12;
    leg.forEach(([t, col], k) => {
      const dashed = k === 1;
      kids.push(svg('rect', { x: lx, y: 8, width: 13, height: 13, rx: 3,
        style: 'fill:none;stroke:' + col + ';stroke-width:1.8' + (dashed ? ';stroke-dasharray:3 2' : '') }));
      kids.push(svg('text', { x: lx + 18, y: 19, style: LEG + ';fill:var(--muted)' }, t));
      lx += 34 + t.length * 6.6;
    });

    // ---- frozen temps readout (the "hold the old pair" idea) ----
    const tShow = s.phase === 'temp1' || s.phase === 'temp2' || s.phase === 'take' || s.phase === 'skip';
    if (tShow) {
      const pt = s.prevTake == null ? '-' : String(s.prevTake);
      const ps = s.prevSkip == null ? '-' : String(s.prevSkip);
      kids.push(svg('text', { x: 12, y: 52, style: TMP + ';fill:var(--warn)' },
        'temps  prev_take = ' + pt + '   prev_skip = ' + ps));
    }

    // ---- running best so far (monotone max over all filled cells) ----
    let best = 0;
    s.take.forEach((v) => { if (v != null && v > best) best = v; });
    s.skip.forEach((v) => { if (v != null && v > best) best = v; });
    const bestCol = s.phase === 'return' ? 'var(--ok)' : 'var(--muted)';
    kids.push(svg('text', { x: W - RIGHTPAD, y: 52, 'text-anchor': 'end', style: TMP + ';fill:' + bestCol },
      (s.phase === 'return' ? 'answer  ' : 'best so far  ') + best));

    // ---- row labels ----
    kids.push(svg('text', { x: X0 - 10, y: HY + HH / 2 + 4, 'text-anchor': 'end', style: RLBL + ';fill:var(--muted)' }, 'houses'));
    kids.push(svg('text', { x: X0 - 10, y: TY + RH / 2 + 4, 'text-anchor': 'end', style: RLBL + ';fill:var(--muted)' }, 'rob'));
    kids.push(svg('text', { x: X0 - 10, y: SY + RH / 2 + 4, 'text-anchor': 'end', style: RLBL + ';fill:var(--muted)' }, 'skip'));

    // ---- house value cells (base column has none) ----
    kids.push(svg('text', { x: colCtr(0), y: HY + HH / 2 + 4, 'text-anchor': 'middle', style: IDX + ';fill:var(--muted)' }, 'base'));
    for (let i = 0; i < N; ++i) {
      const slot = i + 1, cur = slot === curCol;
      const stroke = cur ? 'var(--accent)' : 'var(--line)';
      kids.push(svg('rect', { x: colLeft(slot), y: HY, width: CW, height: HH, rx: 6,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + (cur ? 2 : 1) }));
      kids.push(svg('text', { x: colCtr(slot), y: HY + HH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: VAL + ';fill:' + (cur ? 'var(--accent)' : 'var(--ink)') }, s.vals[i]));
    }

    // ---- source-into-write arrow ----
    if (s.writing && s.src && s.i != null) {
      const wSlot = s.i + 1;
      const srcCx = colCtr(s.src.slot), srcYmid = rowY(s.src.row) + RH / 2;
      let x1, y1, x2, y2;
      if (s.writing === 'take') {                 // prev skip (below) -> take cell (above)
        x1 = srcCx; y1 = rowY('skip');            // top edge of source skip cell
        x2 = colCtr(wSlot); y2 = TY + RH;         // bottom edge of write take cell
      } else {                                    // winner of prev pair -> skip cell (right)
        x1 = colLeft(s.src.slot) + CW; y1 = srcYmid;
        x2 = colLeft(wSlot); y2 = SY + RH / 2;
      }
      const dx = x2 - x1, dy = y2 - y1, len = Math.hypot(dx, dy) || 1;
      const ux = dx / len, uy = dy / len, a = 9, wgt = 4.5;
      const bx = x2 - ux * a, by = y2 - uy * a, px = -uy, py = ux;
      kids.push(svg('line', { x1, y1, x2: bx, y2: by, style: 'stroke:var(--accent);stroke-width:2' }));
      kids.push(svg('polygon', { points: x2 + ',' + y2 + ' ' + (bx + px * wgt) + ',' + (by + py * wgt) + ' ' + (bx - px * wgt) + ',' + (by - py * wgt),
        style: 'fill:var(--accent)' }));
    }

    // ---- the two strips ----
    ['take', 'skip'].forEach((row) => {
      const y = rowY(row);
      for (let slot = 0; slot < NCOL; ++slot) {
        const v = cellVal(row, slot);
        const has = v != null;
        const write = isWrite(row, slot), source = isSrc(row, slot), answer = isAnswer(row, slot);
        let stroke = 'var(--line)', fill = 'var(--panel)', tcol = 'var(--muted)', sw = 1, dash = '';
        if (answer) { stroke = 'var(--ok)'; fill = 'color-mix(in srgb, var(--ok) 15%, transparent)'; tcol = 'var(--ok)'; sw = 2.4; }
        else if (write) { stroke = 'var(--accent)'; fill = 'color-mix(in srgb, var(--accent) 14%, transparent)'; tcol = 'var(--accent)'; sw = 2.4; }
        else if (source) { stroke = 'var(--accent)'; tcol = 'var(--ink)'; sw = 2; dash = ';stroke-dasharray:4 3'; }
        else if (has) { tcol = slot === curCol ? 'var(--ink)' : 'var(--muted)'; stroke = slot === curCol ? 'var(--muted)' : 'var(--line)'; }
        else { stroke = 'var(--line)'; dash = ';stroke-dasharray:3 3'; }
        kids.push(svg('rect', { x: colLeft(slot), y, width: CW, height: RH, rx: 7,
          style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw + dash }));
        if (has) {
          kids.push(svg('text', { x: colCtr(slot), y: y + RH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central',
            style: VAL + ';fill:' + tcol }, v));
        }
      }
    });

    // ---- index labels under the strips ----
    for (let i = 0; i < N; ++i) {
      const slot = i + 1, cur = slot === curCol;
      kids.push(svg('text', { x: colCtr(slot), y: SY + RH + 16, 'text-anchor': 'middle',
        style: IDX + ';fill:' + (cur ? 'var(--accent)' : 'var(--muted)') }, i));
    }

    // ---- bottom formula ----
    let form = '', fcol = 'var(--muted)';
    if (s.phase === 'take') {
      form = 'take = prev_skip + value = ' + s.prevSkip + ' + ' + (s.vals ? s.vals[s.i] : DEFAULT[s.i]) + ' = ' + s.take[s.i];
      fcol = 'var(--accent)';
    } else if (s.phase === 'skip') {
      form = 'skip = max(prev_take, prev_skip) = max(' + s.prevTake + ', ' + s.prevSkip + ') = ' + s.skip[s.i];
      fcol = 'var(--accent)';
    } else if (s.phase === 'return') {
      form = 'return max(' + s.curTake + ', ' + s.curSkip + ') = ' + s.answer;
      fcol = 'var(--ok)';
    }
    if (form) {
      kids.push(svg('text', { x: W / 2, y: FORM_Y, 'text-anchor': 'middle', style: FORM + ';fill:' + fcol }, form));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // carry the value array onto every state so render can label houses and formulas
  function withVals(vals) {
    const st = buildStates(vals);
    st.forEach((s) => { s.vals = vals; });
    return st;
  }

  // ---- play-with-it controls ----
  const input = h('input', { class: 'mini', type: 'text', value: DEFAULT.join(','), 'aria-label': 'house values', style: 'width:128px' });
  const run = () => {
    let vals = input.value.split(',').map((x) => parseInt(x.trim(), 10)).filter((x) => Number.isFinite(x) && x >= 0);
    if (vals.length === 0) vals = DEFAULT.slice();
    if (vals.length > 8) vals = vals.slice(0, 8);
    input.value = vals.join(',');
    ctx.reset(withVals(vals));
  };
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') run(); });
  const runBtn = h('button', { class: 'mini', type: 'button', onclick: run }, 'run');
  const rndBtn = h('button', { class: 'mini', type: 'button', onclick: () => {
    const n = 4 + Math.floor(Math.random() * 3);
    input.value = Array.from({ length: n }, () => Math.floor(Math.random() * 10)).join(',');
    run();
  } }, 'random');
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'houses'), input, runBtn, rndBtn);

  return { states: withVals(DEFAULT.slice()), render, controls };
});

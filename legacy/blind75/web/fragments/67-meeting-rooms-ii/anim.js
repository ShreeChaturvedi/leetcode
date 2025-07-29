'use strict';

// Two-sorted-arrays sweep for [[0,30],[5,10],[15,20]]. Two strips (sorted starts,
// sorted ends) each with a cursor, merged like two lists. Every start opens a room,
// every passed end frees one. The room stack rises and falls and the peak line (ok)
// records the busiest overlap. Bars on a shared number line show which meetings run at once.
registerAnim('p67-sweep', (ctx) => {
  const IVS = [[0, 30], [5, 10], [15, 20]];   // meetings, original order
  const START_SORT = [0, 5, 15];
  const END_SORT = [10, 20, 30];
  const END_ORIG = [30, 10, 20];              // ends before sorting (meeting order)
  const startOwner = [0, 1, 2];               // sorted start index -> meeting index
  const endOwner = [1, 2, 0];                 // sorted end index -> meeting index
  const rowOf = [0, 1, 1];                     // gantt row per meeting ([5,10],[15,20] disjoint -> share a row)

  const LBL = 'font:11px ui-monospace,monospace';
  const STRIP_LBL = 'font:600 12px ui-monospace,monospace';
  const CELL = 'font:600 16px ui-monospace,monospace;fill:var(--ink)';
  const PTR = 'font:700 12px ui-monospace,monospace';
  const CMP = 'font:13px ui-monospace,monospace';
  const TICK = 'font:11px ui-monospace,monospace';
  const IVLBL = 'font:600 16px ui-monospace,monospace';

  // run the real sweep, one snapshot per line executed
  function buildStates() {
    const S = [];
    const starts = START_SORT, ends = END_SORT, n = 3;
    let status = ['pending', 'pending', 'pending'];
    let rooms = 0, peak = 0, s = 0, e = 0;
    let sweepT = null, cur = null, endsSorted = false;
    const push = (o) => S.push(Object.assign(
      { endsSorted, s, e, rooms, peak, status: status.slice(), cur, sweepT, cmp: null }, o));

    // setup
    push({ line: 9, phase: 'setup',
      caption: 'sort the start times into their own array: [0, 5, 15].' });
    endsSorted = true;
    push({ line: 10, phase: 'setup',
      caption: 'sort the end times into their own array: [10, 20, 30]. the two arrays are sorted independently, that is the whole trick.' });
    push({ line: 11, phase: 'setup',
      caption: 'rooms counts meetings running right now. peak remembers the busiest moment.' });
    push({ line: 12, phase: 'setup',
      caption: 's scans the sorted starts, e scans the sorted ends, merged like two lists.' });

    while (s < n) {
      const sv = starts[s], ev = ends[e];
      const opens = sv < ev;
      cur = null;
      push({ line: 14, phase: 'compare', cmp: { sv, ev, op: opens ? '<' : '>=' },
        caption: 'compare starts[' + s + ']=' + sv + ' to ends[' + e + ']=' + ev + '. ' +
          (opens ? sv + ' is before ' + ev + ', a meeting opens.'
                 : sv + ' is not before ' + ev + ', a meeting has ended.') });
      if (opens) {
        rooms += 1;
        const iv = startOwner[s];
        status[iv] = 'open'; cur = iv; sweepT = sv;
        push({ line: 15, phase: 'open', cmp: { sv, ev, op: '<' },
          caption: 'open a room for the meeting starting at ' + sv + '. rooms = ' + rooms + '.' });
        const before = peak;
        peak = Math.max(peak, rooms);
        push({ line: 16, phase: 'open', cmp: { sv, ev, op: '<' },
          caption: peak > before ? 'peak rises to ' + peak + ', a new busiest overlap.'
            : 'peak stays ' + peak + ', max(' + peak + ', ' + rooms + ') is unchanged.' });
        s += 1; cur = null;
        push({ line: 17, phase: 'open',
          caption: s < n ? 'advance s to the next start.' : 'advance s past the last start.' });
      } else {
        rooms -= 1;
        const iv = endOwner[e];
        status[iv] = 'freed'; cur = iv; sweepT = ev;
        push({ line: 19, phase: 'free', cmp: { sv, ev, op: '>=' },
          caption: 'the meeting ending at ' + ev + ' is over, free its room. rooms = ' + rooms + '. peak holds at ' + peak + ', it never drops.' });
        e += 1; cur = null;
        push({ line: 20, phase: 'free', caption: 'advance e to the next end.' });
      }
    }
    push({ line: 13, phase: 'loopend',
      caption: 's reached the end, every meeting has opened. the sweep stops.' });
    push({ line: 23, phase: 'return',
      caption: 'return peak = ' + peak + '. two rooms cover the busiest overlap.' });
    return S;
  }

  function render(st) {
    const W = 720, H = 262;
    const kids = [];
    const XV = (v) => 45 + v * 21;             // number line: value -> x

    // ---- legend ----
    const legend = [['current', 'var(--accent)'], ['in a room', 'var(--ok)'], ['freed', 'var(--bad)']];
    let lx = 20;
    legend.forEach(([txt, col]) => {
      kids.push(svg('rect', { x: lx, y: 8, width: 13, height: 10, rx: 2, style: 'fill:' + col + ';fill-opacity:0.85' }));
      kids.push(svg('text', { x: lx + 19, y: 17, style: LBL + ';fill:var(--muted)' }, txt));
      lx += 108;
    });

    // ---- two sorted strips ----
    const cellX = (i) => 78 + i * 56;
    const CW = 46, CH = 22, S_Y = 40, E_Y = 78;
    const endsShown = st.endsSorted ? END_SORT : END_ORIG;
    const live = st.phase !== 'loopend' && st.phase !== 'return';

    kids.push(svg('text', { x: 20, y: S_Y + 15, style: STRIP_LBL + ';fill:var(--muted)' }, 'starts'));
    kids.push(svg('text', { x: 20, y: E_Y + 15, style: STRIP_LBL + ';fill:var(--muted)' }, 'ends'));

    START_SORT.forEach((v, i) => {
      const focus = live && st.s === i;
      const stroke = focus ? 'var(--accent)' : 'var(--line)';
      kids.push(svg('rect', { x: cellX(i), y: S_Y, width: CW, height: CH, rx: 5,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + (focus ? 2.5 : 1) }));
      kids.push(svg('text', { x: cellX(i) + CW / 2, y: S_Y + CH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: CELL }, v));
    });
    endsShown.forEach((v, i) => {
      const focus = live && st.endsSorted && st.e === i;
      const stroke = focus ? 'var(--warn)' : 'var(--line)';
      kids.push(svg('rect', { x: cellX(i), y: E_Y, width: CW, height: CH, rx: 5,
        style: 'fill:var(--panel);stroke:' + stroke + ';stroke-width:' + (focus ? 2.5 : 1) }));
      kids.push(svg('text', { x: cellX(i) + CW / 2, y: E_Y + CH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: CELL }, v));
    });

    // cursor arrows: s above its start cell, e below its end cell
    if (live && st.s < 3) {
      kids.push(svg('text', { x: cellX(st.s) + CW / 2, y: S_Y - 6, 'text-anchor': 'middle', style: PTR + ';fill:var(--accent)' }, 's'));
    }
    if (live && st.endsSorted && st.e < 3) {
      kids.push(svg('text', { x: cellX(st.e) + CW / 2, y: E_Y + CH + 13, 'text-anchor': 'middle', style: PTR + ';fill:var(--warn)' }, 'e'));
    }

    // comparison readout
    if (st.cmp) {
      const { sv, ev, op } = st.cmp;
      const opCol = op === '<' ? 'var(--ok)' : 'var(--bad)';
      const t = svg('text', { x: 78, y: 118, style: CMP });
      t.append(
        svg('tspan', { style: 'fill:var(--accent)' }, 'starts[' + st.s + ']=' + sv),
        svg('tspan', { style: 'fill:' + opCol + ';font-weight:700' }, '  ' + op + '  '),
        svg('tspan', { style: 'fill:var(--warn)' }, 'ends[' + st.e + ']=' + ev));
      kids.push(t);
    }

    // ---- rooms counter ----
    const BASE_Y = 100, BOX_W = 52, BOX_H = 22, STEP = BOX_H + 3, STK_X = 470;
    kids.push(svg('text', { x: STK_X, y: 24, style: STRIP_LBL + ';fill:var(--muted)' }, 'rooms in use'));
    kids.push(svg('line', { x1: STK_X - 6, y1: BASE_Y, x2: STK_X + BOX_W + 96, y2: BASE_Y, style: 'stroke:var(--line);stroke-width:1.5' }));
    for (let k = 0; k < st.rooms; ++k) {
      const isTop = k === st.rooms - 1;
      const col = (isTop && st.phase === 'open') ? 'var(--accent)' : 'var(--ok)';
      kids.push(svg('rect', { x: STK_X, y: BASE_Y - (k + 1) * STEP, width: BOX_W, height: BOX_H, rx: 4,
        style: 'fill:' + col + ';fill-opacity:0.22;stroke:' + col + ';stroke-width:2' }));
    }
    if (st.peak > 0) {
      const peakY = BASE_Y - st.peak * STEP;
      kids.push(svg('line', { x1: STK_X - 6, y1: peakY, x2: STK_X + BOX_W + 96, y2: peakY, style: 'stroke:var(--ok);stroke-width:2;stroke-dasharray:6 4' }));
      kids.push(svg('text', { x: STK_X + BOX_W + 12, y: peakY + 4, style: PTR + ';fill:var(--ok)' }, 'peak ' + st.peak));
    }
    kids.push(svg('text', { x: STK_X, y: BASE_Y + 18, style: CMP + ';fill:var(--ink)' }, 'now ' + st.rooms));

    // ---- number line + gantt bars ----
    const ROW_Y = [150, 186], BAR_H = 30, AXIS_Y = 232;
    kids.push(svg('line', { x1: XV(0), y1: AXIS_Y, x2: XV(30), y2: AXIS_Y, style: 'stroke:var(--line);stroke-width:1.5' }));
    for (let v = 0; v <= 30; v += 5) {
      kids.push(svg('line', { x1: XV(v), y1: AXIS_Y - 3, x2: XV(v), y2: AXIS_Y + 3, style: 'stroke:var(--line);stroke-width:1' }));
      kids.push(svg('text', { x: XV(v), y: AXIS_Y + 17, 'text-anchor': 'middle', style: TICK + ';fill:var(--muted)' }, v));
    }
    if (st.sweepT != null && (st.phase === 'open' || st.phase === 'free')) {
      kids.push(svg('line', { x1: XV(st.sweepT), y1: 140, x2: XV(st.sweepT), y2: AXIS_Y, style: 'stroke:var(--accent);stroke-width:1.5;stroke-dasharray:4 3' }));
    }
    IVS.forEach((iv, idx) => {
      const y = ROW_Y[rowOf[idx]];
      const x1 = XV(iv[0]), w = XV(iv[1]) - XV(iv[0]);
      const s0 = st.status[idx];
      let fill = 'none', stroke = 'var(--muted)', op = 0.7, dash = '4 3';
      if (s0 === 'open') { fill = 'color-mix(in srgb, var(--ok) 20%, var(--panel))'; stroke = 'var(--ok)'; op = 1; dash = ''; }
      else if (s0 === 'freed') { fill = 'color-mix(in srgb, var(--bad) 16%, var(--panel))'; stroke = 'var(--bad)'; op = 0.55; dash = ''; }
      kids.push(svg('rect', { x: x1, y, width: w, height: BAR_H, rx: 6,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:1.8;opacity:' + op + (dash ? ';stroke-dasharray:' + dash : '') }));
      kids.push(svg('text', { x: x1 + w / 2, y: y + BAR_H / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: IVLBL }, iv[0] + ',' + iv[1]));
      if (st.cur === idx) {
        const ringCol = st.phase === 'free' ? 'var(--bad)' : 'var(--accent)';
        kids.push(svg('rect', { x: x1 - 3, y: y - 3, width: w + 6, height: BAR_H + 6, rx: 8,
          style: 'fill:none;stroke:' + ringCol + ';stroke-width:2.5' }));
      }
    });

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states: buildStates(), render };
});

'use strict';

// Counting bits for 0..8 by the shift-dp relation bits[i] = bits[i >> 1] + (i & 1).
// The strip fills left to right. Each i draws an arc back to its half i >> 1 (the
// already-known source, outlined) and adds the low bit i & 1. Powers of two reset the
// pattern to a single set bit, shown by the ok-tinted value dropping to 1 and the binary row.
registerAnim('p69-table', (ctx) => {
  const N = 8;
  const BITS = [0];
  for (let k = 1; k <= N; ++k) BITS[k] = BITS[k >> 1] + (k & 1);   // [0,1,1,2,1,2,2,3,1]
  const BIN = BITS.map((_, k) => k.toString(2));
  const isPow2 = (k) => k > 0 && (k & (k - 1)) === 0;              // 1, 2, 4, 8

  const W = 600, H = 210;
  const X0 = 44, CW = 52, GAP = 6, STEP = CW + GAP;
  const CTOP = 108, CH = 54, CBOT = CTOP + CH;
  const cx = (k) => X0 + k * STEP + CW / 2;
  const VAL = 'font:600 20px ui-monospace,monospace';
  const IDX = 'font:11px ui-monospace,monospace';
  const BINS = 'font:10px ui-monospace,monospace';
  const LEG = 'font:11px ui-monospace,monospace';
  const FRM = 'font:600 13px ui-monospace,monospace';
  const mix = (c, pct) => 'color-mix(in srgb, ' + c + ' ' + pct + '%, transparent)';

  // states in execution order: loop (line 6) then write (line 7) per i
  const states = [];
  states.push({ line: 4, phase: 'intro', i: null, src: null, done: 0,
    caption: 'count_bits(8): fill a table where bits[k] is the number of 1-bits in k, for every k from 0 to 8.' });
  states.push({ line: 5, phase: 'alloc', i: null, src: null, done: 1,
    caption: 'allocate n + 1 = 9 buckets, all zero. bits[0] = 0 is the base case, zero has no set bits.' });
  for (let k = 1; k <= N; ++k) {
    const src = k >> 1, low = k & 1;
    states.push({ line: 6, phase: 'loop', i: k, src, low, done: k,
      caption: 'i = ' + k + '. its half is ' + k + ' >> 1 = ' + src + ', so lean on bits[' + src + '] = ' + BITS[src] + ', already known.' });
    let cap = k + ' is 0b' + BIN[k] + ', low bit ' + low + ', so bits[' + k + '] = bits[' + src + '] + ' + low + ' = ' + BITS[k];
    if (isPow2(k)) cap += '. a power of two, the count resets to one set bit.';
    else if (k === 7) cap += ', the peak just before 8 resets it.';
    else cap += '.';
    states.push({ line: 7, phase: 'write', i: k, src, low, done: k + 1, caption: cap });
  }
  states.push({ line: 9, phase: 'return', i: null, src: null, done: N + 1,
    caption: 'return [' + BITS.join(',') + ']. each cell was one shift, one lookup, one add, so the whole table is O(n).' });

  function render(s) {
    const kids = [];

    // legend
    const leg = [['writing bits[i]', 'var(--accent)'], ['source i >> 1', 'var(--warn)'], ['power of two', 'var(--ok)']];
    let lx = 12;
    leg.forEach(([t, c]) => {
      kids.push(svg('rect', { x: lx, y: 8, width: 12, height: 12, rx: 2, style: 'fill:' + mix(c, 22) + ';stroke:' + c + ';stroke-width:1.5' }));
      kids.push(svg('text', { x: lx + 18, y: 18, style: LEG + ';fill:var(--muted)' }, t));
      lx += 34 + t.length * 6.4;
    });

    // formula for the active i
    if (s.i != null) {
      const wrote = s.phase === 'write';
      const f = 'bits[' + s.i + '] = bits[' + s.src + '] + ' + (wrote ? s.low + ' = ' + BITS[s.i] : '?');
      kids.push(svg('text', { x: W / 2, y: 40, 'text-anchor': 'middle', style: FRM + ';fill:' + (wrote ? 'var(--accent)' : 'var(--muted)') }, f));
    }

    // dependency arc from current cell to its half
    if (s.i != null && s.src != null) {
      const active = s.phase === 'write';
      const col = active ? 'var(--accent)' : 'var(--muted)';
      const xi = cx(s.i), xs = cx(s.src), midx = (xi + xs) / 2;
      const peak = CTOP - (16 + Math.abs(xi - xs) * 0.16);
      kids.push(svg('path', { d: 'M ' + xi + ' ' + (CTOP - 2) + ' Q ' + midx + ' ' + peak + ' ' + xs + ' ' + (CTOP - 2),
        style: 'fill:none;stroke:' + col + ';stroke-width:' + (active ? 2.4 : 1.6) + (active ? '' : ';stroke-dasharray:4 3') }));
      kids.push(svg('polygon', { points: xs + ',' + (CTOP - 1) + ' ' + (xs - 4) + ',' + (CTOP - 9) + ' ' + (xs + 4) + ',' + (CTOP - 9), style: 'fill:' + col }));
      kids.push(svg('text', { x: midx, y: peak + 3, 'text-anchor': 'middle', style: BINS + ';fill:' + col }, '>> 1'));
    }

    // cells
    for (let k = 0; k <= N; ++k) {
      const x = X0 + k * STEP;
      const isCur = k === s.i;
      const isSrc = s.src != null && k === s.src;
      const written = k < s.done;
      const p2 = isPow2(k);
      let stroke = 'var(--line)', sw = 1, fill = 'var(--panel)', dash = null, tcol = 'var(--muted)';
      if (isCur && s.phase === 'write') { stroke = 'var(--accent)'; sw = 2.6; fill = mix('var(--accent)', 16); tcol = 'var(--accent)'; }
      else if (isCur) { stroke = 'var(--accent)'; sw = 2.2; dash = '4 3'; tcol = 'var(--accent)'; }
      else if (isSrc) { stroke = 'var(--warn)'; sw = 2.2; fill = mix('var(--warn)', 12); tcol = 'var(--warn)'; }
      else if (written) { stroke = 'var(--line)'; sw = 1.2; tcol = p2 ? 'var(--ok)' : 'var(--ink)'; }
      else { dash = '3 3'; }
      const st = 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw + (dash ? ';stroke-dasharray:' + dash : '');
      kids.push(svg('rect', { x, y: CTOP, width: CW, height: CH, rx: 7, style: st }));

      if (written || (isCur && s.phase === 'write')) {
        kids.push(svg('text', { x: cx(k), y: CTOP + CH / 2 + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central', style: VAL + ';fill:' + tcol }, BITS[k]));
      }
      // index axis, power-of-two indices tinted ok
      kids.push(svg('text', { x: cx(k), y: CBOT + 16, 'text-anchor': 'middle', style: IDX + ';fill:' + (p2 ? 'var(--ok)' : 'var(--muted)') }, k));
      // binary row, power-of-two rows tinted ok to mark the resets
      kids.push(svg('text', { x: cx(k), y: CBOT + 32, 'text-anchor': 'middle', style: BINS + ';fill:' + (p2 ? 'var(--ok)' : 'var(--muted)') }, BIN[k]));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  return { states, render };
});

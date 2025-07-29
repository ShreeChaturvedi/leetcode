'use strict';

// x ^ y sums the columns, (x & y) << 1 is the carry. 8 bit cells per row.
// Each pass: mark the two-ones columns (--accent), shift them left one to form the
// carry (--warn), settle x with the xor, then feed the carry back into y. The carry
// marches strictly left until it runs out of columns, which is why the loop ends.
registerAnim('p72-adder', (ctx) => {
  const BITS = 8;
  const CELL = 36, CH = 32, GAP = 7;
  const X0 = 58;                                   // leftmost cell x
  const X_Y = 44, Y_Y = 96, C_Y = 148;             // row tops: x, y, carry
  const RIGHTX = 402;                              // decimal readout x
  const W = 476, H = 194;

  const RLBL = 'font:600 12px ui-monospace,monospace;fill:var(--muted)';
  const BIT  = 'font:600 17px ui-monospace,monospace';
  const IDX  = 'font:9px ui-monospace,monospace;fill:var(--muted)';
  const OPL  = 'font:600 11px ui-monospace,monospace;fill:var(--warn)';
  const SUM  = 'font:600 11px ui-monospace,monospace;fill:var(--ok)';

  const toBits = (v) => { const b = []; for (let i = 0; i < BITS; ++i) b.push((v >> i) & 1); return b; };
  const valOf  = (arr) => { let v = 0; for (let i = 0; i < BITS; ++i) v += arr[i] << i; return v; };
  const fmt    = (v) => '0b' + (v & 0xff).toString(2).padStart(BITS, '0');

  const leftX   = (p) => X0 + ((BITS - 1) - p) * (CELL + GAP);
  const centerX = (p) => leftX(p) + CELL / 2;

  // color specs: plain (ink/muted), accent (current focus), warn (carry), ok (settled)
  const plain  = (bit) => ({ stroke: 'var(--line)', ink: bit ? 'var(--ink)' : 'var(--muted)', w: 1 });
  const accent = { stroke: 'var(--accent)', ink: 'var(--accent)', w: 2 };
  const warn   = { stroke: 'var(--warn)', ink: 'var(--warn)', w: 2 };
  const ok     = { stroke: 'var(--ok)', ink: 'var(--ok)', w: 2 };

  // run the real algorithm in 8-bit unsigned, one snapshot per line executed
  function buildStates(a0, b0) {
    const states = [];
    let x = a0 & 0xff, y = b0 & 0xff;

    states.push({ phase: 'init0', x: toBits(x), y: null, carry: null, shared: null, line: 4,
      caption: 'x = a = ' + a0 + ' = ' + fmt(x) + '. copy into unsigned int so the left shift stays well defined.' });
    states.push({ phase: 'init1', x: toBits(x), y: toBits(y), carry: null, shared: null, line: 5,
      caption: 'y = b = ' + b0 + ' = ' + fmt(y) + '. the loop folds y into x until y is 0.' });

    while (y !== 0) {
      states.push({ phase: 'check', x: toBits(x), y: toBits(y), carry: null, shared: null, line: 6,
        caption: 'y = ' + fmt(y) + ' is not 0, so enter the loop. y still holds carries left to add.' });

      const sharedV = x & y;
      const carryV = (sharedV << 1) & 0xff;
      states.push({ phase: 'carry', x: toBits(x), y: toBits(y), carry: toBits(carryV), shared: toBits(sharedV), line: 7,
        caption: 'x & y = ' + fmt(sharedV) + ' marks columns with two 1s. shift left one: carry = ' + fmt(carryV) + '.' });

      const newx = x ^ y;
      states.push({ phase: 'xor', x: toBits(newx), y: toBits(y), carry: toBits(carryV), shared: null, line: 8,
        caption: 'x = x ^ y = ' + fmt(newx) + ', the columnwise sum ignoring carries.' });
      x = newx;

      states.push({ phase: 'feed', x: toBits(x), y: toBits(carryV), carry: null, shared: null, line: 9,
        caption: 'y = carry = ' + fmt(carryV) + '. the carry becomes the next addend, one place left of where it was made.' });
      y = carryV;
    }

    states.push({ phase: 'checkfail', x: toBits(x), y: toBits(y), carry: null, shared: null, line: 6,
      caption: 'y = 0 now. the carry only shifts left, so it runs out of columns and dies, which is why the loop must end.' });
    states.push({ phase: 'return', x: toBits(x), y: toBits(y), carry: null, shared: null, line: 11,
      caption: 'return x = ' + valOf(toBits(x)) + '. ' + a0 + ' + ' + b0 + ' = ' + valOf(toBits(x)) + ', no + or - used.' });
    return states;
  }

  // pure full repaint from one state
  function render(s) {
    const kids = [];

    // faint bit-position ruler above the x row
    for (let p = BITS - 1; p >= 0; --p) {
      kids.push(svg('text', { x: centerX(p), y: X_Y - 8, 'text-anchor': 'middle', style: IDX }, p));
    }

    // one row of cells with a per-column color function
    const drawRow = (rowY, bits, colorFor, label) => {
      if (label) kids.push(svg('text', { x: 12, y: rowY + CH / 2 + 5, style: RLBL }, label));
      for (let p = BITS - 1; p >= 0; --p) {
        const c = colorFor(p, bits[p]);
        kids.push(svg('rect', { x: leftX(p), y: rowY, width: CELL, height: CH, rx: 6,
          style: 'fill:var(--panel);stroke:' + c.stroke + ';stroke-width:' + c.w }));
        kids.push(svg('text', { x: centerX(p), y: rowY + CH / 2, 'text-anchor': 'middle', 'dominant-baseline': 'central',
          style: BIT + ';fill:' + c.ink }, bits[p]));
      }
      kids.push(svg('text', { x: RIGHTX, y: rowY + CH / 2 + 5, style: RLBL }, '= ' + valOf(bits)));
    };

    // x row
    drawRow(X_Y, s.x, (p, bit) => {
      if (s.phase === 'init0' && bit) return accent;
      if (s.phase === 'carry' && s.shared && s.shared[p]) return accent;
      if (s.phase === 'xor' && bit) return accent;
      if (s.phase === 'return' && bit) return ok;
      return plain(bit);
    }, 'x');

    // y row (only once y is assigned)
    if (s.y) {
      drawRow(Y_Y, s.y, (p, bit) => {
        if (s.phase === 'init1' && bit) return accent;
        if (s.phase === 'check' && bit) return accent;
        if (s.phase === 'carry' && s.shared && s.shared[p]) return accent;
        if (s.phase === 'feed' && bit) return warn;
        return plain(bit);
      }, 'y');
    }

    // carry row (present during carry and xor phases)
    if (s.carry) {
      drawRow(C_Y, s.carry, (p, bit) => bit ? warn : plain(bit), 'carry');
      kids.push(svg('text', { x: RIGHTX, y: C_Y - 6, style: OPL }, '(x & y) << 1'));
    }

    // shift arrows: each shared column moves one cell left into the carry row
    if (s.phase === 'carry' && s.shared) {
      for (let p = 0; p < BITS; ++p) {
        if (!s.shared[p]) continue;
        const fromX = centerX(p), fromY = Y_Y + CH;
        const toP = p + 1;
        const toX = toP < BITS ? centerX(toP) : leftX(BITS - 1) - 14;
        const toY = C_Y - 2;
        kids.push(svg('line', { x1: fromX, y1: fromY, x2: toX, y2: toY, style: 'stroke:var(--warn);stroke-width:1.5' }));
        const ang = Math.atan2(toY - fromY, toX - fromX);
        const a1 = ang + 2.5, a2 = ang - 2.5;
        kids.push(svg('polygon', {
          points: toX + ',' + toY + ' ' +
            (toX + 7 * Math.cos(a1)) + ',' + (toY + 7 * Math.sin(a1)) + ' ' +
            (toX + 7 * Math.cos(a2)) + ',' + (toY + 7 * Math.sin(a2)),
          style: 'fill:var(--warn)' }));
      }
    }

    // final: label the settled sum
    if (s.phase === 'return') {
      kids.push(svg('text', { x: RIGHTX, y: X_Y - 8, style: SUM }, 'sum'));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // play-with-it: two non-negative addends, kept in 0..127 so the sum stays in 8 bits
  const clamp = (v) => Math.max(0, Math.min(127, Math.trunc(v)));
  const parse = (raw) => {
    const t = raw.trim();
    const v = /^0b[01]+$/i.test(t) ? parseInt(t.slice(2), 2) : Number(t);
    return Number.isFinite(v) ? clamp(v) : null;
  };
  const inA = h('input', { class: 'mini', type: 'text', value: '11', 'aria-label': 'a, 0 to 127', style: 'width:64px' });
  const inB = h('input', { class: 'mini', type: 'text', value: '5', 'aria-label': 'b, 0 to 127', style: 'width:64px' });
  const apply = () => {
    const a = parse(inA.value), b = parse(inB.value);
    if (a === null || b === null) return;
    inA.value = String(a); inB.value = String(b);
    ctx.reset(buildStates(a, b));
  };
  inA.addEventListener('keydown', (e) => { if (e.key === 'Enter') apply(); });
  inB.addEventListener('keydown', (e) => { if (e.key === 'Enter') apply(); });
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'a'), inA,
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'b'), inB,
    h('button', { class: 'mini', type: 'button', onclick: apply }, 'run'),
    h('button', {
      class: 'mini', type: 'button',
      onclick: () => { inA.value = String(Math.floor(Math.random() * 128)); inB.value = String(Math.floor(Math.random() * 128)); apply(); }
    }, 'randomize'));

  return { states: buildStates(11, 5), render, controls };
});

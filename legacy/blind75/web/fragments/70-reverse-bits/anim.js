'use strict';

// Reverse bits as two 12-bit registers, a legible stand-in for the real 32-bit int.
// n drains one low bit per round from the right, result fills from the right and
// shifts left, so the first bit read rides up to the highest slot: that is the reversal.
// The lesson: run all 12 rounds here (32 on a real int), even after n hits 0.
registerAnim('p70-rev', (ctx) => {
  const BITS = 12;
  const MASK = (1 << BITS) - 1;
  const DEFAULT = 45;                 // 000000101101, low six bits set, high six zero
  const DETAIL = 3;                   // first rounds shown line by line, the rest fast-forward

  // the real algorithm, instrumented one snapshot per executed line
  function buildStates(n0) {
    let n = n0 & MASK;
    let result = 0;
    const states = [];
    const push = (o) => states.push(Object.assign(
      { nVal: n, resVal: result, phase: 'init', iter: null, readBit: null }, o));

    push({ line: 4, phase: 'init',
      caption: "result starts at 0. we build the answer low bit first, so n's lowest bit ends up highest." });

    let zeroFlagged = false;
    for (let i = 0; i < BITS; ++i) {
      const readBit = n & 1;                          // n's current low bit
      if (i < DETAIL) {
        result = result << 1;
        push({ line: 6, phase: 'shift', iter: i, readBit,
          caption: 'shift result left, opening a fresh 0 in the low slot. every placed bit rides up one.' });
        result = result | readBit;
        push({ line: 7, phase: 'or', iter: i, readBit,
          caption: "drop n's low bit, " + readBit + ', into that open slot. shift BEFORE the or, or the last bit lands twice.' });
        n = n >> 1;
        push({ line: 8, phase: 'drain', iter: i, readBit,
          caption: 'peel that bit off n with n >> 1. n now reads ' + n + '.' });
      } else {
        result = (result << 1) | readBit;
        n = n >> 1;
        let cap;
        if (n === 0 && !zeroFlagged) {
          zeroFlagged = true;
          cap = 'placed a bit, and n is empty now. but ' + (BITS - 1 - i)
            + ' shifts are still owed, the leading zeros still count.';
        } else if (n === 0) {
          cap = 'n is 0, so a 0 shifts in. run all ' + BITS + ' rounds (32 on a real int), never stop at n == 0.';
        } else {
          cap = 'round ' + (i + 1) + ': shift, drop bit ' + readBit + ', peel. same three steps, fast now.';
        }
        push({ line: 5, phase: 'iterate', iter: i, readBit, caption: cap });
      }
    }
    push({ line: 10, phase: 'return',
      caption: BITS + ' shifts done, result is n reversed. a real 32-bit int takes exactly 32.' });
    return states;
  }

  // ---- geometry ----
  const W = 720, H = 300;
  const X0 = 88, CW = 44, GAP = 6, CS = CW + GAP;
  const NY = 82, RY = 186, CH = 44;
  const LOW = BITS - 1;                 // display column of the low bit (rightmost)
  const colX = (c) => X0 + c * CS;
  const colCtr = (c) => colX(c) + CW / 2;

  const NOTE = 'font:11px ui-monospace,monospace;fill:var(--muted)';
  const BADGE = 'font:600 12px ui-monospace,monospace';
  const RLBL = 'font:600 14px ui-monospace,monospace;fill:var(--ink)';
  const DEC = 'font:12px ui-monospace,monospace;fill:var(--muted)';
  const BIT = 'font:600 18px ui-monospace,monospace';
  const LEG = 'font:11px ui-monospace,monospace;fill:var(--muted)';

  const bitsOf = (v) => {
    const arr = [];
    for (let c = 0; c < BITS; ++c) arr.push((v >> (BITS - 1 - c)) & 1);
    return arr;
  };

  function drawRow(name, val, bits, y, kids, s, which) {
    const mid = y + CH / 2;
    kids.push(svg('text', { x: X0 - 16, y: mid - 3, 'text-anchor': 'end', style: RLBL }, name));
    kids.push(svg('text', { x: X0 - 16, y: mid + 15, 'text-anchor': 'end', style: DEC }, String(val)));
    for (let c = 0; c < BITS; ++c) {
      const bit = bits[c], isLow = c === LOW;
      let stroke = 'var(--line)', fill = 'var(--panel)', tcol = bit ? 'var(--ink)' : 'var(--muted)', sw = 1;
      if (which === 'n') {
        if (isLow && (s.phase === 'shift' || s.phase === 'or')) { stroke = 'var(--accent)'; sw = 2.4; tcol = 'var(--accent)'; }
      } else if (s.phase === 'return') { stroke = 'var(--ok)'; sw = 2; tcol = 'var(--ok)'; }
      else if (isLow && s.phase === 'shift') { stroke = 'var(--accent)'; sw = 2.4; tcol = 'var(--accent)'; }
      else if (isLow && (s.phase === 'or' || s.phase === 'iterate')) {
        stroke = 'var(--accent)'; sw = 2.4; tcol = 'var(--accent)';
        fill = 'color-mix(in srgb, var(--accent) 16%, transparent)';
      }
      kids.push(svg('rect', { x: colX(c), y, width: CW, height: CH, rx: 6,
        style: 'fill:' + fill + ';stroke:' + stroke + ';stroke-width:' + sw }));
      kids.push(svg('text', { x: colCtr(c), y: mid + 1, 'text-anchor': 'middle', 'dominant-baseline': 'central',
        style: BIT + ';fill:' + tcol }, String(bit)));
    }
  }

  function render(s) {
    const kids = [];
    const active = s.phase !== 'init' && s.phase !== 'return';

    // note + round badge
    kids.push(svg('text', { x: 12, y: 18, style: NOTE }, '12-bit view, a real int is 32 bits, 32 rounds'));
    const badge = s.phase === 'return' ? 'done  ' + BITS + '/' + BITS
      : s.iter == null ? 'round 0/' + BITS
        : 'round ' + (s.iter + 1) + '/' + BITS;
    kids.push(svg('text', { x: W - 12, y: 18, 'text-anchor': 'end',
      style: BADGE + ';fill:' + (active ? 'var(--accent)' : 'var(--muted)') }, badge));

    // legend
    kids.push(svg('rect', { x: 12, y: 34, width: 13, height: 13, rx: 3, style: 'fill:var(--accent);stroke:var(--accent)' }));
    kids.push(svg('text', { x: 30, y: 45, style: LEG }, 'active bit'));
    kids.push(svg('rect', { x: 110, y: 34, width: 13, height: 13, rx: 3, style: 'fill:none;stroke:var(--ok);stroke-width:1.8' }));
    kids.push(svg('text', { x: 128, y: 45, style: LEG }, 'reversed'));

    drawRow('n', s.nVal, bitsOf(s.nVal), NY, kids, s, 'n');
    drawRow('result', s.resVal, bitsOf(s.resVal), RY, kids, s, 'result');

    // n.low -> result.low arrow while the bit is being dropped in
    if (s.phase === 'or') {
      const x = colCtr(LOW);
      kids.push(svg('line', { x1: x, y1: NY + CH + 2, x2: x, y2: RY - 4, style: 'stroke:var(--accent);stroke-width:2' }));
      kids.push(svg('polygon', { points: x + ',' + RY + ' ' + (x - 5) + ',' + (RY - 8) + ' ' + (x + 5) + ',' + (RY - 8),
        style: 'fill:var(--accent)' }));
    }

    return svg('svg', { viewBox: '0 0 ' + W + ' ' + H, style: 'width:100%;height:auto;display:block' }, kids);
  }

  // ---- play-with-it controls ----
  const input = h('input', { class: 'mini', type: 'text', value: String(DEFAULT), 'aria-label': 'n as a decimal 0 to 4095', style: 'width:96px' });
  const run = () => {
    let v = parseInt(input.value.trim(), 10);
    if (!Number.isFinite(v) || v < 0) v = DEFAULT;
    v = v & MASK;
    input.value = String(v);
    ctx.reset(buildStates(v));
  };
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') run(); });
  const runBtn = h('button', { class: 'mini', type: 'button', onclick: run }, 'run');
  const rndBtn = h('button', { class: 'mini', type: 'button', onclick: () => {
    input.value = String(Math.floor(Math.random() * MASK));
    run();
  } }, 'random');
  const controls = h('div', { style: 'display:flex;gap:6px;align-items:center;flex-wrap:wrap' },
    h('span', { style: 'font:11px ui-monospace,monospace;color:var(--muted)' }, 'n (0-4095)'), input, runBtn, rndBtn);

  return { states: buildStates(DEFAULT), render, controls };
});
